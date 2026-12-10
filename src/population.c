#include <stdlib.h>
#include "population.h"
#include "individu.h"

Population initPopAleatoire(int taillePop, int longIndiv) {
    Population pop = NULL;                    /* liste vide au départ */
    for (int i = 0; i < taillePop; i++) {
        NoeudIndividu* nouveau = malloc(sizeof(NoeudIndividu));
        nouveau->indiv = initIndivIter(longIndiv); /* individu aléatoire */
        nouveau->suivant = pop;               /* pointe vers l'ancien premier */
        pop = nouveau;                        /* devient le nouveau premier */
    }
    return pop;
}

void libererPop(Population pop) {
    while (pop != NULL) {
        NoeudIndividu* suivant = pop->suivant; /* garder la suite avant de libérer */
        libererIndiv(pop->indiv);              /* libère les bits */
        free(pop);                             /* libère le maillon */
        pop = suivant;
    }
}