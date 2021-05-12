#include "SDL.h"

#include "state/state_changer.h"
#include "state/aft/paused_game_screen_state.h"

using namespace EGC2;
using namespace EGC2::Aft;

static const char* initial_canvas =
"{\n"
"    \"labels\": [\n"
"       {\n"
"           \"key\": \"continue-button\",\n"
"           \"font-face\": \"NotoSans-Bold.ttf\",\n"
"           \"font-point\": 24,\n"
"           \"font-color\": [255, 255, 255, 255],\n"
"           \"background-color\": [150, 150, 150, 255],\n"
"           \"background-color-hover\": [50, 50, 50, 255],\n"
"           \"menu-item-group\": \"top-menu\",\n"
"           \"position\": [10, 5],\n"
"           \"visible\": true,\n"
"           \"text\": \"Continue\"\n"
"       },\n"
"       {\n"
"           \"key\": \"start-screen-button\",\n"
"           \"font-face\": \"NotoSans-Bold.ttf\",\n"
"           \"font-point\": 24,\n"
"           \"font-color\": [255, 255, 255, 255],\n"
"           \"background-color\": [150, 150, 150, 255],\n"
"           \"background-color-hover\": [50, 50, 50, 255],\n"
"           \"menu-item-group\": \"top-menu\",\n"
"           \"position\": [10, 43],\n"
"           \"visible\": true,\n"
"           \"text\": \"Main Menu\"\n"
"       },\n"
"       {\n"
"           \"key\": \"quit-button\",\n"
"           \"font-face\": \"NotoSans-Bold.ttf\",\n"
"           \"font-point\": 24,\n"
"           \"font-color\": [255, 255, 255, 255],\n"
"           \"background-color\": [150, 150, 150, 255],\n"
"           \"background-color-hover\": [50, 50, 50, 255],\n"
"           \"position\": [10, 440],\n"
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
        
        canvas.HandleEvent(event);
        
        switch (event.type) {
        case SDL_MOUSEBUTTONUP:
            break;
        case SDL_QUIT:
            quit = true;
        default:
            return;
        }

        if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT && event.button.state == SDL_RELEASED) {
            // this function deletes "this" so always return after calling it.
            MenuClick();
            return;
        }
    }
}

void PausedGameScreenState::MenuClick()
{
    if (canvas.IsWithinRectWide("continue-button")) {
        StateChanger::ChangeState("AftGameScreen");
    }
    else if (canvas.IsWithinRectWide("start-screen-button")) {
        StateChanger::ChangeState("StartScreen");
    }
    else if (canvas.IsWithinRectWide("quit-button")) {
        State::quit = true;
    }
}

void PausedGameScreenState::DeleteThis()
{
    delete this;
}