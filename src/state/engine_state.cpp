#include <iostream>
#include <string>
#include <array>
#include <sstream>
#include <memory.h>
#include <stdio.h>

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
    "           \"text\": \"new-label\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"label-text-label\",\n"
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
    "           \"text\": \"New Label2\"\n"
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


static std::array<std::string, 4> edit_label_steps = {
    "label-key-input",
    "label-text-input",
    "font-face-input",
    "font-point-input",
};

static struct {
    bool drag;
    bool label_edit = false;
    int current_edit_label_step = 0;
    // this is normally new-label but it can be changed in the new
    // label form during the "label-key-input" step (first step).
    std::string new_label_name;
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
    Label2 *label = nullptr;
    int clickx = 0, clicky = 0;
    
    SDL_Event event;
    while (SDL_PollEvent(&event)) {

        // handles mouse button
        if (!state.drag && SDL_GetMouseState(&clickx, &clicky) & SDL_BUTTON(SDL_BUTTON_LEFT)) {
            Label2 *label = workspace.GetLabelClicked(clickx, clicky);
            if (label != nullptr) {
                if (label->GetKey() == "NewLabelButton") {
                    NewLabel(context);
                }
            }
            
            label = canvas.GetLabelClicked(clickx, clicky);
            if (label != nullptr) {
                if (label->GetKey() == "EmitJsonButton") {
                    workspace.EmitJson();
                }
                else if (label->GetKey() == "NewLabelButton") {
                    NewLabel(context);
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
                        NewLabel(context);
                    }
                }
                // apply change on enter
                switch (event.key.keysym.sym) {
                    case SDLK_RETURN:
                    case SDLK_RETURN2:
                    case SDLK_KP_ENTER:
                        ApplyLabelChange(event, context);
                        break;
                }
                break;
            case SDL_MOUSEMOTION:
                if (state.drag) {
                    label = workspace.GetLabel(state.new_label_name);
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
                break;
        }
    }
}

void EngineState::NewLabel(Context& context)
{
    SDL_Color black = {0, 0, 0, 255};
    Label2 new_label("new-label", "NotoSans-Regular.ttf", 12, black, nullptr, true, {200, 200, 0, 0}, context.renderer, "New Label2", nullptr, nullptr);
    Label2 coordinates("new-label-coordinates", "NotoSans-Regular.ttf", 12, black, nullptr, true, {200, 212, 0, 0}, context.renderer, "(200, 200)", nullptr, nullptr);
    workspace.AddLabel(new_label);
    workspace.AddLabel(coordinates);
    editlabel.SetInput("label-key-input");
    state.label_edit = true;
    state.new_label_name = "new-label";
}
/*
    "label-key-input",
    "label-text-input",
    "font-face-input",
    "font-point-input",
*/
void EngineState::ApplyLabelChange(SDL_Event event, Context& context)
{
    // nothing to do
    if (!state.label_edit) {
        return;
    }
    
    // get the current step and apply changes before proceeding to the next
    
    std::string& currentstep = edit_label_steps[state.current_edit_label_step];
    Label2 *inputlabel = editlabel.GetLabel(currentstep);
    Label2 *newlabel = workspace.GetLabel(state.new_label_name);
    
    if (inputlabel == nullptr) {
        std::cerr << "Error getting inputlabel: " << currentstep << std::endl;
        return;
    }
    
    if (newlabel == nullptr) {
        std::cerr << "Error getting newlabel: " << state.new_label_name << std::endl;
        return;
    }
    
    if (currentstep == "label-key-input") {
        // apply the label-key to the label called "new-label".
        workspace.RenameLabel("new-label", inputlabel->GetText());
        // from here on, we must edit the label with its new key.
        state.new_label_name = inputlabel->GetText();
        newlabel = workspace.GetLabel(inputlabel->GetText());
        if (newlabel == nullptr) {
            std::cerr << "Error getting newlabel (2): " << state.new_label_name << std::endl;
            return;
        }
    }

    else if (currentstep == "label-text-input") {
        newlabel->SetText(inputlabel->GetText());
    }
    
    else if (currentstep == "font-face-input") {
        TTF_Font *fontptr = editlabel.GetFont(inputlabel->GetText(), newlabel->GetFontSize());
        newlabel->SetFont(inputlabel->GetText(), newlabel->GetFontSize(), fontptr);
        printf("Font name: %s Font point: %d Font ptr: %p\n", newlabel->GetFontName().c_str(), newlabel->GetFontSize(), newlabel->GetFont());
    }
    
    else if (currentstep == "font-point-input") {
        // apply font point
        std::string entry = inputlabel->GetText();
        size_t failpos;
        int fontsize = std::stoi(entry, &failpos);
        if (failpos == 0) {
            std::cerr << "Error parsing font size input: " << entry << ". numbers ONLY!" << std::endl;
            fontsize = newlabel->GetFontSize();
        }
        TTF_Font *fontptr = editlabel.GetFont(newlabel->GetFontName(), fontsize);
        newlabel->SetFont(newlabel->GetFontName(), fontsize, fontptr);
        // stop editing and return
        workspace.DeleteLabel("new-label-coordinates");
        state.label_edit = false;
        state.current_edit_label_step = 0;
        editlabel.StopInput();
        workspace.StopInput();
        printf("Font name: %s Font point: %d Font ptr: %p\n", newlabel->GetFontName().c_str(), newlabel->GetFontSize(), newlabel->GetFont());
        return;
    }
    
    // proceed to the next step and enable input

    state.current_edit_label_step += 1;
    currentstep = edit_label_steps[state.current_edit_label_step];
    
    if (currentstep == "label-text-input") {
        workspace.SetInput(state.new_label_name);
        editlabel.SetInput("label-text-input");
        return;
    }
    
    if (currentstep == "font-face-input") {
        workspace.StopInput();
        editlabel.SetInput("font-face-input");
        return;
    }
    
    if (currentstep == "font-point-input") {
        editlabel.SetInput("font-point-input");
        return;
    }
}
