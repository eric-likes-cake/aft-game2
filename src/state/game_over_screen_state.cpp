#include <iostream>

#include "SDL.h"

#include "state/context.h"
#include "state/state.h"
#include "state/game_over_screen_state.h"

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
}

void GameOverScreenState::Draw(Context& context) {
    
    State::Draw(context);
}

void GameOverScreenState::HandleInput(Context& context) {
    
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        
        if (event.type == SDL_QUIT) {
            context.quit = true;
        }
        
        if (event.type == SDL_KEYDOWN) {
            switch (event.key.keysym.sym) {
                default:
                    std::cout << "unhandled key: " << SDL_GetKeyName(event.key.keysym.sym) << std::endl;
            }
        }
    }
}
