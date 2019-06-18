#include <iostream>
#include "SDL.h"

#include "state/context.h"
#include "state/state.h"
#include "state/paused_game_screen_state.h"
#include "state/game_screen_state.h"
#include "state/start_screen_state.h"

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

PausedGameScreenState::PausedGameScreenState(Context& context) {
    canvas.InitializeJson(initial_canvas, context.renderer);
}

void PausedGameScreenState::Draw(Context& context) {
    
    canvas.Draw();
}

void PausedGameScreenState::HandleInput(Context& context) {
    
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
void PausedGameScreenState::MenuClick(Label2* menu_item, Context& context)
{
    if (menu_item == nullptr) {
        return;
    }

    std::string key = menu_item->GetKey();

    if (key == "continue-button") {
        delete this;
        context.state = new GameScreenState(context);
        return;
    }

    if (key == "start-screen-button") {
        delete this;
        context.state = new StartScreenState(context);
        return;
    }
 
    context.quit = true;
    return;
}