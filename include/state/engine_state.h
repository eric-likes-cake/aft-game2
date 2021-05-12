#include <string>
#include <vector>
#include "SDL.h"
#include "state/state.h"
#include <sstream>

#ifndef ENGINE_STATE_DEFINED
#define ENGINE_STATE_DEFINED

namespace EGC2 {
    class EngineState final : public State {
        // this canvas is where the tool will place new labels and generate json from
        Canvas workspace;
        int next_label_id;
        std::vector<std::string> menu_items;
        std::vector<std::string> other_labels;
        std::string dragged_wplabel;
        std::vector<SDL_Rect> menu_bg;
        std::stringstream ss;
    public:
        EngineState();
        void Draw();
        void HandleInput();
        void DeleteThis();
        void MenuClick();
        void CreateLabel();
        void CreateMenuItem();
        void RepositionMenuItems();
        void RemoveFromUpdateDeleteMenus(std::string key);
        void AddWorkspaceLabelsToEditSubmenus(std::string menukey, std::string cmd_prefix);
        void CloseMenus();
        void Drag(SDL_Event);
        void ApplyChanges();
    };
}

#endif
