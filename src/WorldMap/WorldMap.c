#include "WorldMap.h"

#include <stdlib.h>

#include "raylib.h"


WorldMap WorldMapProduce(const int cell_size,
                         const int width,
                         const int height) {
    if (cell_size <= 0 || width <= 0 || height <= 0) {
        return (WorldMap){0};
    }

    int grid_width = width / cell_size;
    int grid_height = height / cell_size;

    if (grid_width == 0 || grid_height == 0) {
        return (WorldMap){0};
    }

    WorldMap map = {
        .cell_size = cell_size,
        .world_width = width,
        .world_height = height,
        .grid_width = grid_width,
        .grid_height = grid_height,
        .grid_memory = calloc(
            (size_t) grid_width * grid_height,
            sizeof(int)
        )
    };

    return map;
}

void WorldMapDestroy(WorldMap *map) {
    free(map->grid_memory);
    *map = (WorldMap){0};
}

void WorldMapDraw(const WorldMap *map) {
    int cell_size = map->cell_size;

    for (int y = 0; y < map->grid_height; y++) {
        for (int x = 0; x < map->grid_width; x++) {

            int index = y * map->grid_width + x;

            if (map->grid_memory[index] == 1) {
                DrawRectangle(
                    x * cell_size,
                    y * cell_size,
                    cell_size,
                    cell_size,
                    RED
                );
            }
        }
    }

    for (int x = 0; x <= map->world_width; x += cell_size) {
        DrawLine(x, 0, x, map->world_height, LIGHTGRAY);
    }

    for (int y = 0; y <= map->world_height; y += cell_size) {
        DrawLine(0, y, map->world_width, y, LIGHTGRAY);
    }
}

void WorldMapGetHit(WorldMap* map , const Vector2 position) {
    int x = position.x / map->cell_size;
    int y = position.y / map->cell_size;

    map->grid_memory[y * map->grid_width + x] = 1;;
};
