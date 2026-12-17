#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "type.h"
#include "individu.h"

int main(void) {
    srand((unsigned int)time(NULL));

    Individu ind1 = initIndivIter(8);
    Individu ind2 = initIndivRec(8);
    Individu copie = copierIndiv(ind1);

    printf("ind1 decode = %lu | f1 = %f\n", decoderIndiv(ind1), qualiteIndivF1(ind1, 8, -1.0, 1.0));
    printf("ind2 decode = %lu | f2 = %f\n", decoderIndiv(ind2), qualiteIndivF2(ind2, 8, 0.1, 10.0));

    croiserIndiv(ind1, copie, 0.5);

    libererIndiv(ind1);
    libererIndiv(ind2);
    libererIndiv(copie);

    return 0;
}