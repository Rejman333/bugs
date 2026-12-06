#pragma once

#include "raylib.h"
#include "Host/Host.h"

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
    OrganismType type;
    OrganismState state;

    float x;
    float y;

    float speed;
    float direction;

    float turnTimer;
} Organism;



Organism OrganismSpawn(float x, float y, OrganismType organismType);

void OrganismPatrol(Organism *organism, Host *host, float dt);

void SignalerUpdate(Organism *organism, Host *host, float dt);

void RepairerUpdate(Organism *organism, Host *host, float dt);

void OrganismUpdate(Organism *organism, Host *host, float dt);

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