#pragma once

#include "raylib.h"


Texture2D *Assets_GetTexture(const char *path);
const Sound *Assets_GetSound(const char *path);

void Assets_UnloadAll(void);


