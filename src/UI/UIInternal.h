#pragma once
#include "raylib.h"

typedef enum {
    UI_DRAW_RECT,
    UI_DRAW_TEXT,
    UI_DRAW_CIRCLE
} UICommandType;

typedef struct {
    UICommandType type;

    union {
        struct {
            Rectangle rect;
            Color color;
        } rectangle;

        struct {
            Vector2 position;
            float radius;
            Color color;
        } circle;

        struct {
            Vector2 position;
            const char *content;
            int fontSize;
            Color color;
        } text;

    } data;
} UICommand;