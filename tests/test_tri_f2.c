#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "population.h"
#include "individu.h"

int main(void) {
    int i = 0;
    int ok = 1;
    double prec = 0.0;
    double q;
    NoeudIndividu* n;
    Population pop;

    srand(time(NULL));
    pop = initPopAleatoire(20, 16);
    pop = trierPopQuicksort(pop, 16, 0.1, 5.0, 2);

    for (n = pop; n != NULL; n = n->suivant) {
        q = qualiteIndivF2(n->indiv, 16, 0.1, 5.0);
        printf("%2d : qualite = %f\n", i, q);
        if (i > 0 && q > prec) ok = 0;
        prec = q;
        i++;
    }
    printf(ok ? "TRI OK (decroissant)\n" : "ERREUR : liste mal triee\n");
    libererPop(pop);
    return 0;
}
