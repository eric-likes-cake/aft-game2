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

static const char *editlabeljson = 
    "{\n"
    "    \"labels\": [\n"
    "       {\n"
    "           \"key\": \"label-key-label\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [340, 215],\n"
    "           \"text\": \"Label key:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"label-key-input\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [415, 215],\n"
    "           \"text\": \"label2\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"text-label\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [340, 247],\n"
    "           \"text\": \"Text:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"label-text-input\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [415, 247],\n"
    "           \"text\": \"label-text\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"font-face-label\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [340, 275],\n"
    "           \"text\": \"Font face:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"font-face-input\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [415, 275],\n"
    "           \"text\": \"NotoSans-Regular.ttf\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"font-point-label\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [340, 305],\n"
    "           \"text\": \"Font point:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"font-point-input\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [415, 305],\n"
    "           \"text\": \"12\"\n"
    "       },\n"
    "    ],\n"
    "}\n";

static struct {
    bool drag;
    bool label_edit = false;
    std::string label_edit_key;
} state;

EngineState::EngineState(Context& context)
{
    engine_buttons_visible = true;
    canvas.InitializeJson(initial_labels, context.renderer);
    editlabel.InitializeJson(editlabeljson, context.renderer);
}

void EngineState::Draw(Context& context)
{
    if (engine_buttons_visible) {
        SDL_Rect buttons = {0, 0, Context::kScreenWidth, 20};
        SDL_SetRenderDrawColor(context.renderer, 226, 226, 226, 255);
        SDL_RenderFillRect(context.renderer, &buttons);
    }
    
    State::Draw(context);
    workspace.DrawLabels();
    
    if (engine_buttons_visible) {
        canvas.DrawLabels();
    }
    
    if (engine_buttons_visible && state.label_edit) {
        editlabel.DrawLabels();
    }
}

void EngineState::HandleInput(Context& context)
{
    static int finalized_id = 1;
    Label2 *label = nullptr;
    int clickx = 0, clicky = 0;
    
    SDL_Event event;
    while (SDL_PollEvent(&event)) {

        // handles mouse button
        if (!state.drag && SDL_GetMouseState(&clickx, &clicky) & SDL_BUTTON(SDL_BUTTON_LEFT)) {
            label = canvas.GetLabelClicked(clickx, clicky);
            if (label != nullptr) {
                std::cout << label->GetText() << " state: " << event.button.state << std::endl;
                if (label->GetText() == "Emit JSON") {
                    workspace.EmitJson();
                }
            }
        }
        
        // handles textual input
        workspace.HandleEvent(event);
        editlabel.HandleEvent(event);
        
        switch (event.type) {
            case SDL_QUIT:
                context.quit = true;
                break;
            case SDL_KEYDOWN:
                // control key shortcuts
                if ((event.key.keysym.mod & KMOD_CTRL) != 0) {
                    if (event.key.keysym.sym == SDLK_h) {
                        engine_buttons_visible = !engine_buttons_visible;
                    }
                    if (event.key.keysym.sym == SDLK_l) {
                        workspace.AddLabel("new-label", Label2(workspace.GetManagedFont("NotoSans-Regular.ttf", 12), context.renderer, {0, 0, 0, 255}, {200, 200, 0, 0}, "[New Label]"));
                        workspace.AddLabel("new-label-coordinates", Label2(workspace.GetManagedFont("NotoSans-Regular.ttf", 12), context.renderer, {0, 0, 0, 255}, {200, 214, 0, 0}, "(10, 34)"));
                        workspace.SetInput("new-label");
                        editlabel.SetInput("label-key-input");
                        state.label_edit = true;
                    }
                }
                // stop editing textual input on escape
                switch (event.key.keysym.sym) {
                    case SDLK_RETURN:
                    case SDLK_RETURN2:
                    case SDLK_KP_ENTER:
                        workspace.StopInput();
                        workspace.RenameLabel("new-label", "finalized-" + std::to_string(finalized_id++));
                        workspace.DeleteLabel("new-label-coordinates");
                        state.label_edit = false;
                        break;
                }
                break;
            case SDL_MOUSEMOTION:
                if (state.drag) {
                    label = workspace.GetLabel("new-label");
                    int label_height = 0;
                    if (label != nullptr) {
                        label->SetRect({event.motion.x, event.motion.y, 0 ,0});
                        label_height = label->GetRect().h;
                    }
                    label = workspace.GetLabel("new-label-coordinates");
                    if (label != nullptr) {
                        label->SetRect({event.motion.x, event.motion.y + label_height, 0 ,0});
                        std::ostringstream newtext;
                        newtext << "(" << event.motion.x << ", " << event.motion.y << ")";
                        label->SetText(newtext.str());            
                    }
                }
                break;
            case SDL_MOUSEBUTTONDOWN:
                state.drag = true;
                break;
            case SDL_MOUSEBUTTONUP:
                state.drag = false;
                finalized_id++;
                break;
        }
    }
}
