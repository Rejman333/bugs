#include "Bugs.h"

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
