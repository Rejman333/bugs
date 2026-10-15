#include "Particles.h"
#include <string.h>

void ParticlesInit(ParticleSystem *system) {
    memset(system, 0, sizeof(*system));
}

void ParticlesEmit(ParticleSystem *system, Vector2 origin) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        Particle *p = &system->particles[i];

        if (p->active) continue;

        p->active = true;

        p->position = origin;

        // Random sideways movement
        p->velocity = (Vector2){
            (float)GetRandomValue(-100, 100),
            (float)GetRandomValue(-170, -80)
        };

        p->lifetime = 0.6f;
        p->max_lifetime = p->lifetime;

        p->radius = (float)GetRandomValue(3, 6);

        break;
    }
}

void ParticlesUpdate(ParticleSystem *system, float dt) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        Particle *p = &system->particles[i];

        if (!p->active) continue;

        p->lifetime -= dt;

        if (p->lifetime <= 0.0f) {
            p->active = false;
            continue;
        }

        // Gravity
        p->velocity.y += 250.0f * dt;

        p->position.x += p->velocity.x * dt;
        p->position.y += p->velocity.y * dt;
    }
}

void ParticlesDraw(const ParticleSystem *system) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        const Particle *p = &system->particles[i];

        if (!p->active) continue;

        float alpha = p->lifetime / p->max_lifetime;

        Color color = Fade(SKYBLUE, alpha);

        DrawCircleV(
            p->position,
            p->radius,
            color
        );
    }
}