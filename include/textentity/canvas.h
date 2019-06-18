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
    
    std::map<std::string, Label2> labels;
    std::map<std::string, Label2> menu_items;
public:
    std::string selected_menu_key;
private:
    int widest_menu_item_width;
    std::map<std::pair<std::string, int>, TTF_Font*> fonts;
    // this is the key matching an existing label
    std::string input_key;
    Input input;
    
public:
    Canvas();
    ~Canvas();
    void AddLabel(Label2 label);
    void AddMenuItem(Label2 label);
    TTF_Font *GetFont(std::string font_name, int font_size);
    Label2 *GetLabel(std::string key);
    Label2 *GetLabelClicked(int x, int y);
    Label2 *GetMenuItem(std::string key);
    Label2 *GetMenuItemClicked(int x, int y);
    void DeleteLabel(std::string key);
    void RenameLabel(std::string key, std::string newkey);
    void Draw();
    void EmitJson();
    void InitializeJson(std::string, SDL_Renderer *);
    void SetInput(std::string label_key);
    void StopInput();
    void HandleEvent(SDL_Event event);
};

#endif
