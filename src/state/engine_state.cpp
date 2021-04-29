#include <iostream>
#include <string>
#include <array>
#include <sstream>
#include <memory.h>
#include <stdio.h>
#include <chrono>
#include <ctime>

#include "SDL.h"
#include "SDL_ttf.h"

#include "state/state_changer.h"
#include "state/engine_state.h"

#include "textentity/canvas.h"
#include "textentity/label.h"

static const char *menu_bar_labels = 
    "{\n"
    // "    \"background-color\": [226, 226, 226, 255],\n"
    // "    \"background-color-area\": [0, 0, %KSCREENWIDTH%, 20],\n"
    "    \"labels\": [\n"
    "       {\n"
    "           \"key\": \"FileMenuButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color-hover\": [150, 150, 150, 255],\n"
    "           \"position\": [10, 1],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"File\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"SelectMenuButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color-hover\": [150, 150, 150, 255],\n"
    "           \"position\": [50, 1],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Select\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"DeleteMenuButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color-hover\": [255, 150, 150, 255],\n"
    "           \"position\": [100, 1],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Delete\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"ExitButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color-hover\": [150, 150, 150, 255],\n"
    "           \"position\": [604, 1],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Exit\"\n"
    "       }\n"
    "    ]\n"
    "}\n";

EngineState::EngineState() : workspace(renderer)
{
    canvas.InitializeJson(menu_bar_labels);
}

void EngineState::Draw()
{
    State::Clear();
    
    workspace.Draw();
    canvas.Draw();
    
    SDL_RenderPresent(renderer);
}

void EngineState::HandleInput()
{
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        // inform the canvas of mouse position
        canvas.HandleEvent(event);

        switch (event.type) {
        case SDL_QUIT:
            quit = true;
            break;
        case SDL_MOUSEMOTION:
        case SDL_MOUSEBUTTONDOWN:
        case SDL_MOUSEBUTTONUP:
            if (event.button.button != SDL_BUTTON_LEFT || event.button.state != SDL_RELEASED) {
                break;
            }
            if (canvas.IsWithinRect(canvas.GetLabel("ExitButton").GetRect())) {
                StateChanger::ChangeState("StartScreen");
                return;
            }
            break;
        }
    }
}

void EngineState::DeleteThis()
{
    delete this;
}
