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
    std::vector<Record> top_scores;
    SDL_Window *window;
    SDL_Renderer *renderer;

public:
    static const int kScreenWidth;
    static const int kScreenHeight;

public:
    Context(Game& _game, bool _quit, std::vector<Record> _top_scores);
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
