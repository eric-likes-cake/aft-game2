#include "SDL.h"

#include "state/state.h"
#include "game.h"

#ifndef GAME_SCREEN_STATE_DEFINED
#define GAME_SCREEN_STATE_DEFINED

class GameScreenState final : public State {
    SDL_Rect game_board_rect;
    int current_score;
    Level current_level;
    SDL_Rect next_block_position;
public:
    GameScreenState();
    void Draw();
    void HandleInput();
    void DeleteThis();
};

#endif
