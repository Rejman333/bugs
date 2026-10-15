#include "UI.h"
#include "UIInternal.h"

#define UI_MAX_COMMANDS 1024

static UICommand commands[UI_MAX_COMMANDS];
static int commandCount = 0;

static bool uiWantsMouse = false;
static bool uiMouseCaptured = false;

static bool UI_RegisterMouseArea(Rectangle bounds) {
    bool hovered = CheckCollisionPointRec(
        GetMousePosition(), bounds
    );

    if (hovered) {
        uiWantsMouse = true;
    }

    if (hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        uiMouseCaptured = true;
    }

    return hovered;
}

void UI_BeginFrame() {
    commandCount = 0;

    uiWantsMouse = uiMouseCaptured;

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        uiMouseCaptured = false;
    }
}

bool UI_WantsMouse() {
    return uiWantsMouse || uiMouseCaptured;
}

bool UI_ButtonStyled(const char *text, Rectangle bounds, const UIButtonStyle *style) {
    if (!text || !style)
        return false;

    if (commandCount + 3 > UI_MAX_COMMANDS)
        return false;

    float border = style->borderWidth;

    if (bounds.width <= 2 * border ||
        bounds.height <= 2 * border)
        return false;

    bool hovered = UI_RegisterMouseArea(bounds);

    bool pressed = hovered &&
                   IsMouseButtonDown(MOUSE_BUTTON_LEFT);

    bool clicked = hovered &&
                   IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    Color background = style->background;

    if (hovered)
        background = style->hovered;

    if (pressed)
        background = style->pressed;


    // Border
    commands[commandCount++] = (UICommand){
        .type = UI_DRAW_RECT,
        .data.rectangle = {
            .rect = bounds,
            .color = style->border
        }
    };

    // Background
    commands[commandCount++] = (UICommand){
        .type = UI_DRAW_RECT,
        .data.rectangle = {
            .rect = {
                bounds.x + border,
                bounds.y + border,
                bounds.width - border * 2,
                bounds.height - border * 2
            },
            .color = background
        }
    };

    // Text
    int textWidth = MeasureText(text, style->fontSize);

    commands[commandCount++] = (UICommand){
        .type = UI_DRAW_TEXT,
        .data.text = {
            .position = {
                bounds.x + (bounds.width - textWidth) / 2,
                bounds.y + (bounds.height - style->fontSize) / 2
            },
            .content = text,
            .fontSize = style->fontSize,
            .color = style->text
        }
    };

    return clicked;
}

bool UI_Button(const char *text, Rectangle bounds) {
    return UI_ButtonStyled(
        text,
        bounds,
        &UI_BUTTON_DEFAULT
    );
}

bool UI_Slider(
    const char *text,
    Rectangle bounds,
    float *value,
    float min,
    float max
) {
    return false;
};

void UI_Render() {
    for (int i = 0; i < commandCount; i++) {
        UICommand *cmd = &commands[i];

        switch (cmd->type) {
            case UI_DRAW_RECT:
                DrawRectangleRec(
                    cmd->data.rectangle.rect,
                    cmd->data.rectangle.color
                );
                break;

            case UI_DRAW_CIRCLE:
                DrawCircleV(
                    cmd->data.circle.position,
                    cmd->data.circle.radius,
                    cmd->data.circle.color
                );
                break;

            case UI_DRAW_TEXT:
                DrawText(
                    cmd->data.text.content,
                    (int) cmd->data.text.position.x,
                    (int) cmd->data.text.position.y,
                    cmd->data.text.fontSize,
                    cmd->data.text.color
                );
                break;
        }
    }
}
