#include <iostream>
#include <algorithm>

#include "SDL.h"
#include "SDL_ttf.h"

#include "state/context.h"
#include "state/state.h"
#include "state/start_screen_state.h"
#include "record.h"

const int Context::kScreenWidth  = 640;
const int Context::kScreenHeight = 480;

Context::Context(Game& _game, bool _quit, std::vector<Record> _top_scores) :
    game(_game),
    quit(_quit),
    top_scores(_top_scores)
{
    if (SDL_WasInit(SDL_INIT_EVERYTHING) != SDL_INIT_EVERYTHING) {
        if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
            std::cerr << "Error starting SDL in Context constructor: " << SDL_GetError() << std::endl;
            quit = true;
        }
        
        if (TTF_Init() < 0) {
            std::cerr << "Error starting TTF in Context constructor: " << TTF_GetError() << std::endl;
            quit = true;
        }
    }
    
    window = SDL_CreateWindow("Amazing Falling Tetromino Game", 100, 100, kScreenWidth, kScreenHeight,
                              SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    
    if (window == nullptr) {
        std::cerr << "Error creating window in Context constructor: " << SDL_GetError() << std::endl;
        quit = true;
    }
    
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
    SDL_RenderSetLogicalSize(renderer, kScreenWidth, kScreenHeight);
    
    if (renderer == nullptr) {
        std::cerr << "Error creating renderer in Context constructor: " << SDL_GetError() << std::endl;
        quit = true;
    }
    
    if (SDL_SetRenderDrawColor(renderer, 50, 50, 255, 255) != 0) {
        std::cerr << "Error setting draw color in Context constructor: " << SDL_GetError() << std::endl;
        quit = true;
    }
    
    //SDL_RenderClear(renderer);
    if (SDL_RenderFillRect(renderer, NULL) != 0) {
        std::cerr << "Error filling rect in Context constructor: " << SDL_GetError() << std::endl;
        quit = true;
    }
    
    SDL_RenderPresent(renderer);

    state = new StartScreenState(*this);
};

bool Context::IsQuitted() {
    return quit;
};

void Context::Action() {
    
    if (quit) {
        return;
    }
    
    if (SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255) != 0) {
        std::cerr << "Error setting draw color in Context::Action(): " << SDL_GetError() << std::endl;
        quit = true;
    }
    
    SDL_RenderClear(renderer);
    
    state->Draw(*this);
    state->HandleInput(*this);
    
    SDL_RenderPresent(renderer);
}
