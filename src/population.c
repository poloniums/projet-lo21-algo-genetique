#include <stdlib.h>
#include "population.h"
#include "individu.h"

static double qualite(Individu indiv, int longIndiv, double A, double B, int numF) {
    if (numF == 1) return qualiteIndivF1(indiv, longIndiv, A, B);
    return qualiteIndivF2(indiv, longIndiv, A, B);
}

static void echanger(NoeudIndividu* a, NoeudIndividu* b) {
    Individu tmp = a->indiv;
    a->indiv = b->indiv;
    b->indiv = tmp;
}

static void quicksortRec(NoeudIndividu* debut, NoeudIndividu* fin,
                         int longIndiv, double A, double B, int numF) {
    if (debut == fin || debut->suivant == fin)
        return;                                   /* 0 ou 1 élément */

    double qPivot = qualite(debut->indiv, longIndiv, A, B, numF);
    NoeudIndividu* sep = debut;

    for (NoeudIndividu* p = debut->suivant; p != fin; p = p->suivant) {
        if (qualite(p->indiv, longIndiv, A, B, numF) > qPivot) {
            sep = sep->suivant;
            echanger(sep, p);
        }
    }
    echanger(debut, sep);                         /* le pivot est à sa place */

    /* on trie les deux sous-listes */ 
    quicksortRec(debut, sep, longIndiv, A, B, numF);
    quicksortRec(sep->suivant, fin, longIndiv, A, B, numF);
}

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


Population trierPopQuicksort(Population pop, int longIndiv, double A, double B, int numF) {
    quicksortRec(pop, NULL, longIndiv, A, B, numF);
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


/* Garde les tSelect premiers individus et complète la liste par recopie. */
Population selectionnerPop(Population pop, int tSelect, int taillePop) {
    NoeudIndividu* dest = pop;
    NoeudIndividu* src = pop;
    int i;
    int k = 0;

    /* Rien à faire si tSelect est hors limites */
    if (tSelect <= 0 || tSelect >= taillePop)
        return pop;

    /* Placer dest sur le premier maillon à remplacer (numéro tSelect) */
    for (i = 0; i < tSelect; i++) {
        dest = dest->suivant;
    }

    /* Remplacer chaque maillon restant par une copie d'un des meilleurs */
    while (dest != NULL) {
        libererIndiv(dest->indiv);
        dest->indiv = copierIndiv(src->indiv);
        src = src->suivant;
        k++;
        if (k == tSelect) {
            src = pop;
            k = 0;
        }
        dest = dest->suivant;
    }
    return pop;
}

/* Renvoie l'individu situé au rang r (0 = premier) de la population. */
static Individu individuAuRang(Population pop, int r) {
    int i;
    for (i = 0; i < r; i++) {
        pop = pop->suivant;
    }
    return pop->indiv;
}

/* Ajoute indiv en tête de la population et renvoie la nouvelle tête. */
static Population ajouterIndiv(Population pop, Individu indiv) {
    NoeudIndividu* nouveau = malloc(sizeof(NoeudIndividu));
    if (nouveau == NULL) return pop;
    nouveau->indiv = indiv;
    nouveau->suivant = pop;
    return nouveau;
}

/* Crée P2 en croisant deux à deux des individus tirés au hasard dans P1. */
Population croiserPop(Population pop, int taillePop, double pCroise) {
    Population nouvelle = NULL;
    int nb = 0;
    Individu e1;
    Individu e2;

    while (nb < taillePop) {
        e1 = copierIndiv(individuAuRang(pop, rand() % taillePop));
        e2 = copierIndiv(individuAuRang(pop, rand() % taillePop));
        croiserIndiv(e1, e2, pCroise);
        nouvelle = ajouterIndiv(nouvelle, e1);
        nb++;
        if (nb < taillePop) {
            nouvelle = ajouterIndiv(nouvelle, e2);
            nb++;
        } else {
            libererIndiv(e2);   /* taillePop impair : e2 en trop */
        }
    }
    libererPop(pop);            /* on libère l'ancienne population */
    return nouvelle;
}
