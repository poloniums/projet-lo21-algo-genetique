#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "population.h"
#include "individu.h"

int main(void) {
    int taille = 10;
    int tSelect = 3;
    int i = 0;
    int ok = 1;
    double qs[10];
    NoeudIndividu* n;
    Population pop;

    srand(time(NULL));
    pop = initPopAleatoire(taille, 8);
    pop = trierPopQuicksort(pop, 8, -1.0, 1.0, 1);
    pop = selectionnerPop(pop, tSelect, taille);

    for (n = pop; n != NULL; n = n->suivant) {
        qs[i] = qualiteIndivF1(n->indiv, 8, -1.0, 1.0);
        printf("%2d : qualite = %f\n", i, qs[i]);
        i++;
    }
    for (i = tSelect; i < taille; i++) {
        if (qs[i] != qs[i % tSelect]) ok = 0;
    }
    printf(ok ? "SELECTION OK\n" : "ERREUR : selection incorrecte\n");
    libererPop(pop);
    return 0;
}
