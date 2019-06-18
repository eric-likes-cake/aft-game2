#include <vector>
#include <iostream>
#include <algorithm>
#include <stdio.h>
#include <sstream>

#include "SDL.h"

#include "state/context.h"
#include "state/state.h"
#include "state/start_screen_state.h"
#include "state/difficulty_screen_state.h"
#include "state/engine_state.h"
#include "record.h"

#include "textentity/canvas.h"
#include "textentity/label.h"

static const char* initial_canvas = 
    "{\n"
    "    \"labels\": [\n"
    "       {\n"
    "           \"key\": \"score-1\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [425, 232],\n"
    "           \"visible\": false,\n"
    "           \"text\": \"999\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"score-2\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [425, 265],\n"
    "           \"visible\": false,\n"
    "           \"text\": \"999\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"score-3\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [425, 298],\n"
    "           \"visible\": false,\n"
    "           \"text\": \"999\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"score-name-1\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [165, 232],\n"
    "           \"visible\": false,\n"
    "           \"text\": \"1. <player>\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"score-name-2\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [165, 265],\n"
    "           \"visible\": false,\n"
    "           \"text\": \"2. <player>\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"score-name-3\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [165, 298],\n"
    "           \"visible\": false,\n"
    "           \"text\": \"3. <player>\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"top-scores-header\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [260, 186],\n"
    "           \"visible\": false,\n"
    "           \"text\": \"Top Scores\"\n"
    "       }\n"
    "    ],\n"
    "    \"menu-items\": [\n"
    "       {\n"
    "           \"key\": \"start-button\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [255, 255, 255, 255],\n"
    "           \"position\": [10, 5],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Start a game\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"quit-button\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [255, 255, 255, 255],\n"
    "           \"position\": [10, 43],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Quit\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"clear-button\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [255, 255, 255, 255],\n"
    "           \"position\": [10, 81],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Clear top scores\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"engine-button\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [255, 255, 255, 255],\n"
    "           \"position\": [10, 119],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Go to Engine\"\n"
    "       }\n"
    "    ]\n"
    "}\n";

StartScreenState::StartScreenState(Context& context) {
    
    canvas.InitializeJson(initial_canvas, context.renderer);

    InitializeScores();
}
void StartScreenState::Draw(Context& context) {
    
    canvas.Draw();
}

void StartScreenState::HandleInput(Context& context) {

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        
        if (event.type == SDL_QUIT) {
            context.quit = true;
        }
        
        if (event.type == SDL_MOUSEMOTION) {
            Label2* menu_item = canvas.GetMenuItemClicked(event.motion.x, event.motion.y);
            if (menu_item != nullptr) {
                canvas.selected_menu_key = menu_item->GetKey();
            }
            else {
                canvas.selected_menu_key = "";
            }
        }

        if (event.type == SDL_MOUSEBUTTONUP) {
        }

        int mouse_x, mouse_y;
        bool left_clicked = SDL_GetMouseState(&mouse_x, &mouse_y) & SDL_BUTTON(SDL_BUTTON_LEFT);
        if (left_clicked) {
            Label2* menu_item = canvas.GetMenuItemClicked(mouse_x, mouse_y);
            MenuClick(menu_item, context);
            return;
        }
    }
}

// this function deletes "this" so always return after calling it.
void StartScreenState::MenuClick(Label2* menu_item, Context& context)
{
    if (menu_item == nullptr) {
        return;
    }
    std::string key = menu_item->GetKey();
    if (key == "start-button") {
        delete this;
        context.state = new DifficultyScreenState(context);
        return;
    }
    if (key == "quit-button") {
        context.quit = true;
        return;
    }
    if (key == "clear-button") {
        Record::DeleteScoresFile();
        InitializeScores();
        return;
    }
    if (key == "engine-button") {
        delete this;
        context.state = new EngineState(context);
        return;
    }

    return;
}

void StartScreenState::InitializeScores()
{
    static std::map<int, std::string> score_name_N = {
        {1, "score-name-1"},
        {2, "score-name-2"},
        {3, "score-name-3"},
    };
    static std::map<int, std::string> score_N = {
        {1, "score-1"},
        {2, "score-2"},
        {3, "score-3"},
    };
    
    std::vector<Record> top_scores = Record::GetTopScores();

    // hide the labels if there are no scores
    bool visible = top_scores.size() > 0;
    canvas.GetLabel("top-scores-header")->SetVisible(visible);
    
    for (int i = 1; i <= 3; i++) {
        canvas.GetLabel(score_name_N[i])->SetVisible(visible);
        canvas.GetLabel(score_N[i])->SetVisible(visible);
    }

    // add each record to its place in the canvas
    // TODO: get the widest width to make sure there's no overlapping with the actual scores
    int score_place = 1;
    std::vector<Record>::iterator it;
    for (it = top_scores.begin(); it != top_scores.end(); it++) {

        std::string label_text = std::to_string(score_place) + ". " + it->GetName();
        Label2* label = canvas.GetLabel(score_name_N[score_place]);
        label->SetText(label_text);
        label->SetVisible(true);
        label = canvas.GetLabel(score_N[score_place]);
        label->SetText(std::to_string(it->GetScore()));
        label->SetVisible(true);
        score_place += 1;
    }
}