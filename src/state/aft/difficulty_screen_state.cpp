#include "SDL.h"

#include "state/aft/difficulty_screen_state.h"
#include "games/aft/game.h"
#include "state/state.h"
#include "state/state_changer.h"
#include "textentity/canvas.h"

using namespace EGC2;
using namespace EGC2::Aft;

static const char* initial_canvas =
    "{\n"
    "    \"labels\": [\n"
    "       {\n"
    "           \"key\": \"easy-button\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [255, 255, 255, 255],\n"
    "           \"background-color\": [150, 150, 150, 255],\n"
    "           \"background-color-hover\": [50, 50, 50, 255],\n"
    "           \"menu-item-group\": \"top-menu\",\n"
    "           \"position\": [10, 5],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Easy\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"medium-button\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [255, 255, 255, 255],\n"
    "           \"background-color\": [150, 150, 150, 255],\n"
    "           \"background-color-hover\": [50, 50, 50, 255],\n"
    "           \"menu-item-group\": \"top-menu\",\n"
    "           \"position\": [10, 43],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Medium\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"hard-button\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [255, 255, 255, 255],\n"
    "           \"background-color\": [150, 150, 150, 255],\n"
    "           \"background-color-hover\": [50, 50, 50, 255],\n"
    "           \"menu-item-group\": \"top-menu\",\n"
    "           \"position\": [10, 81],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Hard\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"back-button\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [255, 255, 255, 255],\n"
    "           \"background-color\": [150, 150, 150, 255],\n"
    "           \"background-color-hover\": [50, 50, 50, 255],\n"
    "           \"menu-item-group\": \"top-menu\",\n"
    "           \"position\": [10, 119],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Go back\"\n"
    "       }\n"
    "    ]\n"
    "}\n";

DifficultyScreenState::DifficultyScreenState()
{
    canvas.InitializeJson(initial_canvas);
    // have to emplace the game object because we had to
    // delete the copy constructor
    State::game.emplace<Aft::Game>();
}

void DifficultyScreenState::Draw() {
    State::Clear();
    canvas.Draw();
    SDL_RenderPresent(renderer);
}

void DifficultyScreenState::HandleInput() {

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        canvas.HandleEvent(event);
        switch (event.type) {
        case SDL_QUIT:
            quit = true;
        case SDL_MOUSEBUTTONUP:
            if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT && event.button.state == SDL_RELEASED) {
                // this function might use state changer, which would call DeleteThis so always return after calling it.
                MenuClick();
                return;
            }
        }
    }
}

void DifficultyScreenState::DeleteThis()
{
    delete this;
}

void DifficultyScreenState::MenuClick()
{
    Aft::Game& game = std::get<Aft::Game>(State::game);

    if (canvas.IsWithinRectWide("easy-button")) {
        game.level = easy;
    }
    else if (canvas.IsWithinRectWide("medium-button")) {
        game.level = medium;
    }
    else if (canvas.IsWithinRectWide("hard-button")) {
        game.level = hard;
    }
    else if (canvas.IsWithinRectWide("back-button")) {
        StateChanger::ChangeState("StartScreen");
        return;
    }
    else {
        // user did not click on a button
        return;
    }

    StateChanger::ChangeState("AftGameScreen");
    game.StartGame();
}