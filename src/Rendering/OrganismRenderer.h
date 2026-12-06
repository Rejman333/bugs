#pragma once

#include "Bugs/Bugs.h"

void OrganismDraw(
    const Organism *organism,
    const Host *host,
    int screenWidth,
    int screenHeight
);

void OrganismsDraw(
    const Organism *organisms,
    int count,
    const Host *host,
    int screenWidth,
    int screenHeight
);