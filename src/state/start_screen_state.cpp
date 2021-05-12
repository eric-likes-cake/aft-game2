#include <vector>
#include <string>

#include "SDL.h"

#include "state/state_changer.h"
#include "state/start_screen_state.h"
#include "games/aft/record.h"

#include "textentity/canvas.h"
#include "textentity/label.h"

using namespace EGC2;
using namespace EGC2::Aft;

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
    "       },\n"
    "       {\n"
    "           \"key\": \"start-button\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [255, 255, 255, 255],\n"
    "           \"background-color\": [150, 150, 150, 255],\n"
    "           \"background-color-hover\": [50, 50, 50, 255],\n"
    "           \"menu-item-group\": \"top-menu\",\n"
    "           \"position\": [10, 5],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Start a game\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"clear-button\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [255, 255, 255, 255],\n"
    "           \"background-color\": [150, 150, 150, 255],\n"
    "           \"background-color-hover\": [50, 50, 50, 255],\n"
    "           \"menu-item-group\": \"top-menu\",\n"
    "           \"position\": [10, 43],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Clear top scores\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"engine-button\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [255, 255, 255, 255],\n"
    "           \"background-color\": [150, 150, 150, 255],\n"
    "           \"background-color-hover\": [50, 50, 50, 255],\n"
    "           \"menu-item-group\": \"top-menu\",\n"
    "           \"position\": [10, 81],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Go to Engine\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"quit-button\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 24,\n"
    "           \"font-color\": [255, 255, 255, 255],\n"
    "           \"background-color\": [150, 150, 150, 255],\n"
    "           \"background-color-hover\": [50, 50, 50, 255],\n"
    "           \"position\": [10, 440],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Quit\"\n"
    "       }\n"
    "    ]\n"
    "}\n";

StartScreenState::StartScreenState()
{
    canvas.InitializeJson(initial_canvas);
    InitializeScores();
}

void StartScreenState::Draw()
{
    State::Clear();
    canvas.Draw();
    SDL_RenderPresent(renderer);
}

void StartScreenState::HandleInput() {

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        canvas.HandleEvent(event);
        
        if (event.type == SDL_QUIT) {
            State::quit = true;
        }
        else if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT && event.button.state == SDL_RELEASED) {
            MenuClick();
            return;
        }
    }
}

void StartScreenState::DeleteThis()
{
    delete this;
}

void StartScreenState::MenuClick()
{
    if (canvas.IsWithinRectWide("start-button")) {
        StateChanger::ChangeState("AftDifficultyScreen");
    }
    else if (canvas.IsWithinRectWide("quit-button")) {
        State::quit = true;
    }
    else if (canvas.IsWithinRectWide("clear-button")) {
        Record::DeleteScoresFile();
        InitializeScores();
    }
    else if (canvas.IsWithinRectWide("engine-button")) {
        StateChanger::ChangeState("EngineScreen");
    }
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
    canvas.GetLabel("top-scores-header").SetVisible(visible);
    
    for (int i = 1; i <= 3; i++) {
        canvas.GetLabel(score_name_N[i]).SetVisible(false);
        canvas.GetLabel(score_N[i]).SetVisible(false);
    }

    // add each record to its place in the canvas
    // TODO: get the widest width to make sure there's no overlapping with the actual scores
    int score_place = 1;
    std::vector<Record>::iterator it;
    for (it = top_scores.begin(); it != top_scores.end(); it++) {

        std::string label_text = std::to_string(score_place) + ". " + it->GetName();
        Label2& label = canvas.GetLabel(score_name_N[score_place]);
        label.SetText(label_text);
        label.SetVisible(true);
        Label2& label2 = canvas.GetLabel(score_N[score_place]);
        label2.SetText(std::to_string(it->GetScore()));
        label2.SetVisible(true);
        score_place += 1;
    }
}