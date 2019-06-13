#include "SDL.h"

#include "textentity/input.h"

Input::Input()
{
    focused = false;
    cursor = 0;
    selection_length = 0;
}

std::string Input::GetText()
{
    return text;
}

std::string Input::GetComposition()
{
    return composition;
}

int Input::GetCursor()
{
    return cursor;
}

int Input::GetSelectionLength()
{
    return selection_length;
}

bool Input::GetFocused()
{
    return focused;
}

void Input::SetFocused(bool focused)
{
    this->focused = focused;
    if (focused) {
        SDL_StartTextInput();
    }
    else {
        SDL_StopTextInput();
    }
}

void Input::HandleEvent(SDL_Event event)
{
    switch (event.type) {
            
        case SDL_KEYDOWN:
            if ((event.key.keysym.mod & KMOD_CTRL) != 0) {
                return;
            }
            switch (event.key.keysym.sym) {
                case SDLK_BACKSPACE:
                    text = text.substr(0, text.size() - 1);
                    break;
                case SDLK_RETURN:
                case SDLK_RETURN2:
                case SDLK_KP_ENTER:
                    SetFocused(false);
                    break;
            }
            break;
        case SDL_TEXTINPUT:
            text += event.text.text;
            break;
        case SDL_TEXTEDITING:
            composition = event.edit.text;
            cursor = event.edit.start;
            selection_length = event.edit.length;
            break;
    }
}
