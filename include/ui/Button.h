#ifndef BUTTON_H
#define BUTTON_H

#include "raylib.h"
#include <string>
using namespace std;
class Button {
private:
    Rectangle bounds;
    string text;
    bool enabled;

public:
    Button(Rectangle bounds, const string& text);

    void draw() const;
    bool isHovered() const;
    bool isClicked() const;

    void setEnabled(bool enabled);
    void setBounds(Rectangle bounds);
};

#endif