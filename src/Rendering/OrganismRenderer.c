#include "OrganismRenderer.h"

#include "raylib.h"
#include <math.h>

void OrganismDraw(
    const Organism *organism,
    const Host *host,
    int screenWidth,
    int screenHeight
) {
    if (!organism || !host ||
        host->width <= 0 || host->height <= 0) {
        return;
        }

    // Rozmiar jednej komórki na ekranie
    float cellWidth = (float)screenWidth / host->width;
    float cellHeight = (float)screenHeight / host->height;

    // Pozycja robaczka w jednostkach świata raylib
    Vector2 position = {
        organism->x * cellWidth,
        organism->y * cellHeight
    };

    // Rozmiar robaczka
    float radius = fminf(cellWidth, cellHeight) * 0.35f;

    // Kolor zależy od typu organizmu
    Color color = organism->type == ORGANISM_SIGNALER
        ? GOLD
        : SKYBLUE;

    // Zaznaczenie aktywnej pracy
    if (organism->state == STATE_SIGNALING ||
        organism->state == STATE_REPAIRING) {

        DrawCircleLines(
            (int)position.x,
            (int)position.y,
            radius + 3.0f,
            WHITE
        );
        }

    // Ciało robaczka
    DrawCircleV(position, radius, color);

    // Kierunek poruszania
    Vector2 front = {
        position.x + cosf(organism->direction) * radius,
        position.y + sinf(organism->direction) * radius
    };

    DrawLineEx(position, front, 2.0f, DARKGRAY);
}

void OrganismsDraw(
    const Organism *organisms,
    int count,
    const Host *host,
    int screenWidth,
    int screenHeight
) {
    if (!organisms || !host || count <= 0) return;

    for (int i = 0; i < count; i++) {
        OrganismDraw(
            &organisms[i],
            host,
            screenWidth,
            screenHeight
        );
    }
}