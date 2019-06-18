#include "SDL.h"
#include <iostream>
#include <string>
#include <stdexcept>

#include "game.h"
#include "block.h"

#include "state/context.h"
#include "state/state.h"
#include "state/game_screen_state.h"
#include "state/paused_game_screen_state.h"
#include "state/game_over_screen_state.h"

static const char *initial_canvas = 
    "{\n"
    "    \"labels\": [\n"
    "       {\n"
    "           \"key\": \"level-display\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [413, 101],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"New Label2\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"level-label\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [270, 105],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"level:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"new-label-14\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [334, 410],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Press P to pause\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"next-block-label\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [1115, 285],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Next xt-tetromino-label\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"next-tetromino-label\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [339, 234],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Next tetromino\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"next-tetromino-position\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [420, 300],\n"
    "           \"visible\": false,\n"
    "           \"text\": \"X\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"score-display-label\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [417, 48],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"0\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"score-label\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [271, 48],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"score:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"top-score-display\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [416, 160],\n"
    "           \"visible\": false,\n"
    "           \"text\": \"<player> <score>\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"top-score-label\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [269, 160],\n"
    "           \"visible\": false,\n"
    "           \"text\": \"top-score:\"\n"
    "       }\n"
    "    ],\n"
    "    \"menu-items\": [\n"
    "    ]\n"
    "}\n";
static const int kBlockSize = 24;
static const int kBlockBorderWidth = 2;

static SDL_Color GetColor(BlockColor);

GameScreenState::GameScreenState(Context& context) {
    
    canvas.InitializeJson(initial_canvas, context.renderer);

    current_score = context.game.GetScore();
    current_level = context.game.GetLevel();
    canvas.GetLabel("score-display-label")->SetText(std::to_string(current_score));
    canvas.GetLabel("level-display")->SetText(context.game.GetLevelName());

    std::vector<Record> top_scores = Record::GetTopScores();
    
    if (!top_scores.empty()) {
        std::string display = top_scores[0].GetName() + " " + std::to_string(top_scores[0].GetScore());
        canvas.GetLabel("top-score-label")->SetVisible(true);
        canvas.GetLabel("top-score-display")->SetVisible(true);
        canvas.GetLabel("top-score-display")->SetText(display);
    }
    
    next_block_position = canvas.GetLabel("next-tetromino-position")->GetRect();

    game_board_rect = {0, 0, kBlockSize * GRID_COLUMNS, kBlockSize * GRID_ROWS};
}

void GameScreenState::Draw(Context& context) {
    
    canvas.Draw();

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
        
        double x = next_block_position.x + game_board_rect.x + (it.x - next_block.center.x) * kBlockSize;
        double y = next_block_position.y + game_board_rect.y + game_board_rect.h - (it.y + 1) * kBlockSize;

        block_rect = { (int) x, (int) y, kBlockSize, kBlockSize };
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
    
    // check if the level or the score need updating
    
    if (current_score != context.game.GetScore()) {
        current_score = context.game.GetScore();
        canvas.GetLabel("score-display-label")->SetText(std::to_string(current_score));
    }

    if (current_level != context.game.GetLevel()) {
        current_level = context.game.GetLevel();
        canvas.GetLabel("level-display")->SetText(context.game.GetLevelName());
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
        default:
            throw std::domain_error("BlockColor not found.");
    }
}
