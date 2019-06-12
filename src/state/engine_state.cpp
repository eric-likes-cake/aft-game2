#include <iostream>
#include <string>
#include <array>
#include <sstream>
#include <memory.h>

#include "SDL.h"
#include "SDL_ttf.h"

#include "state/context.h"
#include "state/state.h"
#include "state/engine_state.h"

#include "textentity/canvas.h"
#include "textentity/label.h"
#include "textentity/menu.h"

static const int kBlockSize = 24;
static const int kHorizontalLabelSpace = 10;
static const int kScoreX = kBlockSize * GRID_COLUMNS + 25;
static const int kScoreHeight = 25;

static std::array<std::string, 4> help_text = {
    "Press L to create a new label.",
    "   Move the mouse to position the text.",
    "   Click to finalize.",
    "Press H to hide the help text."
};

static void ToggleHelpText(Canvas& canvas);

EngineState::EngineState(Context& context) {
    
    SDL_Color black = {0, 0, 0, SDL_ALPHA_OPAQUE};
    TTF_Font *help_text_font = canvas.GetManagedFont("NotoSans-Regular.ttf", 12);
    TTF_Font *label_font = canvas.GetManagedFont("NotoSans-Bold.ttf", 24);
    
    int i = 1;
    int y = 10;
    for (auto it: help_text) {
        std::stringstream keystream;
        keystream << "directions-label-" << i;
        Label2 label = Label2(help_text_font, context.renderer, black, {10, y, 0, 0}, it);
        canvas.AddLabel(keystream.str(), label);
        i += 1;
        y += 15;
    }
}

void EngineState::Draw(Context& context) {
    
    State::Draw(context);
    canvas.DrawLabels();
}

void EngineState::HandleInput(Context& context) {
    
    static int finalized_id = 1;
    Label2 *label = nullptr;
    
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        
        if (event.type == SDL_QUIT) {
            context.quit = true;
        }
        
        if (event.type == SDL_KEYDOWN) {
            switch (event.key.keysym.sym) {
                case SDLK_h:
                    ToggleHelpText(canvas);
                    break;
                case SDLK_l:
                    canvas.AddLabel("new-label", Label2(canvas.GetManagedFont("NotoSans-Bold.ttf", 24), context.renderer, {0, 0, 0, 255}, {10, 10, 0, 0}, "[New Label]"));
                    canvas.AddLabel("new-label-coordinates", Label2(canvas.GetManagedFont("NotoSans-Regular.ttf", 12), context.renderer, {0, 0, 0, 255}, {10, 34, 0, 0}, "(10, 34)"));
                    break;
                case SDLK_RETURN:
                case SDLK_RETURN2:
                case SDLK_KP_ENTER:
                    canvas.EmitJson();
                    break;
                default:
                    std::cout << "unhandled key: " << SDL_GetKeyName(event.key.keysym.sym) << std::endl;
            }
        }
        
        if (event.type == SDL_MOUSEMOTION) {
            
            label = canvas.GetLabel("new-label");
            if (label != nullptr) {
                label->SetRect({event.motion.x, event.motion.y, 0 ,0});
            }
            label = canvas.GetLabel("new-label-coordinates");
            if (label != nullptr) {
                label->SetRect({event.motion.x, event.motion.y + 24, 0 ,0});
                std::ostringstream newtext;
                newtext << "(" << event.motion.x << ", " << event.motion.y + 24 << ")";
                label->SetText(newtext.str());            
            }
        }
        
        if (event.type == SDL_MOUSEBUTTONUP) {
        
            canvas.RenameLabel("new-label", "finalized-" + std::to_string(finalized_id++));
            canvas.DeleteLabel("new-label-coordinates");
            
            finalized_id++;
        }
    }
}

static void ToggleHelpText(Canvas& canvas)
{
    SDL_Color black = {0, 0, 0, SDL_ALPHA_OPAQUE};
    SDL_Color hidden = {0, 0, 0, 0};
    
    int i = 1;

    for (auto it: help_text) {
        std::stringstream keystream;
        keystream << "directions-label-" << i;
        i += 1;

        Label2 *label = canvas.GetLabel(keystream.str());
        
        if (label == nullptr) {
            continue;
        }
        
        SDL_Color current_color = label->GetFontColor();
        
        if (memcmp(&current_color, &black, sizeof black) == 0) {
            label->SetFontColor(hidden);
        }
        else {
            label->SetFontColor(black);
        }
    }    
}
