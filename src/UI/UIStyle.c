#include "UIStyle.h"

const UIButtonStyle UI_BUTTON_DEFAULT = {
    .background = {40, 85, 155, 255},
    .hovered = {55, 120, 210, 255},
    .pressed = {30, 65, 120, 255},

    .border = {65, 100, 150, 255},
    .text = WHITE,

    .fontSize = 20,
    .borderWidth = 2.0f
};

const UIButtonStyle UI_BUTTON_DANGER = {
    .background = {170, 45, 55, 255},
    .hovered = {220, 60, 70, 255},
    .pressed = {120, 30, 40, 255},

    .border = {190, 70, 80, 255},
    .text = WHITE,

    .fontSize = 20,
    .borderWidth = 2.0f
};