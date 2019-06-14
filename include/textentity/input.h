#include <string>

#ifndef AFT_GAME2_INPUT_H_INCLUDED
#define AFT_GAME2_INPUT_H_INCLUDED

class Input {
    std::string text;
    std::string composition;
    int cursor;
    int selection_length;
    bool focused;
public:
    Input();
    std::string GetText();
    void SetText(std::string);
    std::string GetComposition();
    int GetCursor();
    int GetSelectionLength();
    bool GetFocused();
    void SetFocused(bool);
    void HandleEvent(SDL_Event event);
};

#endif
