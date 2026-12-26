#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "population.h"
#include "individu.h"

/* Versions PROVISOIRES, à supprimer quand Paul-André aura fini */
Individu initIndivIter(int longIndiv) {
    Individu tete = NULL;
    for (int i = 0; i < longIndiv; i++) {
        NoeudBit* b = malloc(sizeof(NoeudBit));
        b->bit = rand() % 2;
        b->suivant = tete;
        tete = b;
    }
    return tete;
}
void libererIndiv(Individu indiv) {
    while (indiv != NULL) {
        NoeudBit* suivant = indiv->suivant;
        free(indiv);
        indiv = suivant;
    }
}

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
