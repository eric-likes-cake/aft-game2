#include "SDL.h"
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
static const int kScoreX = kBlockSize * GRID_COLUMNS + 25;
static const int kScoreHeight = 25;

static SDL_Color GetColor(BlockColor);

GameScreenState::GameScreenState(Context& context) {
    
    SDL_Color black = {0, 0, 0, SDL_ALPHA_OPAQUE};
    
    Label label1(1, "score:", black, {kScoreX, kScoreHeight * 1, 0, 0}, context.renderer);
    Label label2(
        2,
        std::to_string(context.game.GetScore()),
        black,
        {kScoreX + label1.rect.w + kHorizontalLabelSpace, kScoreHeight * 1, 0, 0},
        context.renderer
    );
    Label label3(3, "level:", black, {kScoreX, kScoreHeight * 2, 0, 0}, context.renderer);
    Label label4(
        4,
        context.game.GetLevelName(),
        black,
        {kScoreX + label3.rect.w + kHorizontalLabelSpace, kScoreHeight * 2, 0, 0},
        context.renderer
    );
    
    std::vector<Record> top_scores = Record::GetTopScores();
    
    if (!top_scores.empty()) {
        
        Label label5(5, "top score:", black, {kScoreX, kScoreHeight * 3, 0, 0}, context.renderer);
        Label label6(
            6,
            top_scores[0].GetName() + " " + std::to_string(top_scores[0].GetScore()),
            black,
            {kScoreX + label5.rect.w + kHorizontalLabelSpace, kScoreHeight * 3, 0, 0},
            context.renderer
        );
        labels.push_back(label5);
        labels.push_back(label6);
    }
    
    Label label7(7, "next block:", black, {kScoreX, kScoreHeight * 4, 0, 0}, context.renderer);
    Label label8(8, "Press P to pause", black, {kScoreX, 400, 0, 0}, context.renderer);
    
    labels.push_back(label1);
    labels.push_back(label2);
    labels.push_back(label3);
    labels.push_back(label4);
    labels.push_back(label7);
    labels.push_back(label8);
    
    selected_menu = menu_items.begin();
    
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
            SDL_Color sdlcolor = GetColor(color);
            
            if (color != none) {
                
                block_rect = {
                    game_board_rect.x + x * kBlockSize,
                    game_board_rect.y + game_board_rect.h - (y + 1) * kBlockSize,
                    kBlockSize,
                    kBlockSize
                };
                SDL_SetRenderDrawColor(context.renderer, sdlcolor.r, sdlcolor.g, sdlcolor.b, sdlcolor.a);
                SDL_RenderFillRect(context.renderer, &block_rect);
                SDL_SetRenderDrawColor(context.renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
                SDL_RenderDrawRect(context.renderer, &block_rect);
            }
        }
    }
    
    Block next_block = context.game.GetNextBlock();
    SDL_Color sdlcolor = GetColor(next_block.color);
    
    for (auto it: next_block.plot) {
        
        int x = (int) it.x;
        int y = (int) it.y;
        
        block_rect = {
            kScoreX + x * kBlockSize - 3 * kBlockSize,
            game_board_rect.y + game_board_rect.h - (y + 1) * kBlockSize + kScoreHeight * 6,
            kBlockSize,
            kBlockSize
        };
        SDL_SetRenderDrawColor(context.renderer, sdlcolor.r, sdlcolor.g, sdlcolor.b, sdlcolor.a);
        SDL_RenderFillRect(context.renderer, &block_rect);
        SDL_SetRenderDrawColor(context.renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderDrawRect(context.renderer, &block_rect);
    }
    
    if (context.game.IsGameOver()) {
        delete this;
        context.state = new GameOverScreenState(context);
        return;
    }
    
    // check if any of the labels need updating
    
    static int score = context.game.GetScore();
    
    if (context.game.GetScore() != score) {
        delete this;
        context.state = new GameScreenState(context);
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

static SDL_Color GetColor(BlockColor color) {
    switch (color) {
        case green1:
            return {86, 255, 92, SDL_ALPHA_OPAQUE};
        case green2:
            return {31, 127, 34, SDL_ALPHA_OPAQUE};
        case green3:
            return {100, 250, 180, SDL_ALPHA_OPAQUE};
        case blue1:
            return {84, 216, 255, SDL_ALPHA_OPAQUE};
        case blue2:
            return {7, 198, 255, SDL_ALPHA_OPAQUE};
        case blue3:
            return {4, 99, 27, SDL_ALPHA_OPAQUE};
        case red1:
            return {255, 116, 76, SDL_ALPHA_OPAQUE};
        case red2:
            return {127, 28, 0, SDL_ALPHA_OPAQUE};
        case red3:
            return {255, 56, 0, SDL_ALPHA_OPAQUE};
        case white:
            return {255, 255, 255, SDL_ALPHA_OPAQUE};
        case none:
            return {0, 0, 0, SDL_ALPHA_OPAQUE};
    }
}
