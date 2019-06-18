#include <vector>
#include <iostream>
#include <algorithm>

#include "SDL.h"

#include "state/context.h"
#include "state/state.h"
#include "state/difficulty_screen_state.h"
#include "state/start_screen_state.h"
#include "state/game_screen_state.h"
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

DifficultyScreenState::DifficultyScreenState(Context& context)
{
    canvas.InitializeJson(initial_canvas, context.renderer);
}

void DifficultyScreenState::Draw(Context& context) {
    
    canvas.Draw();
}

void DifficultyScreenState::HandleInput(Context& context) {

    SDL_Event event;
    while (SDL_PollEvent(&event)) {

        if (event.type == SDL_QUIT) {
            context.quit = true;
        }

        if (event.type == SDL_MOUSEMOTION) {
            Label2* menu_item = canvas.GetMenuItemClicked(event.motion.x, event.motion.y);
            if (menu_item != nullptr) {
                canvas.selected_menu_key = menu_item->GetKey();
            }
            else {
                canvas.selected_menu_key = "";
            }
        }

        int mouse_x, mouse_y;
        if (SDL_GetMouseState(&mouse_x, &mouse_y) & SDL_BUTTON(SDL_BUTTON_LEFT)) {
            Label2* menu_item = canvas.GetMenuItemClicked(mouse_x, mouse_y);
            MenuClick(menu_item, context);
            return;
        }
    }
}

// this function deletes "this" so always return after calling it.
void DifficultyScreenState::MenuClick(Label2* menu_item, Context& context)
{
    if (menu_item == nullptr) {
        return;
    }

    std::string key = menu_item->GetKey();

    if (key == "easy-button") {
        context.game.level = easy;
    }
    else if (key == "medium-button") {
        context.game.level = medium;
    }
    else if (key == "hard-button") {
        context.game.level = hard;
    }
    else if (key == "back-button") {
        delete this;
        context.state = new StartScreenState(context);
        return;
    }

    delete this;
    context.state = new GameScreenState(context);
    context.game.StartGame();
}