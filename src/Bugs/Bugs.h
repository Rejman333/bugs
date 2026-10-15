#pragma once

#include "raylib.h"

typedef enum {
    ORGANISM_SIGNALER,
    ORGANISM_REPAIRER
} OrganismType;

typedef enum {
    STATE_PATROLLING,
    STATE_SIGNALING,
    STATE_FOLLOWING_SIGNAL,
    STATE_REPAIRING
} OrganismState;




typedef struct {
    Texture2D *texture;
    Vector2 *positions;
    float *sizes;
    int currentCount;
    int maxCount;
} BugsStructure;

BugsStructure BugsProduce(const char* assetPath, int maxBugs);
void BugsDestroy(BugsStructure* bugs);

void BugsDraw(BugsStructure *bugs, float time);