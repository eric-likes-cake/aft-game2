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
    
    SDL_Renderer *renderer;
    // from label key to index of data in parallel structures below
    std::map<std::string, int> label_id;
    std::map<std::string, int> menu_item_id;
    // unique instance of each font, key is defined in GetFont()
    std::map<std::string, TTF_Font *> unique_fonts;
    // these three fields are parallel structures
    std::vector<Label2> labels;
    std::vector<SDL_Surface *> surfaces;
    std::vector<SDL_Texture *> textures;
    // mouse state
    int mouse_x;
    int mouse_y;
    // menu items are always the same width. Though we could probably do better,
    // this will have to do for now.
    int widest_menu_item_width;
    // this is the key matching an existing label
    std::string input_key;
    Input input;
    
public:
    Canvas(SDL_Renderer *);
    ~Canvas();
    void AddLabel(Label2 label);
    void AddMenuItem(Label2 label);
    Label2& GetLabel(std::string key);
    std::string GetLabelClicked(int x, int y);
    Label2& GetMenuItem(std::string key);
    std::string GetMenuItemClicked(int x, int y);
    void DeleteLabel(std::string key);
    void RenameLabel(std::string key, std::string newkey);
    void Draw();
    void EmitJson();
    void InitializeJson(std::string);
    void SetInput(std::string label_key);
    void StopInput();
    void HandleEvent(SDL_Event event);
    bool IsWithinRect(const SDL_Rect& rect);
    bool IsWithinRectWide(std::string);
private:
    TTF_Font *GetFont(std::string font_name, int font_size);
    // int is index to data structures
    void CreateSurfaceTextureAndFont(int);
    // int is index to data structures
    bool LabelGood(int);
};

#endif
