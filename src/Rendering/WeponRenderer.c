#include "WeponRenderer.h"

void WeaponDraw(CursorType type, Vector2 worldPos, float zoom) {
    if (type == CURSOR_NORMAL) return;

    Rectangle hitbox = GetWeaponHitbox(type, worldPos);

    DrawRectangleRec(
        hitbox,
        Fade(RED, 0.2f)
    );

    DrawRectangleLinesEx(
        hitbox,
        1.0f / zoom,
        RED
    );
};
