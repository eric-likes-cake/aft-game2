#include <iostream>

#include "SDL.h"
#include "SDL_ttf.h"

#include "state/state.h"
#include "state/state_changer.h"

using namespace EGC2;

const int       State::kScreenWidth     = 640;
const int       State::kScreenHeight    = 480;
State           *State::state           = nullptr;
bool            State::quit             = false;
Aft::Game       State::game             = Aft::Game();
SDL_Window      *State::window          = nullptr;
SDL_Renderer    *State::renderer        = nullptr;

State::State() : canvas(renderer) {
    InitStatic();
}

void State::Clear() {

    if (SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255) != 0) {
        std::cerr << "Error setting draw color in State::Clear(): " << SDL_GetError() << std::endl;
        quit = true;
    }
    
    SDL_RenderClear(renderer);
}

bool State::IsQuitted()
{
    return quit;
}

void State::InitStatic() {

    static bool init = false;
    
    if (init) {
        return;
    }
    
    init = true;

    if (SDL_WasInit(SDL_INIT_EVERYTHING) != SDL_INIT_EVERYTHING) {
        if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
            std::cerr << "Error starting SDL in State::InitStatic: " << SDL_GetError() << std::endl;
            quit = true;
        }
        
        if (TTF_Init() < 0) {
            std::cerr << "Error starting TTF in State::InitStatic: " << TTF_GetError() << std::endl;
            quit = true;
        }
    }
    
    window = SDL_CreateWindow("Amazing Falling Tetromino Game", 100, 100, kScreenWidth, kScreenHeight, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    
    if (window == nullptr) {
        std::cerr << "Error creating window in State::InitStatic: " << SDL_GetError() << std::endl;
        quit = true;
    }
    
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
    SDL_RenderSetLogicalSize(renderer, kScreenWidth, kScreenHeight);
    
    if (renderer == nullptr) {
        std::cerr << "Error creating renderer in State::InitStatic: " << SDL_GetError() << std::endl;
        quit = true;
    }
    
    if (SDL_SetRenderDrawColor(renderer, 50, 50, 255, 255) != 0) {
        std::cerr << "Error setting draw color in State::InitStatic: " << SDL_GetError() << std::endl;
        quit = true;
    }
    
    //SDL_RenderClear(renderer);
    if (SDL_RenderFillRect(renderer, NULL) != 0) {
        std::cerr << "Error filling rect in State::InitStatic: " << SDL_GetError() << std::endl;
        quit = true;
    }

    canvas = Canvas(renderer);

    SDL_RenderPresent(renderer);
}
