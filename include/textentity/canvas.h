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
        // from menu item group key to group_id
        std::map<std::string, int> group_id;
        // unique instance of each font, key is defined in GetFont()
        std::map<std::string, TTF_Font *> unique_fonts;
        // labels (label_id value is element index)
        std::vector<Label2> labels;
        // if a label is deleted it will be marked here
        std::vector<bool> deleted;
        // SDL surfaces (label_id value is element index)
        std::vector<SDL_Surface *> surfaces;
        // SDL textures (label_id value is element index)
        std::vector<SDL_Texture *> textures;
        /* Each label has a group. This data structure is like a disjoint set. Having
         * label_groups allows us to know if labels are in the same group, by comparing
         * their group_id int quickly instead of comparing their group_id key.
         * (label_id value is element index.)
         * (group_id value is the value stored at that index.) */
        std::vector<int> label_groups;
        /* unique group area is like a bounding box around all labels in
         * the group. the element index is the groups/group_id above. for
         * now, all labels are left aligned (group_area.x) with the same
         * width (group_area.w). the first label is positioned at
         * group_area.y. All label heights are based on their font-point. */
        std::vector<SDL_Rect> group_areas;
        /* the number of groups (including labels in their own group) */
        int group_count;
        // mouse state
        int mouse_x;
        int mouse_y;
        // this is the key matching an existing label
        std::string input_key;
        Input input;
    public:
        static const int kMenuItemBackgroundBorder = 5;
    public:
        Canvas(SDL_Renderer *);
        ~Canvas();
        void AddLabel(Label2 label);
        bool HasLabel(std::string);
        Label2& GetLabel(std::string key);
        /* Call the given function for each label in the canvas.
         * Return true to continue, false to break */
        void ForEach(std::function<bool(Label2 &)>);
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
        void RecalculateGroupPositionAndDimensions(std::string);
        SDL_Rect GetGroupRect(std::string group_key);
    private:
        TTF_Font *GetFont(std::string font_name, int font_size);
        // int is index to data structures
        void CreateSurfaceTextureAndFont(int);
        // int is index to data structures
        bool LabelGood(int);
        static void AddRectToBoundingBox(SDL_Rect& bounding_box, SDL_Rect rect);
    };
}

#endif
