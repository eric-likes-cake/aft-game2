#include <vector>
#include <iostream>
#include <algorithm>

#include "SDL.h"

#include "state/state.h"
#include "state/state_changer.h"
#include "state/difficulty_screen_state.h"
#include "game.h"

static const char* initial_canvas =
    "{\n"
    "    \"labels\": [],\n"
    "    \"menu-items\": [\n"
    "       {\n"
    "           \"key\": \"easy-button\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [255, 255, 255, 255],\n"
    "           \"position\": [10, 5],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Easy\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"medium-button\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [255, 255, 255, 255],\n"
    "           \"position\": [10, 43],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Medium\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"hard-button\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [255, 255, 255, 255],\n"
    "           \"position\": [10, 81],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Hard\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"back-button\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [255, 255, 255, 255],\n"
    "           \"position\": [10, 119],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Go back\"\n"
    "       }\n"
    "    ]\n"
    "}\n";

DifficultyScreenState::DifficultyScreenState()
{
    canvas.InitializeJson(initial_canvas);
}

void DifficultyScreenState::Draw() {
    State::Clear();
    canvas.Draw();
    SDL_RenderPresent(renderer);
}

void DifficultyScreenState::HandleInput() {

    SDL_Event event;
    while (SDL_PollEvent(&event)) {

        if (event.type == SDL_QUIT) {
            quit = true;
        }

        if (event.type == SDL_MOUSEMOTION) {
            Label2* menu_item = canvas.GetMenuItemClicked(event.motion.x, event.motion.y);
            std::tie(mouse_x, mouse_y) = std::tie(event.motion.x, event.motion.y);
            if (menu_item != nullptr) {
                canvas.selected_menu_key = menu_item->GetKey();
            }
            else {
                canvas.selected_menu_key = "";
            }
        }
        else if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT && event.button.state == SDL_RELEASED) {
            Label2* menu_item = canvas.GetMenuItemClicked(mouse_x, mouse_y);
            MenuClick(menu_item);
            return;
        }
    }
}

void DifficultyScreenState::DeleteThis()
{
    delete this;
}


// this function deletes "this" so always return after calling it.
void DifficultyScreenState::MenuClick(Label2* menu_item)
{
    if (menu_item == nullptr) {
        return;
    }

    std::string key = menu_item->GetKey();

    if (key == "easy-button") {
        game.level = easy;
    }
    else if (key == "medium-button") {
        game.level = medium;
    }
    else if (key == "hard-button") {
        game.level = hard;
    }
    else if (key == "back-button") {
        //game.level = harder;
        StateChanger::ChangeState("StartScreen");
        return;
    }

    StateChanger::ChangeState("GameScreen");
    game.StartGame();
}