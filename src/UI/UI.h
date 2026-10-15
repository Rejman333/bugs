#pragma once
#include "raylib.h"
#include "UIStyle.h"

void UI_BeginFrame();

void UI_Render();

bool UI_Button(const char *text, Rectangle bounds);

bool UI_ButtonStyled(const char *text, Rectangle bounds, const UIButtonStyle *style);

bool UI_Slider(
    const char *text,
    Rectangle bounds,
    float *value,
    float min,
    float max
);

bool UI_WantsMouse();
