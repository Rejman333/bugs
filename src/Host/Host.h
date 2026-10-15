#pragma once

typedef struct {
    int width;
    int height;

    float energy;
    float maxEnergy;

    float energyProduction;

    float energyTransfer;

    float maxCellEnergy;

    float *cellsEnergy;
    float *cellsIntegrity;
    float *pheromones;
    float *pheromonesNext;

} Host;

Host HostProduce(
    int width,
    int height,
    float maxEnergy,
    float energyProduction,
    float energyTransfer,
    float maxCellEnergy
);

void HostUpdate(Host *host, float dt);
void HostDestroy(Host *host);

void HostModifyIntegrity(Host *host,int x,int y,float amount);
void PheromonesUpdate(Host *host, float dt, float cellSize);