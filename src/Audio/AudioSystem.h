#pragma once

typedef enum {
    SOUND_EVENT_DAMAGE,
    SOUND_EVENT_REPAIR,
    SOUND_EVENT_BUG_DEATH,

    SOUND_EVENT_COUNT
} SoundEvent;

void AudioSystem_Init(void);
void AudioSystem_Play(SoundEvent event);