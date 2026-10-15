#pragma once
#include "raylib.h"

#define MAX_PARTICLES 100

typedef struct {
    Vector2 position;
    Vector2 velocity;
    float lifetime;
    float max_lifetime;
    float radius;
    bool active;
} Particle;

typedef struct {
    Particle particles[MAX_PARTICLES];
} ParticleSystem;

void ParticlesInit(ParticleSystem *system);
void ParticlesEmit(ParticleSystem *system, Vector2 origin);
void ParticlesUpdate(ParticleSystem *system, float dt);
void ParticlesDraw(const ParticleSystem *system);