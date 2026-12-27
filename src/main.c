#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "type.h"
#include "individu.h"
#include "population.h"

/* Programme principal : cherche l'individu qui maximise f1 ou f2.
   Usage : ./algo_genetique [numF taillePop pSelect nGen]
   Sans argument : f1, 100 individus, 50 % de sélection, 100 générations. */
int main(int argc, char* argv[]) {
    int numF = 1;          /* fonction de qualité : 1 pour f1, 2 pour f2 */
    int taillePop = 100;   /* taille de la population, entre 20 et 200 */
    int pSelect = 50;      /* taux de sélection en %, entre 10 et 90 */
    int nGen = 100;        /* nombre de générations, entre 20 et 200 */
    double pCroise = 0.5;  /* probabilité de croisement */

    if (argc == 5) {
        numF = atoi(argv[1]);
        taillePop = atoi(argv[2]);
        pSelect = atoi(argv[3]);
        nGen = atoi(argv[4]);
    }
    if ((argc != 1 && argc != 5) || numF < 1 || numF > 2
        || taillePop < 20 || taillePop > 200
        || pSelect < 10 || pSelect > 90 || nGen < 20 || nGen > 200) {
        printf("Usage : %s [numF taillePop pSelect nGen]\n", argv[0]);
        printf("numF : 1 ou 2, taillePop : 20 a 200, pSelect : 10 a 90, nGen : 20 a 200\n");
        return 1;
    }

    /* Paramètres imposés par le sujet pour f1 */
    int longIndiv = 8;
    double A = -1.0;
    double B = 1.0;
    if (numF == 2) {       /* paramètres imposés pour f2 */
        longIndiv = 16;
        A = 0.1;
        B = 5.0;
    }
    int tSelect = taillePop * pSelect / 100;   /* nombre d'individus conservés */

    srand((unsigned int)time(NULL));
    Population pop = initPopAleatoire(taillePop, longIndiv);
    for (int i = 0; i < nGen; i++) {
        pop = croiserPop(pop, taillePop, pCroise);
        pop = trierPopQuicksort(pop, longIndiv, A, B, numF);
        pop = selectionnerPop(pop, tSelect, taillePop);
    }

    /* Après la sélection, le meilleur individu est toujours en tête */
    unsigned long valeur = decoderIndiv(pop->indiv);
    double X = (double)valeur / (1UL << longIndiv) * (B - A) + A;
    double qualite;
    if (numF == 1)
        qualite = qualiteIndivF1(pop->indiv, longIndiv, A, B);
    else
        qualite = qualiteIndivF2(pop->indiv, longIndiv, A, B);

    printf("f%d | taillePop = %d | pSelect = %d %% | nGen = %d\n", numF, taillePop, pSelect, nGen);
    printf("Meilleur individu : valeur = %lu | X = %f | qualite = %f\n", valeur, X, qualite);

    libererPop(pop);
    return 0;
}
