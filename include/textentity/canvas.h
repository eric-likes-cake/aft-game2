#include <vector>
#include <map>
#include <unordered_map>
#include <string>

#include "SDL.h"
#include "SDL_ttf.h"

#include "textentity/label.h"
#include "textentity/input.h"

#ifndef AFT_GAME2_CANVAS_INCLUDED
#define AFT_GAME2_CANVAS_INCLUDED

class Canvas {
    
    std::unordered_map<std::string, Label2> labels;
    std::map<std::pair<std::string, int>, TTF_Font*> fonts;
    // this is the reverse of fonts...
    std::map<TTF_Font*, std::pair<std::string, int>> font_info;
    // this is the key matching an existing label
    std::string input_key;
    Input input;
    
public:
    Canvas();
    ~Canvas();
    TTF_Font *GetManagedFont(std::string font_name, int font_point);
    void AddLabel(std::string key, Label2 label);
    Label2 *GetLabel(std::string key);
    Label2 *GetLabelClicked(int x, int y);
    void DeleteLabel(std::string key);
    void RenameLabel(std::string key, std::string newkey);
    void DrawLabels();
    void EmitJson();
    void InitializeJson(std::string, SDL_Renderer *);
    void SetInput(std::string label_key);
    void StopInput();
    void HandleEvent(SDL_Event event);
};

#endif
