#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "population.h"
#include "individu.h"

int main(void) {
    srand(time(NULL));
    Population pop = initPopAleatoire(5, 8);
    for (NoeudIndividu* n = pop; n != NULL; n = n->suivant) {
        for (NoeudBit* b = n->indiv; b != NULL; b = b->suivant)
            printf("%d", b->bit);
        printf("\n");
    }
    libererPop(pop);
    return 0;
}
