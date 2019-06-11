#include <string>

#include "SDL.h"
#include "textentity/canvas.h"
#include "textentity/label.h"

Canvas::Canvas()
{
    
}

void Canvas::AddLabel(std::string identifier, Label2 label)
{
    labels[identifier] = label;
}

void Canvas::DeleteLabel(std::string identifier)
{
    auto element = labels.find(identifier);
    if (element != labels.end()) {
        labels.erase(element);
    }
}

