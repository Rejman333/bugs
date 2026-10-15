#include "Host.h"

#include <stdio.h>
#include <stdlib.h>

Host HostProduce(
    int width,
    int height,
    float maxEnergy,
    float energyProduction,
    float energyTransfer,
    float maxCellEnergy
) {
    if (width == 0 || height == 0) {
        return (Host){0};
    }

    Host host = (Host){
        .width = width,
        .height = height,
        .energy = maxEnergy,
        .maxEnergy = maxEnergy,
        .energyProduction = energyProduction,
        .energyTransfer = energyTransfer,
        .maxCellEnergy = maxCellEnergy,

        .cellsEnergy = calloc(width * height, sizeof(float)),
        .cellsIntegrity = calloc(width * height, sizeof(float)),
        .pheromones = calloc(width * height, sizeof(float)),
        .pheromonesNext = calloc(width * height, sizeof(float))
    };

    return host;
};

#include <math.h>

void PheromonesDiffusion(Host *host, float dt, float cellSize) {
    if (!host ||
        !host->pheromones ||
        !host->pheromonesNext ||
        host->width <= 0 ||
        host->height <= 0 ||
        dt <= 0.0f ||
        cellSize <= 0.0f) {
        return;
        }

    const int width = host->width;
    const int height = host->height;
    const int count = width * height;

    const float diffusionRate = 5.0f;
    const float alpha = diffusionRate * dt / (cellSize * cellSize);

    if (!isfinite(alpha) || alpha > 0.25f) {
        printf("alpha > 0.25\n");
        return;
    }

    for (int i = 0; i < count; ++i) {
        int neighborsCount = 0;
        float neighborsSum = 0.0f;

        if (i % width > 0) {
            neighborsSum += host->pheromones[i - 1];
            neighborsCount++;
        }

        if (i % width < width - 1) {
            neighborsSum += host->pheromones[i + 1];
            neighborsCount++;
        }

        if (i >= width) {
            neighborsSum += host->pheromones[i - width];
            neighborsCount++;
        }

        if (i < width * (height - 1)) {
            neighborsSum += host->pheromones[i + width];
            neighborsCount++;
        }

        float current = host->pheromones[i];

        host->pheromonesNext[i] = current + alpha *
            (neighborsSum - neighborsCount * current);
    }

    float *temp = host->pheromones;
    host->pheromones = host->pheromonesNext;
    host->pheromonesNext = temp;
}

void PheromonesEvaporation(Host *host, float dt) {
    if (!host || !host->pheromones || dt <= 0.0f) {
        return;
    }

    const int count = host->width * host->height;
    const float evaporationRate = 0.0f;

    float beta = 1.0f - evaporationRate * dt;

    if (beta < 0.0f) {
        beta = 0.0f;
    }

    for (int i = 0; i < count; ++i) {
        host->pheromones[i] *= beta;
    }
}

void PheromonesUpdate(Host *host, float dt, float cellSize) {
    if (!host ||
        !host->pheromones ||
        !host->pheromonesNext ||
        host->width <= 0 ||
        host->height <= 0 ||
        dt <= 0.0f ||
        cellSize <= 0.0f) {
        return;
        }

    PheromonesDiffusion(host, dt, cellSize);
    PheromonesEvaporation(host, dt);
}


void HostUpdate(Host *host, float dt) {
    if (!host || !host->cellsEnergy || dt <= 0.0f)
        return;

    host->energy += host->energyProduction * dt;

    if (host->energy > host->maxEnergy)
        host->energy = host->maxEnergy;

    int count = host->width * host->height;

    for (int i = 0; i < count; i++) {
        float needed = host->maxCellEnergy - host->cellsEnergy[i];
        float transfer = host->energyTransfer * dt;

        if (transfer > needed)
            transfer = needed;

        if (transfer > host->energy)
            transfer = host->energy;

        if (transfer <= 0.0f)
            break;

        host->cellsEnergy[i] += transfer;
        host->energy -= transfer;
    }
}

void HostModifyIntegrity(Host *host, int x, int y, float amount) {
    if (host == NULL || host->cellsIntegrity == NULL) return;
    if (x < 0 || x >= host->width || y < 0 || y >= host->height) return;

    int index = y * host->width + x;

    host->cellsIntegrity[index] += amount;

    if (host->cellsIntegrity[index] > 1.0f) {
        host->cellsIntegrity[index] = 1.0f;
    }

    if (host->cellsIntegrity[index] < 0.0f) {
        host->cellsIntegrity[index] = 0.0f;
    }
}

void HostDestroy(Host *host) {
    free(host->cellsEnergy);
    free(host->cellsIntegrity);
    free(host->pheromones);
    free(host->pheromonesNext);

    *host = (Host){0};
};
