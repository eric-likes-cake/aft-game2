#include <string>

#include "SDL.h"

#include "games/aft/record.h"
#include "state/state.h"
#include "state/state_changer.h"
#include "state/aft/game_over_screen_state.h"

#include "textentity/canvas.h"
#include "textentity/label.h"

using namespace EGC2;
using namespace EGC2::Aft;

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
    "    ]\n"
    "}\n";

GameOverScreenState::GameOverScreenState()
{
    canvas.InitializeJson(initial_canvas);
    std::string score = std::to_string(std::get<Aft::Game>(game).GetScore());
    canvas.GetLabel("score-display-label").SetText(score);
    canvas.GetLabel("name-input").SetText("");
    canvas.SetInput("name-input");
}

void GameOverScreenState::Draw() {
    State::Clear();
    canvas.Draw();
    SDL_RenderPresent(renderer);
}

void GameOverScreenState::HandleInput() {
    
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        // inform the canvas of mouse position
        // and handle input
        canvas.HandleEvent(event);

        switch (event.type) {
        case SDL_QUIT:
            quit = true;
            return;
        case SDL_KEYUP:
            break;
        default:
            continue;
        }

        switch (event.key.keysym.sym) {
        case SDLK_RETURN:
        case SDLK_RETURN2:
        case SDLK_KP_ENTER:
            canvas.StopInput();
            break;
        default:
            continue;
        }

        std::string name = canvas.GetLabel("name-input").GetText();
        Record your_score(name, std::get<Aft::Game>(game).GetScore());

        if (your_score.IsValid()) {
            your_score.Save();
            StateChanger::ChangeState("StartScreen");
            return;
        }
    }
}

void GameOverScreenState::DeleteThis()
{
    delete this;
}
