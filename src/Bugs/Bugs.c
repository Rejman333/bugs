#include "Bugs.h"

#include <dirent.h>
#include <math.h>
#include "Assets/Assets.h"
#include <stdlib.h>


BugsStructure BugsProduce(const char* assetPath, int maxBugs) {
    return (BugsStructure){
        Assets_GetTexture(assetPath),
        calloc(maxBugs, sizeof(Vector2)),
        calloc(maxBugs, sizeof(float)),
        0,
        maxBugs
    };

};


void BugsDestroy(BugsStructure* bugs) {
    free(bugs->positions);
    free(bugs->sizes);
    *bugs = (BugsStructure){0};
};


void BugsDraw(BugsStructure *bugs, float time) {
    Texture2D *texture = bugs->texture;
    for (int i = 0; i <= bugs->currentCount; ++i) {
        float size = bugs->sizes[i];
        Vector2 position = bugs->positions[i];


        // Gentle head tilting
        float rotation = sinf(time * 4.0f) * 12.0f;

        // Little vertical bounce
        float bounce = sinf(time * 8.0f) * 5.0f;

        // Squash and stretch
        float squash = sinf(time * 8.0f);

        float scaleX = 1.0f + squash * 0.06f;
        float scaleY = 1.0f - squash * 0.06f;

        // Subtle breathing
        float breathing = 1.0f + sinf(time * 2.0f) * 0.02f;

        float width = size * scaleX * breathing;
        float height = size * scaleY * breathing;


        DrawTexturePro(
            *texture,
            (Rectangle){
                0, 0,
                (float) texture->width,
                (float) texture->height
            },
            (Rectangle){
                position.x,
                position.y + bounce,
                width,
                height
            },
            (Vector2){
                width / 2,
                height / 2
            },
            rotation,
            WHITE
        );
    }
};


Organism OrganismSpawn(float x, float y, OrganismType organismType) {
    return (Organism){
        .type = organismType,
        .state = STATE_PATROLLING,
        .x = x,
        .y = y,
        .speed = (float)GetRandomValue(20, 50),
        .direction = DEG2RAD * (float)GetRandomValue(0, 359),
        .turnTimer = 0.f
    };
};

#define PI_F 3.14159265359f

static float Random01(void) {
    return (float)rand() / (float)RAND_MAX;
}

static void MoveTowards(
    Organism *organism,
    float targetX,
    float targetY,
    float dt
) {
    float dx = targetX - organism->x;
    float dy = targetY - organism->y;

    float distance = sqrtf(dx * dx + dy * dy);

    if (distance < 0.001f) return;

    float step = fminf(organism->speed * dt, distance);

    organism->direction = atan2f(dy, dx);

    organism->x += (dx / distance) * step;
    organism->y += (dy / distance) * step;
}


// 1. PATROL
void OrganismPatrol(Organism *organism, Host *host, float dt) {
    if (!organism || !host || dt <= 0.0f) return;

    organism->turnTimer -= dt;

    // Losowa zmiana kierunku co 0.5–2 sekundy
    if (organism->turnTimer <= 0.0f) {
        organism->direction = Random01() * 2.0f * PI_F;
        organism->turnTimer = 0.5f + Random01() * 1.5f;
    }

    float nextX = organism->x +
        cosf(organism->direction) * organism->speed * dt;

    float nextY = organism->y +
        sinf(organism->direction) * organism->speed * dt;

    // Odbijanie od granic mapy
    if (nextX < 0.0f || nextX >= host->width) {
        organism->direction = PI_F - organism->direction;
        nextX = organism->x;
    }

    if (nextY < 0.0f || nextY >= host->height) {
        organism->direction = -organism->direction;
        nextY = organism->y;
    }

    organism->x = nextX;
    organism->y = nextY;
}


// 2. SIGNALER
void SignalerUpdate(Organism *organism, Host *host, float dt) {
    if (!organism || !host || !host->cellsIntegrity ||
        !host->pheromones || dt <= 0.0f) return;

    int x = (int)floorf(organism->x);
    int y = (int)floorf(organism->y);

    if (x < 0 || x >= host->width ||
        y < 0 || y >= host->height) return;

    // Sprawdź aktualną komórkę i czterech sąsiadów
    const int dx[5] = {0, -1, 1, 0, 0};
    const int dy[5] = {0, 0, 0, -1, 1};

    int damagedIndex = -1;
    float lowestIntegrity = 0.95f;

    for (int i = 0; i < 5; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (nx < 0 || nx >= host->width ||
            ny < 0 || ny >= host->height) continue;

        int index = ny * host->width + nx;

        if (host->cellsIntegrity[index] < lowestIntegrity) {
            lowestIntegrity = host->cellsIntegrity[index];
            damagedIndex = index;
        }
    }

    if (damagedIndex >= 0) {
        organism->state = STATE_SIGNALING;

        // Wydziel feromon w miejscu uszkodzenia
        host->pheromones[damagedIndex] += 5.0f * dt;
    } else {
        organism->state = STATE_PATROLLING;
        OrganismPatrol(organism, host, dt);
    }
}


// 3. REPAIRER
void RepairerUpdate(Organism *organism, Host *host, float dt) {
    if (!organism || !host || !host->cellsIntegrity ||
        !host->pheromones || dt <= 0.0f) return;

    int x = (int)floorf(organism->x);
    int y = (int)floorf(organism->y);

    if (x < 0 || x >= host->width ||
        y < 0 || y >= host->height) return;

    int index = y * host->width + x;

    // PRIORYTET 1: Napraw tkankę, jeśli stoisz na uszkodzeniu
    if (host->cellsIntegrity[index] < 0.99f) {
        organism->state = STATE_REPAIRING;

        HostModifyIntegrity(host, x, y, 0.25f * dt);
        return;
    }

    // PRIORYTET 2: Szukaj silniejszego sygnału
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};

    float bestConcentration = host->pheromones[index];

    int targetX = -1;
    int targetY = -1;

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (nx < 0 || nx >= host->width ||
            ny < 0 || ny >= host->height) continue;

        int neighborIndex = ny * host->width + nx;
        float concentration = host->pheromones[neighborIndex];

        if (concentration > bestConcentration) {
            bestConcentration = concentration;
            targetX = nx;
            targetY = ny;
        }
    }

    if (targetX >= 0 && bestConcentration > 0.05f) {
        organism->state = STATE_FOLLOWING_SIGNAL;

        MoveTowards(
            organism,
            targetX + 0.5f,
            targetY + 0.5f,
            dt
        );
        return;
    }

    // PRIORYTET 3: Niczego nie znaleziono — patrol
    organism->state = STATE_PATROLLING;
    OrganismPatrol(organism, host, dt);
}

void OrganismUpdate(Organism *organism, Host *host, float dt) {
    if (!organism || !host || dt <= 0.0f) return;

    switch (organism->type) {
        case ORGANISM_SIGNALER:
            SignalerUpdate(organism, host, dt);
            break;

        case ORGANISM_REPAIRER:
            RepairerUpdate(organism, host, dt);
            break;
    }
}
