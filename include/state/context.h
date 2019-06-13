#include "SDL.h"

#include "game.h"
#include "record.h"

#ifndef CONTEXT_H_DEFINED
#define CONTEXT_H_DEFINED

// forward declarations for context to use state
class State;
class StartScreenState;
class DifficultyScreenState;
class GameScreenState;
class PausedGameScreenState;
class GameOverScreenState;
class EngineState;

class Context
{
    Game& game;
    State *state;
    bool quit;
    SDL_Window *window;
    SDL_Renderer *renderer;

public:
    static const int kScreenWidth;
    static const int kScreenHeight;

public:
    Context(Game& game, bool quit);
    bool IsQuitted();
    void Action();
    friend class State;
    friend class StartScreenState;
    friend class DifficultyScreenState;
    friend class GameScreenState;
    friend class PausedGameScreenState;
    friend class GameOverScreenState;
    friend class EngineState;
};

#endif
