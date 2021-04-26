#include <iostream>
#include "SDL.h"

#include "state/state_changer.h"
#include "state/paused_game_screen_state.h"

static const char* initial_canvas =
"{\n"
"    \"labels\": [],\n"
"    \"menu-items\": [\n"
"       {\n"
"           \"key\": \"continue-button\",\n"
"           \"font-face\": \"NotoSans-Bold.ttf\",\n"
"           \"font-point\": 24,\n"
"           \"font-color\": [255, 255, 255, 255],\n"
"           \"position\": [10, 5],\n"
"           \"visible\": true,\n"
"           \"text\": \"Continue\"\n"
"       },\n"
"       {\n"
"           \"key\": \"start-screen-button\",\n"
"           \"font-face\": \"NotoSans-Bold.ttf\",\n"
"           \"font-point\": 24,\n"
"           \"font-color\": [255, 255, 255, 255],\n"
"           \"position\": [10, 43],\n"
"           \"visible\": true,\n"
"           \"text\": \"Quit to menu\"\n"
"       },\n"
"       {\n"
"           \"key\": \"quit-button\",\n"
"           \"font-face\": \"NotoSans-Bold.ttf\",\n"
"           \"font-point\": 24,\n"
"           \"font-color\": [255, 255, 255, 255],\n"
"           \"position\": [10, 81],\n"
"           \"visible\": true,\n"
"           \"text\": \"Quit\"\n"
"       }\n"
"    ]\n"
"}\n";

PausedGameScreenState::PausedGameScreenState()
{
    canvas.InitializeJson(initial_canvas);
}

void PausedGameScreenState::Draw()
{
    State::Clear();
    canvas.Draw();
    SDL_RenderPresent(renderer);
}

void PausedGameScreenState::HandleInput() {
    
    SDL_Event event;
    while (SDL_PollEvent(&event)) {

        if (event.type == SDL_QUIT) {
            State::quit = true;
        }

        if (event.type == SDL_MOUSEMOTION) {
            Label2* menu_item = canvas.GetMenuItemClicked(event.motion.x, event.motion.y);
            // event.motion coordinates are adjusted for the size of the window when resized
            mouse_x = event.motion.x;
            mouse_y = event.motion.y;
            if (menu_item != nullptr) {
                canvas.selected_menu_key = menu_item->GetKey();
            }
            else {
                canvas.selected_menu_key = "";
            }
        }

        if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT && event.button.state == SDL_RELEASED) {
            Label2* menu_item = canvas.GetMenuItemClicked(mouse_x, mouse_y);
            MenuClick(menu_item);
            return;
        }
    }
}

// this function deletes "this" so always return after calling it.
void PausedGameScreenState::MenuClick(Label2* menu_item)
{
    if (menu_item == nullptr) {
        return;
    }

    std::string key = menu_item->GetKey();

    if (key == "continue-button") {
        StateChanger::ChangeState("GameScreen");
        return;
    }

    if (key == "start-screen-button") {
        StateChanger::ChangeState("StartScreen");
        return;
    }
 
    State::quit = true;
    return;
}

void PausedGameScreenState::DeleteThis()
{
    delete this;
}