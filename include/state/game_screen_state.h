#include <SDL2/SDL.h>

#include "state/context.h"
#include "state/state.h"

#ifndef GAME_SCREEN_STATE_DEFINED
#define GAME_SCREEN_STATE_DEFINED

class GameScreenState : public State {
    SDL_Rect game_board_rect;
public:
    GameScreenState(Context& context);
    void Draw(Context& context);
    void HandleInput(Context& context);
};

#endif
