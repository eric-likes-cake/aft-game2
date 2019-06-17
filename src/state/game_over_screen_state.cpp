#include <iostream>

#include "SDL.h"

#include "state/context.h"
#include "state/state.h"
#include "state/game_over_screen_state.h"
#include "state/start_screen_state.h"

#include "textentity/canvas.h"
#include "textentity/label.h"
#include "textentity/input.h"

static const int kBlockSize = 24;
static const int kHorizontalLabelSpace = 10;
static const int kScoreX = kBlockSize * GRID_COLUMNS + 25;
static const int kScoreHeight = 25;

GameOverScreenState::GameOverScreenState(Context& context) {
    
    SDL_Color black = {0, 0, 0, SDL_ALPHA_OPAQUE};
    
    Label label1(1, "score:", black, { kScoreX, kScoreHeight * 1, 0, 0 }, context.renderer);
    Label label2(
        2,
        std::to_string(context.game.GetScore()),
        black,
        { kScoreX + label1.rect.w + kHorizontalLabelSpace, kScoreHeight * 1, 0, 0 },
        context.renderer
    );
    Label game_over_label(3, "Game Over", black, {250, 200, 0, 0}, context.renderer);
    labels.push_back(label1);
    labels.push_back(label2);
    labels.push_back(game_over_label);

    selected_menu = menu_items.begin();
    
    canvas.AddLabel(Label2("name-entry-label", "NotoSans-Bold.ttf", 15, black, nullptr, true, {100, 300, 0, 0}, context.renderer, "Enter your name: ", nullptr, nullptr));
    canvas.AddLabel(Label2("name-input", "NotoSans-Bold.ttf", 24, black, nullptr, true, {50, 320, 0, 0}, context.renderer, "", nullptr, nullptr));
    canvas.SetInput("name-input");
}

void GameOverScreenState::Draw(Context& context) {
    
    State::Draw(context);
    canvas.Draw();
}

void GameOverScreenState::HandleInput(Context& context) {
    
    Label2 *label;
    
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        
        if (event.type == SDL_QUIT) {
            context.quit = true;
        }
        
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
