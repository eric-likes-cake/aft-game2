#include <iostream>

#include "SDL.h"

#include "state/context.h"
#include "state/state.h"
#include "state/game_over_screen_state.h"
#include "state/start_screen_state.h"

#include "textentity/canvas.h"
#include "textentity/label.h"
#include "textentity/input.h"

static const char *initial_canvas = 
    "{\n"
    "    \"labels\": [\n"
    "       {\n"
    "           \"key\": \"game-over-label\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [250, 123],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Game Over\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"name-input\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [110, 330],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"New Label2\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"name-label\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [50, 235],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Enter your name\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"score-display-label\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [416, 330],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"New Label2\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"score-label\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [416, 235],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Score\"\n"
    "       }\n"
    "    ],\n"
    "    \"menu-items\": [\n"
    "    ]\n"
    "}\n";

GameOverScreenState::GameOverScreenState(Context& context) {
    
    canvas.InitializeJson(initial_canvas, context.renderer);
    std::string score = std::to_string(context.game.GetScore());
    canvas.GetLabel("score-display-label")->SetText(score);
    canvas.GetLabel("name-input")->SetText("");
    canvas.SetInput("name-input");
}

void GameOverScreenState::Draw(Context& context) {
    canvas.Draw();
}

void GameOverScreenState::HandleInput(Context& context) {
    
    Label2 *label;
    
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        
        if (event.type == SDL_QUIT) {
            context.quit = true;
        }
        
        // handles input
        canvas.HandleEvent(event);
        
        if (event.type == SDL_KEYDOWN) {
            switch (event.key.keysym.sym) {
                case SDLK_RETURN:
                case SDLK_RETURN2:
                case SDLK_KP_ENTER:
                    canvas.StopInput();
                    label = canvas.GetLabel("name-input");
                    if (label != nullptr) {
                        std::string name = label->GetText();
                        Record your_score(name, context.game.GetScore());
                        if (your_score.IsValid()) {
                            your_score.Save();
                        }
                        delete this;
                        context.state = new StartScreenState(context);
                        return;
                    }
                    break;
                default:
                    std::cout << "unhandled key: " << SDL_GetKeyName(event.key.keysym.sym) << std::endl;
            }
        }
    }
}
