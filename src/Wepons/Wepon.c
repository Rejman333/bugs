#include "Wepon.h"

WeaponStats GetWeaponStats(CursorType type) {
    switch (type) {
        case CURSOR_KNIFE:
            return (WeaponStats){12.0f, 35.0f, 0.20f};

        case CURSOR_HAMMER:
            return (WeaponStats){50.0f, 50.0f, 0.12f};

        default:
            return (WeaponStats){0};
    }
}

Rectangle GetWeaponHitbox(CursorType type, Vector2 worldPos) {
    WeaponStats stats = GetWeaponStats(type);

    return (Rectangle){
        .x = worldPos.x - stats.width / 2.0f,
        .y = worldPos.y - stats.height / 2.0f,
        .width = stats.width,
        .height = stats.height
    };
}

void WeaponAttack(
    Host *host,
    CursorType type,
    Vector2 worldPos,
    float cellSize
) {
    if (type == CURSOR_NORMAL || cellSize <= 0.0f) return;

    WeaponStats stats = GetWeaponStats(type);
    Rectangle hitbox = GetWeaponHitbox(type, worldPos);

    // Obliczanie zakresu trafionych komórek
    int minX = (int)floorf(hitbox.x / cellSize);
    int minY = (int)floorf(hitbox.y / cellSize);

    int maxX = (int)ceilf(
        (hitbox.x + hitbox.width) / cellSize
    ) - 1;

    int maxY = (int)ceilf(
        (hitbox.y + hitbox.height) / cellSize
    ) - 1;

    // Sprawdzenie, czy hitbox jest poza mapą
    if (maxX < 0 || maxY < 0 ||
        minX >= (int)host->width ||
        minY >= (int)host->height) {
        return;
        }

    // Ograniczenie zakresu do wymiarów Host
    if (minX < 0) minX = 0;
    if (minY < 0) minY = 0;

    if (maxX >= (int)host->width)
        maxX = (int)host->width - 1;

    if (maxY >= (int)host->height)
        maxY = (int)host->height - 1;

    // Zadawanie obrażeń wszystkim trafionym komórkom
    for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) {
            HostModifyIntegrity(
                host,
                x,
                y,
                -stats.damage
            );
        }
    }
}