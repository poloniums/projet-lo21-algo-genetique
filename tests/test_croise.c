#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "population.h"
#include "individu.h"

int main(void) {
    int taille = 11;
    int nb = 0;
    NoeudIndividu* n;
    NoeudBit* b;
    Population pop;

    srand(time(NULL));
    pop = initPopAleatoire(taille, 8);
    pop = croiserPop(pop, taille, 0.5);

    for (n = pop; n != NULL; n = n->suivant) {
        for (b = n->indiv; b != NULL; b = b->suivant)
            printf("%d", b->bit);
        printf("\n");
        nb++;
    }
    printf(nb == taille ? "TAILLE OK (%d)\n" : "ERREUR taille : %d\n", nb);
    libererPop(pop);
    return 0;
}
