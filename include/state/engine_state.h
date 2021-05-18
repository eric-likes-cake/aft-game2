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
        // Adds all your workspace's labels to the edit or delete menu
        void AddWorkspaceLabelsToEditSubmenus(std::string menukey, std::string cmd_prefix);
        void CloseMenus();
        void Drag(SDL_Event);
        void ApplyChanges();
        /* Shows an "Open file" dialog on all platforms and then loads
         * the selected JSON file into the workspace canvas. */
        void LoadWorkspaceFromFile();
        /* Shows a "save file" dialog on all platforms and then saves
         * the current workspace canvas as JSON. */
        void SaveWorkspaceToFile();
        // makes submenu backgrounds look a little nicer..
        SDL_Rect MenuPadding(SDL_Rect rect);
    };
}

#endif
