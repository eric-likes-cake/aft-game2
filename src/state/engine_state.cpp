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

static const char *initial_labels = 
    "{\n"
    "    \"labels\": [\n"
    "       {\n"
    "           \"key\": \"EmitJsonButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [173, 1],\n"
    "           \"text\": \"Emit JSON\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"NewMenuButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [73, 1],\n"
    "           \"text\": \"New Menu\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"EditButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [142, 1],\n"
    "           \"text\": \"Edit\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"AddMenuItemButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [239, 1],\n"
    "           \"text\": \"Add Menu Item\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"NewLabelButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [4, 1],\n"
    "           \"text\": \"New Label\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"TrashButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [604, 1],\n"
    "           \"text\": \"Trash\"\n"
    "       },\n"
    "    ],\n"
    "}\n";

static bool engine_buttons_visible = true;

EngineState::EngineState(Context& context) {
    
    SDL_Color black = {0, 0, 0, SDL_ALPHA_OPAQUE};
    TTF_Font *help_text_font = canvas.GetManagedFont("NotoSans-Regular.ttf", 12);
}

void EngineState::Draw(Context& context) {

    if (engine_buttons_visible) {
        SDL_Rect buttons = {0, 0, Context::kScreenWidth, 20};
        SDL_SetRenderDrawColor(context.renderer, 226, 226, 226, 255);
        SDL_RenderFillRect(context.renderer, &buttons);
    }
    
    State::Draw(context);
    canvas.DrawLabels();
}

void EngineState::HandleInput(Context& context) {
    
    static int finalized_id = 1;
    Label2 *label = nullptr;
    
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        
        switch (event.type) {
            
            case SDL_QUIT:
                context.quit = true;
                break;
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_BACKSPACE) {
                    label = canvas.GetLabel("new-label");
                    if (label != nullptr) {
                        std::string currenttext = label->GetText();
                        label->SetText(currenttext.substr(0, currenttext.size() - 1));
                    }
                }
                if ((event.key.keysym.mod & KMOD_CTRL) != 0) {
                    if (event.key.keysym.sym == SDLK_h) {
                        engine_buttons_visible = !engine_buttons_visible;
                    }
                    if (event.key.keysym.sym == SDLK_l) {
                        canvas.AddLabel("new-label", Label2(canvas.GetManagedFont("NotoSans-Regular.ttf", 12), context.renderer, {0, 0, 0, 255}, {200, 200, 0, 0}, "[New Label]"));
                        canvas.AddLabel("new-label-coordinates", Label2(canvas.GetManagedFont("NotoSans-Regular.ttf", 12), context.renderer, {0, 0, 0, 255}, {200, 214, 0, 0}, "(10, 34)"));
                        SDL_StartTextInput();
                    }
                }
                switch (event.key.keysym.sym) {
                    case SDLK_RETURN:
                    case SDLK_RETURN2:
                    case SDLK_KP_ENTER:
                        canvas.EmitJson();
                        SDL_StopTextInput();
                        break;
                }
                break;
            case SDL_MOUSEMOTION:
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
                break;
            case SDL_MOUSEBUTTONUP:
                canvas.RenameLabel("new-label", "finalized-" + std::to_string(finalized_id++));
                canvas.DeleteLabel("new-label-coordinates");

                finalized_id++;
                break;
            case SDL_TEXTINPUT:
                label = canvas.GetLabel("new-label");
                if (label != nullptr) {
                    std::ostringstream newtext;
                    newtext << label->GetText() << event.text.text;
                    label->SetText(newtext.str());
                }
                break;
            case SDL_TEXTEDITING:
                //todo
                //std::cout << event.edit.text << std::endl;
                //std::cout << event.edit.start << std::endl;
                //std::cout << event.edit.length << std::endl;
                break;
        }
    }
}
