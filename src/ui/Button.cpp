#include "ui/Button.h"

Button::Button(Rectangle bounds, const std::string& text): bounds(bounds), text(text), enabled(true) {}

bool Button::isHovered() const {
    return enabled && CheckCollisionPointRec(GetMousePosition(), bounds);
}

bool Button::isClicked() const {
    return isHovered() && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void Button::setEnabled(bool enabled) {
    this->enabled = enabled;
}

void Button::setBounds(Rectangle bounds) {
    this->bounds = bounds;
}

void Button::draw() const {
    Color color = {45, 50, 60, 255};

    if (!enabled) {
        color = {30, 33, 38, 255};
    }
    else if (isHovered()) {
        color = {75, 85, 100, 255};
    }

    DrawRectangleRec(bounds, color);
    DrawRectangleLinesEx(bounds, 1, GRAY);

    int fontSize = 18;
    int textWidth = MeasureText(text.c_str(), fontSize);

    DrawText(
        text.c_str(),
        bounds.x + (bounds.width - textWidth) / 2,
        bounds.y + (bounds.height - fontSize) / 2,
        fontSize,
        enabled ? RAYWHITE : GRAY
    );
}