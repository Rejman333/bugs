#pragma once
#include "raylib.h"
#include "Host/Host.h"


typedef enum {
    CURSOR_NORMAL = 0,
    CURSOR_KNIFE,
    CURSOR_HAMMER,
    CURSOR_COUNT
} CursorType;

typedef struct {
    float width;
    float height;
    float damage;
} WeaponStats;

WeaponStats GetWeaponStats(CursorType type);

Rectangle GetWeaponHitbox(CursorType type, Vector2 worldPos);


void WeaponAttack(Host *host, CursorType type, Vector2 worldPos, float cellSize);
