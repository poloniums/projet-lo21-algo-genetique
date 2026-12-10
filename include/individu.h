#ifndef INDIVIDU_H
#define INDIVIDU_H

#include "type.h"

Individu initIndivIter(int longIndiv);
Individu initIndivRec(int longIndiv);
unsigned long decoderIndiv(Individu indiv);
void croiserIndiv(Individu p1, Individu p2, double pCroise);
double qualiteIndivF1(Individu indiv, int longIndiv, double A, double B);
double qualiteIndivF2(Individu indiv, int longIndiv, double A, double B);
Individu copierIndiv(Individu indiv);
void libererIndiv(Individu indiv);

#endif
