#include <SDL2/SDL.h>
#include <iostream>
#include <string>

#include "game.h"
#include "block.h"

#include "state/context.h"
#include "state/state.h"
#include "state/game_screen_state.h"
#include "state/paused_game_screen_state.h"
#include "state/game_over_screen_state.h"

static const int kBlockSize = 24;
static const int kBlockBorderWidth = 2;
static const int kHorizontalLabelSpace = 10;

GameScreenState::GameScreenState(Context& context __attribute__((unused))) {
    
    Label label;
    int next_y = 25;
    int score_x = kBlockSize * GRID_COLUMNS + 25;
    label = AddLabel(1, "score: ", context, score_x, next_y);
    AddLabel(2, std::to_string(context.game.GetScore()), context, score_x + label.rect.w + kHorizontalLabelSpace, next_y);
    
    next_y += 25;
    label = AddLabel(3, "level: ", context, score_x, next_y);
    AddLabel(4, context.game.GetLevelName(), context, score_x + label.rect.w + kHorizontalLabelSpace, next_y);
    
    if (!context.top_scores.empty()) {
        next_y += 25;
        label = AddLabel(5, "top score: ", context, score_x, next_y);
        std::string top_score = context.top_scores[0].GetName() + " " + std::to_string(context.top_scores[0].GetScore());
        AddLabel(6, top_score, context, score_x + label.rect.w + kHorizontalLabelSpace, next_y);
    }
    
    next_y += 25;
    AddLabel(7, "next block: ", context, score_x, next_y);
    
    AddLabel(8, "Press P to pause.", context, score_x, 400);
    
    game_board_rect = {0, 0, kBlockSize * GRID_COLUMNS, kBlockSize * GRID_ROWS};
}

void GameScreenState::Draw(Context& context) {
    
    State::Draw(context);
    
    SDL_SetRenderDrawColor(context.renderer, 0, 0, 0, 255);
    SDL_RenderFillRect(context.renderer, &game_board_rect);
    
    // game grid coordinates
    int x, y;
    
    // a segment of a tetromino
    SDL_Rect block_rect;

    context.game.Tick();
    
    for (x = 0; x < GRID_COLUMNS; x++) {
        for (y = 0; y < GRID_ROWS; y++) {
            
            BlockColor color = context.game.GetColorAt(x, y);
            
            if (color != none) {
                
                block_rect = {
                    game_board_rect.x + x * kBlockSize,
                    game_board_rect.y + game_board_rect.h - (y + 1) * kBlockSize,
                    kBlockSize,
                    kBlockSize
                };
                SDL_SetRenderDrawColor(context.renderer, 255, 255, 255, 255);
                SDL_RenderFillRect(context.renderer, &block_rect);
            }
        }
    }
    
    Block next_block = context.game.GetNextBlock();
    
    for (auto it: next_block.plot) {
        
    }
    
    if (context.game.IsGameOver()) {
        delete this;
        context.state = new GameOverScreenState(context);
    }
}

void GameScreenState::HandleInput(Context& context) {
    
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        
        if (event.type == SDL_QUIT) {
            context.quit = true;
        }
        
        if (event.type == SDL_KEYDOWN) {
            switch (event.key.keysym.sym) {
                case SDLK_UP:
                    context.game.RotateBlock();
                    break;
                case SDLK_DOWN:
                    context.game.TranslateBlock(down);
                    break;
                case SDLK_LEFT:
                    context.game.TranslateBlock(left);
                    break;
                case SDLK_RIGHT:
                    context.game.TranslateBlock(right);
                    break;
                case SDLK_p:
                    delete this;
                    context.state = new PausedGameScreenState(context);
                    break;
                case SDLK_q:
                    context.quit = true;
                    break;
                default:
                    std::cout << "unhandled key: " << SDL_GetKeyName(event.key.keysym.sym) << std::endl;
            }
        }
    }
}
