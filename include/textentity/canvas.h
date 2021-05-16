#include <vector>
#include <map>
#include <string>
#include <functional>

#include "SDL.h"
#include "SDL_ttf.h"

#include "textentity/label.h"
#include "textentity/input.h"

#ifndef AFT_GAME2_CANVAS_INCLUDED
#define AFT_GAME2_CANVAS_INCLUDED

namespace EGC2 {
    class Canvas {
        
        SDL_Renderer *renderer;
        // from label key to index of data in parallel structures below
        std::map<std::string, int> label_id;
        std::map<std::string, int> group_id;
        // unique instance of each font, key is defined in GetFont()
        std::map<std::string, TTF_Font *> unique_fonts;
        // these three fields are parallel structures
        std::vector<Label2> labels;
        std::vector<SDL_Surface *> surfaces;
        std::vector<SDL_Texture *> textures;
        // unique group area (height and width only)
        std::vector<SDL_Rect> group_area;
        // mouse state
        int mouse_x;
        int mouse_y;
        // this is the key matching an existing label
        std::string input_key;
        Input input;
        
    public:
        Canvas(SDL_Renderer *);
        ~Canvas();
        void AddLabel(Label2 label);
        bool HasLabel(std::string);
        Label2& GetLabel(std::string key);
        /* Call the given function for each label in the canvas.
         * Return true to continue, false to break */
        void ForEach(std::function<bool(const Label2 &)>);
        std::string GetLabelClicked(int x, int y);
        std::string GetLabelClicked();
        void DeleteLabel(std::string key);
        void RenameLabel(std::string key, std::string newkey);
        void Draw();
        std::string GetJson();
        void InitializeJson(std::string);
        void SetInput(std::string label_key);
        void StopInput();
        void HandleEvent(SDL_Event event);
        bool IsWithinRect(const SDL_Rect& rect);
        bool IsWithinRectWide(std::string);
        void Clear();
        void RecalculateGroupWidth(std::string);
    private:
        TTF_Font *GetFont(std::string font_name, int font_size);
        // int is index to data structures
        void CreateSurfaceTextureAndFont(int);
        // int is index to data structures
        bool LabelGood(int);
    };
}

#endif
