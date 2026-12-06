#include <stddef.h>

#include "raylib.h"
#include "raymath.h"
#include <math.h>
#include <stdio.h>

#include "Audio/AudioSystem.h"
#include "Bugs/Bugs.h"
#include "Host/Host.h"
#include "Rendering/HostRenderer.h"
#include "UI/UI.h"
#include "Rendering/WeponRenderer.h"

// ORGANISMS
#include "Rendering/OrganismRenderer.h"


static inline void doZoom(Camera2D *camera, const float wheel) {
    camera->zoom += wheel * 0.15f;
    camera->zoom = Clamp(camera->zoom, 0.3f, 5.0f);
}

static inline void doPan(const Camera2D *camera, Vector2 *pan) {
    const Vector2 delta = GetMouseDelta();

    pan->x -= delta.x / camera->zoom;
    pan->y -= delta.y / camera->zoom;
}

static inline void doHostHit(
    Host *host,
    const Vector2 *worldPos,
    const float cellWidth,
    const float cellHeight,
    const float dt) {
    int cellX = (int) floorf(worldPos->x / cellWidth);
    int cellY = (int) floorf(worldPos->y / cellHeight);

    float brushSpeed = 5.75f;

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        HostModifyIntegrity(host, cellX, cellY, -brushSpeed * dt);
    }

    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        HostModifyIntegrity(host, cellX, cellY, brushSpeed * dt);
    }
}

int main(void) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1920, 1080, "Bugs");

    InitAudioDevice();
    AudioSystem_Init();

    SetMasterVolume(0.5f);

    SetTargetFPS(60);

    Camera2D camera = {0};
    camera.zoom = 1.0f;
    Vector2 pan = {0};

    Host host = HostProduce(
        100, // width
        100, // height
        1000.0f, // maxEnergy
        50.0f, // energyProduction / second
        0.5f, // energyTransfer / cell / second
        10.0f // maxCellEnergy
    );

    if (host.cellsEnergy == NULL ||
        host.cellsIntegrity == NULL ||
        host.pheromones == NULL) {
        HostDestroy(&host);
        CloseWindow();
        return 1;
    }

    // Overide Cells
    for (int y = 0; y < host.height; y++) {
        for (int x = 0; x < host.width; x++) {
            size_t index = (size_t) y * host.width + x;
            host.cellsIntegrity[index] = 1.0f;
        }
    }

    // ============================
    // ORGANISMS - Initialization
    // ============================

    enum { ORGANISM_COUNT = 60 };

    Organism organisms[ORGANISM_COUNT] = {0};

    for (int i = 0; i < ORGANISM_COUNT; i++) {
        Organism *organism = &organisms[i];

        // 10 signalers, 20 repairers
        organism->type = i < 40
            ? ORGANISM_SIGNALER
            : ORGANISM_REPAIRER;

        organism->state = STATE_PATROLLING;

        // Position in grid coordinates
        organism->x =
            (float)GetRandomValue(0, host.width - 1) + 0.5f;

        organism->y =
            (float)GetRandomValue(0, host.height - 1) + 0.5f;

        // Movement speed: 1-3 cells per second
        organism->speed =
            (float)GetRandomValue(1, 3);

        // Random direction in radians
        organism->direction =
            (float)GetRandomValue(0, 359) * DEG2RAD;

        organism->turnTimer = 0.0f;
    }

    // ============================

    const float cellSize = 10.0f;

    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    const int mapWidth = host.width * 10;
    const int mapHeight = host.height * 10;

    camera.offset = (Vector2){(float) screenWidth / 2.0f, (float) screenHeight / 2.0f};
    camera.target = (Vector2){
        (float) mapWidth / 2.0f + pan.x,
        (float) mapHeight / 2.0f + pan.y
    };


    bool showHost = true;
    bool showPheromones = false;
    bool showResources = false;

    CursorType cursorType = CURSOR_NORMAL;


    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        float t = GetTime();
        float wheel = GetMouseWheelMove();

        if (IsWindowResized()) {
            screenWidth = GetScreenWidth();
            screenHeight = GetScreenHeight();
            camera.offset = (Vector2){(float) screenWidth / 2.0f, (float) screenHeight / 2.0f};
        }

        if (wheel != 0.0f) doZoom(&camera, wheel); // Zoom
        if (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)) doPan(&camera, &pan); // Pan


        camera.target = (Vector2){
            (float) mapWidth / 2.0f + pan.x,
            (float) mapHeight / 2.0f + pan.y
        };

        Vector2 mouse = GetMousePosition();
        Vector2 worldPos = GetScreenToWorld2D(mouse, camera);


        UI_BeginFrame();
        if (UI_Button("Host", (Rectangle){100, 100, 150, 100})) {
            printf("Host: Click\n");
            showHost = !showHost;
        };
        if (UI_Button("Pheromones", (Rectangle){300, 100, 150, 100})) {
            printf("Pheromones: Click\n");
            showPheromones = !showPheromones;
        };
        if (UI_Button("Resources", (Rectangle){500, 100, 150, 100})) {
            printf("Resources: Click\n");
            showResources = !showResources;
        };


        if (UI_Button("KNIFE", (Rectangle){900, 100, 150, 100})) {
            printf("Knife: Click\n");
            if (cursorType != CURSOR_KNIFE) {
                cursorType = CURSOR_KNIFE;
            } else {
                cursorType = CURSOR_NORMAL;
            }
        };
        if (UI_Button("HAMMER", (Rectangle){1100, 100, 150, 100})) {
            printf("HAMMER: Click\n");
            if (cursorType != CURSOR_HAMMER) {
                cursorType = CURSOR_HAMMER;
            } else {
                cursorType = CURSOR_NORMAL;
            }
        };

        if (showHost && !UI_WantsMouse()) {
            switch (cursorType) {
                case CURSOR_NORMAL:
                    doHostHit(&host, &worldPos, cellSize, cellSize, dt);
                    break;

                case CURSOR_KNIFE:
                case CURSOR_HAMMER:
                    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        WeaponAttack(&host, cursorType, worldPos, cellSize);

                        AudioSystem_Play(SOUND_EVENT_DAMAGE);
                    }
                    break;

                default:
                    break;
            }
        }


        HostUpdate(&host, dt);
        PheromonesUpdate(&host, dt, 1.0f);

        // ORGANISMS - Update

        for (int i = 0; i < ORGANISM_COUNT; i++) {
            OrganismUpdate(&organisms[i], &host, dt);
        }

        BeginDrawing();
        ClearBackground(BLACK);

        BeginMode2D(camera);

        if (showHost) {
            HostDraw(&host, mapWidth, mapHeight);
        }

        if (showResources) {
            HostEnergyDraw(&host, mapWidth, mapHeight);
        }

        if (showPheromones) {
            PheromonesDraw(&host, mapWidth, mapHeight);
        }

        // ORGANISMS - Render
        OrganismsDraw(
            organisms,
            ORGANISM_COUNT,
            &host,
            mapWidth,
            mapHeight
        );

        WeaponDraw(cursorType, worldPos, camera.zoom);
        EndMode2D();


        UI_Render();
        DrawFPS(0, 0);

        EndDrawing();
    }

    HostDestroy(&host);
    CloseWindow();

    return 0;
}
