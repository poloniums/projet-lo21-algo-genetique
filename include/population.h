#ifndef POPULATION_H
#define POPULATION_H

#include "type.h"

Population initPopAleatoire(int taillePop, int longIndiv);
Population trierPopQuicksort(Population pop);
Population selectionnerPop(Population pop, int tSelect, int taillePop);
Population croiserPop(Population pop, int taillePop, double pCroise);
void libererPop(Population pop);
#endif