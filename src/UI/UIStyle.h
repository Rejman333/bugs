#pragma once
#include "raylib.h"

typedef struct {
    Color background;
    Color hovered;
    Color pressed;

    Color border;
    Color text;

    int fontSize;
    float borderWidth;
} UIButtonStyle;


extern const UIButtonStyle UI_BUTTON_DEFAULT;
extern const UIButtonStyle UI_BUTTON_DANGER;