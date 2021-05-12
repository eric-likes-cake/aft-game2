#include <vector>
#include <string>
#include <memory>
#include <variant>

#include "SDL.h"
#include "SDL_ttf.h"

#include "SDL.h"
#include "textentity/canvas.h"
#include "games/aft/game.h"

#ifndef STATE_H_INCLUDED
#define STATE_H_INCLUDED

namespace EGC2 {
    using GameVariant = std::variant<Aft::Game>;

    class State {
    public:
        static const int kScreenWidth;
        static const int kScreenHeight;
        static GameVariant game;
        static State *state;
        static bool quit;
        static SDL_Window *window;
        static SDL_Renderer *renderer;
    protected:
        Canvas canvas;
    public:
        State();
        virtual void Draw() = 0;
        virtual void HandleInput() = 0;
        virtual void DeleteThis() = 0;
        void Clear();
        bool IsQuitted();
    private:
        void InitStatic();
    };
}

#endif
