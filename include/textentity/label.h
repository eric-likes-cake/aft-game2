#include <string>
#include "SDL.h"

#ifndef AFT_GAME2_LABEL_H_INCLUDED
#define AFT_GAME2_LABEL_H_INCLUDED

namespace EGC2 {
    class Label2 {
        std::string label_key;
        std::string font_name;
        int font_size;
        SDL_Color font_color;
        SDL_Color background_color;
        SDL_Color background_color_hover;
        std::string menu_item_group;
        bool visible;
        SDL_Rect rect;
        std::string text;
        bool dirty;
    public:
        Label2();
        Label2(
            std::string label_key,
            std::string font_name,
            int font_size,
            SDL_Color font_color,
            SDL_Color background_color,
            SDL_Color background_color_hover,
            std::string menu_item_group,
            bool visible,
            SDL_Rect rect,
            std::string text
        );
        const std::string& GetKey() const;
        std::string GetFontName();
        int GetFontSize();
        SDL_Color GetFontColor();
        SDL_Color GetBackgroundColor();
        SDL_Color GetBackgroundColorHover();
        void SetBackgroundColor(SDL_Color);
        void SetBackgroundColorHover(SDL_Color);
        std::string GetMenuItemGroup();
        void SetFontColor(SDL_Color color);
        void SetFont(std::string, int);
        bool IsVisible();
        void SetVisible(bool);
        SDL_Rect& GetRect();
        void SetRect(SDL_Rect rect);
        std::string GetText();
        void SetText(std::string text);
        bool IsDirty();
        void SetDirty(bool);
    };
}

#endif
