#include <stdlib.h>
#include <math.h>
#include "type.h"
#include "individu.h"

Individu initIndivIter(int longIndiv) {
    if (longIndiv <= 0) {
        return NULL;
    }

    Individu tete = NULL;
    for (int i = 0; i < longIndiv; i++) {
        Individu nouveau = (Individu)malloc(sizeof(NoeudBit));
        if (nouveau == NULL) {
            libererIndiv(tete);
            return NULL;
        }
        nouveau->bit = rand() % 2;
        nouveau->suivant = tete;
        tete = nouveau;
    }

    return tete;
}

Individu initIndivRec(int longIndiv) {
    if (longIndiv <= 0) {
        return NULL;
    }

    Individu nouveau = (Individu)malloc(sizeof(NoeudBit));
    if (nouveau == NULL) {
        return NULL;
    }

    nouveau->bit = rand() % 2;
    nouveau->suivant = initIndivRec(longIndiv - 1);

    return nouveau;
}

void libererIndiv(Individu indiv) {
    Individu courant;
    while (indiv != NULL) {
        courant = indiv;
        indiv = indiv->suivant;
        free(courant);
    }
}

Individu copierIndiv(Individu indiv) {
    if (indiv == NULL) {
        return NULL;
    }

    Individu nouveau = (Individu)malloc(sizeof(NoeudBit));
    if (nouveau == NULL) {
        return NULL;
    }

    nouveau->bit = indiv->bit;
    nouveau->suivant = copierIndiv(indiv->suivant);

    return nouveau;
}

unsigned long decoderIndiv(Individu indiv) {
    unsigned long resultat = 0;
    unsigned long puissance = 1;

    while (indiv != NULL) {
        if (indiv->bit == 1) {
            resultat += puissance;
        }
        puissance *= 2;
        indiv = indiv->suivant;
    }

    return resultat;
}

double qualiteIndivF1(Individu indiv, int longIndiv, double A, double B) {
    unsigned long Y = decoderIndiv(indiv);
    double X = ((double)Y / pow(2.0, longIndiv)) * (B - A) + A;
    double resultat = -(X * X);

    return resultat;
}

void croiserIndiv(Individu indiv1, Individu indiv2, double pCroise) {
    while (indiv1 != NULL && indiv2 != NULL) {
        double aleatoire = (double)rand() / RAND_MAX;
        if (aleatoire < pCroise) {
            int tempBit = indiv1->bit;
            indiv1->bit = indiv2->bit;
            indiv2->bit = tempBit;
        }
        indiv1 = indiv1->suivant;
        indiv2 = indiv2->suivant;
    }
}

double qualiteIndivF2(Individu indiv, int longIndiv, double A, double B) {
    int Y = decoderIndiv(indiv);
    double X = ((double)Y / pow(2.0, longIndiv)) * (B - A) + A;
    double resultat = -log(X);

    return resultat;
}