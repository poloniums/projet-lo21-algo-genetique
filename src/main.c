#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "type.h"
#include "individu.h"
#include "population.h"

int main(void) {
    srand((unsigned int)time(NULL));

    int longIndiv = rand() % 8 + 1; /* longueur aléatoire entre 1 et 8 */
    double pCroise = 0.5; /* probabilité de croisement */
    int TaillePop = rand() % 181 + 20; /* taille aléatoire entre 20 et 200 */
    int pSelect = rand() % 81 + 10; /* probabilité aléatoire de sélection entre 0 et 100 */
    int tSelect = (TaillePop * pSelect) / 100; /* nombre d'individus sélectionnés */
    int nGen = rand() % 181 + 20; /* nombre aléatoire de générations entre 20 et 200 */
    unsigned long valeurIndiv = 0;
    double qualiteIndiv = 0;

    Population pop = initPopAleatoire(TaillePop, longIndiv);
    for (int i = 0; i < nGen; i++) {
        pop = croiserPop(pop, TaillePop, pCroise);
        pop = trierPopQuicksort(pop, longIndiv, -1.0, 1.0, 1);
        pop = selectionnerPop(pop, tSelect, TaillePop);
    }
    pop = trierPopQuicksort(pop, longIndiv, -1.0, 1.0, 1);
    valeurIndiv = decoderIndiv(pop->indiv);
    qualiteIndiv = qualiteIndivF1(pop->indiv, longIndiv, -1.0, 1.0);
    printf("Valeur de l'individu le plus performant : %lu\n", valeurIndiv);
    printf("Qualité de l'individu le plus performant : %f\n", qualiteIndiv);
    
    libererPop(pop);
    return 0;

}
