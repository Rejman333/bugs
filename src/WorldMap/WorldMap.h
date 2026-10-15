#pragma once

typedef struct Vector2 Vector2;

typedef struct {
    int cell_size;
    int world_width;
    int world_height;
    int grid_width;
    int grid_height;

    int* grid_memory;
} WorldMap;


WorldMap WorldMapProduce(const int cell_size, const int width, const int height);
void WorldMapDestroy(WorldMap *map);
void WorldMapDraw(const WorldMap *map);
void WorldMapGetHit(WorldMap* map, Vector2 position);