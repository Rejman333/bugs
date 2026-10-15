
#include <stddef.h>
#include <stdbool.h>
#include <math.h>

#include "raylib.h"
#include "raymath.h"

#include "Host/Host.h"
#include "Rendering/HostRenderer.h"

// ============================================================
// HELPERS
// ============================================================

static inline void DrawHostCell(
    int x,
    int y,
    float cellWidth,
    float cellHeight,
    Color color
) {
    int x0 = (int)roundf(x * cellWidth);
    int y0 = (int)roundf(y * cellHeight);

    int x1 = (int)roundf((x + 1) * cellWidth);
    int y1 = (int)roundf((y + 1) * cellHeight);

    DrawRectangle(
        x0,
        y0,
        x1 - x0,
        y1 - y0,
        color
    );
}

// ============================================================
// HOST INTEGRITY
// ============================================================

void HostDraw(
    const Host *host,
    int screenWidth,
    int screenHeight
) {
    if (!host || !host->cellsIntegrity ||
        host->width <= 0 || host->height <= 0) {
        return;
    }

    float cellWidth = (float)screenWidth / host->width;
    float cellHeight = (float)screenHeight / host->height;

    for (int y = 0; y < host->height; y++) {
        for (int x = 0; x < host->width; x++) {
            int index = y * host->width + x;

            float integrity = Clamp(
                host->cellsIntegrity[index],
                0.0f,
                1.0f
            );

            // Checkerboard effect
            bool dark = (x + y) % 2 == 0;

            Color healthy = dark
                ? (Color){125, 175, 125, 255}
                : (Color){132, 182, 132, 255};

            Color damaged = dark
                ? (Color){185, 75, 75, 255}
                : (Color){192, 82, 82, 255};

            Color color = ColorLerp(
                damaged,
                healthy,
                integrity
            );

            DrawHostCell(
                x,
                y,
                cellWidth,
                cellHeight,
                color
            );
        }
    }
}

// ============================================================
// HOST ENERGY
// ============================================================

void HostEnergyDraw(
    const Host *host,
    int screenWidth,
    int screenHeight
) {
    if (!host || !host->cellsEnergy ||
        host->width <= 0 || host->height <= 0) {
        return;
    }

    float cellWidth = (float)screenWidth / host->width;
    float cellHeight = (float)screenHeight / host->height;

    // Must match maxCellEnergy from HostProduce()
    const float maxCellEnergy = 10.0f;

    for (int y = 0; y < host->height; y++) {
        for (int x = 0; x < host->width; x++) {
            int index = y * host->width + x;

            float energy = host->cellsEnergy[index];

            float intensity = Clamp(
                energy / maxCellEnergy,
                0.0f,
                1.0f
            );

            if (intensity <= 0.0f) continue;

            Color color = {
                .r = 40,
                .g = 140,
                .b = 255,
                .a = (unsigned char)(intensity * 210.0f)
            };

            DrawHostCell(
                x,
                y,
                cellWidth,
                cellHeight,
                color
            );
        }
    }
}

// ============================================================
// PHEROMONES
// ============================================================

void PheromonesDraw(
    const Host *host,
    int screenWidth,
    int screenHeight
) {
    if (!host || !host->pheromones ||
        host->width <= 0 || host->height <= 0) {
        return;
        }

    float cellWidth = (float)screenWidth / host->width;
    float cellHeight = (float)screenHeight / host->height;

    // Stała skala intensywności wizualnej
    const float referenceConcentration = 20.0f;

    // Poniżej tej wartości przestajemy rysować feromon
    const float visibilityThreshold = 0.01f;

    for (int y = 0; y < host->height; y++) {
        for (int x = 0; x < host->width; x++) {

            int index = y * host->width + x;
            float pheromone = host->pheromones[index];

            if (pheromone < visibilityThreshold) {
                continue;
            }

            float intensity = Clamp(
                pheromone / referenceConcentration,
                0.0f,
                1.0f
            );

            Color color = {
                .r = 190,
                .g = 60,
                .b = 230,
                .a = (unsigned char)(intensity * 210.0f)
            };

            DrawHostCell(
                x,
                y,
                cellWidth,
                cellHeight,
                color
            );
        }
    }
}
