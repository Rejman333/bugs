#include "Assets.h"

#include <string.h>




#define MAX_TEXTURES 128
#define MAX_SOUNDS 64

#define MAX_PATH_LENGTH 256

typedef struct {
    char path[MAX_PATH_LENGTH];
    Texture2D texture;
} TextureAsset;

typedef struct {
    char path[MAX_PATH_LENGTH];
    Sound sound;
} SoundAsset;


static TextureAsset textures[MAX_TEXTURES];
static int textureCount = 0;

static SoundAsset sounds[MAX_SOUNDS];
static int soundCount = 0;

Texture2D* Assets_GetTexture(const char* path)
{
    for (int i = 0; i < textureCount; i++) {
        if (strcmp(textures[i].path, path) == 0) {
            return &textures[i].texture;
        }
    }

    if (textureCount >= MAX_TEXTURES ||
        strlen(path) >= MAX_PATH_LENGTH) {
        return NULL;
        }


    Texture2D texture = LoadTexture(path);

    if (!IsTextureValid(texture)) {
        return NULL;
    }

    TextureAsset* asset = &textures[textureCount++];

    strcpy(asset->path, path);
    asset->texture = texture;

    return &asset->texture;
}

const Sound *Assets_GetSound(const char *path) {
    if (path == NULL || !IsAudioDeviceReady()) {
        return NULL;
    }

    for (int i = 0; i < soundCount; i++) {
        if (strcmp(sounds[i].path, path) == 0) {
            return &sounds[i].sound;
        }
    }

    if (soundCount >= MAX_SOUNDS ||
        strlen(path) >= MAX_PATH_LENGTH) {
        return NULL;
        }

    Sound sound = LoadSound(path);

    if (!IsSoundValid(sound)) {
        return NULL;
    }

    SoundAsset *asset = &sounds[soundCount++];

    strcpy(asset->path, path);
    asset->sound = sound;

    return &asset->sound;
}

void Assets_UnloadAll(void)
{
    for (int i = 0; i < textureCount; i++) {
        UnloadTexture(textures[i].texture);
    }
    textureCount = 0;

    for (int i = 0; i < soundCount; i++) {
        UnloadSound(sounds[i].sound);
    }
    soundCount = 0;
}
