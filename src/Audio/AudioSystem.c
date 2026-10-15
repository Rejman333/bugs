#include "AudioSystem.h"

#include <stddef.h>

#include "Assets/Assets.h"
#include "raylib.h"

static const char *soundPaths[SOUND_EVENT_COUNT] = {
    "../assets/sounds/damage.wav",
    "../assets/sounds/repair.wav",
    "../assets/sounds/death.wav"
};

// Minimalny odstęp między odtworzeniami
static const float cooldowns[SOUND_EVENT_COUNT] = {
    0.12f,
    0.15f,
    0.50f
};

static double lastPlayed[SOUND_EVENT_COUNT];
static bool initialized = false;

void AudioSystem_Init(void) {
    if (!IsAudioDeviceReady()) {
        return;
    }

    for (int i = 0; i < SOUND_EVENT_COUNT; i++) {
        Assets_GetSound(soundPaths[i]);
        lastPlayed[i] = -1000.0;
    }

    initialized = true;
}

void AudioSystem_Play(SoundEvent event) {
    if (!initialized ||
        event < 0 ||
        event >= SOUND_EVENT_COUNT) {
        return;
        }

    double now = GetTime();

    if (now - lastPlayed[event] < cooldowns[event]) {
        return;
    }

    const Sound *sound = Assets_GetSound(soundPaths[event]);

    if (sound == NULL) {
        return;
    }

    PlaySound(*sound);
    lastPlayed[event] = now;
}