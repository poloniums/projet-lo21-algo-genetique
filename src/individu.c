#include <stdlib.h>
#include <math.h>
#include "individu.h"

Liste initIndivIter(int longueur_individu) {
    if (longueur_individu <= 0) {
        return NULL;
    }

    Liste tete = NULL;
    for (int i = 0; i < longueur_individu; i++) {
        Liste nouveau = (Liste)malloc(sizeof(Noeud_Bit));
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

Liste initIndivRec(int longueur_individu) {
    if (longueur_individu <= 0) {
        return NULL;
    }

    Liste nouveau = (Liste)malloc(sizeof(Noeud_Bit));
    if (nouveau == NULL) {
        return NULL;
    }

    nouveau->bit = rand() % 2;
    nouveau->suivant = initIndivRec(longueur_individu - 1);

    return nouveau;
}

void libererIndiv(Liste individu) {
    Liste courant;
    while (individu != NULL) {
        courant = individu;
        individu = individu->suivant;
        free(courant);
    }
}

Liste copierIndiv(Liste individu) {
    if (individu == NULL) {
        return NULL;
    }

    Liste nouveau = (Liste)malloc(sizeof(Noeud_Bit));
    if (nouveau == NULL) {
        return NULL;
    }

    nouveau->bit = individu->bit;
    nouveau->suivant = copierIndiv(individu->suivant);

    return nouveau;
}

int decoderIndiv(Liste individu) {
    int resultat = 0;
    int puissance = 1;

    while (individu != NULL) {
        if (individu->bit == 1) {
            resultat += puissance;
        }
        puissance *= 2;
        individu = individu->suivant;
    }

    return resultat;
}

double qualiteIndivF1(Liste individu, int longIndiv, double A, double B) {
    int Y = decoderIndiv(individu);
    double X = ((double)Y / pow(2.0, longIndiv)) * (B - A) + A;
    double resultat = -(X * X);

    return resultat;
}

void croiserIndiv(Liste individu1, Liste individu2, double pCroise) {
    while (individu1 != NULL && individu2 != NULL) {
        double aleatoire = (double)rand() / RAND_MAX;
        if (aleatoire < pCroise) {
            int tempBit = individu1->bit;
            individu1->bit = individu2->bit;
            individu2->bit = tempBit;
        }
        individu1 = individu1->suivant;
        individu2 = individu2->suivant;
    }
}

double qualiteIndivF2(Liste individu, int longIndiv, double A, double B) {
    int Y = decoderIndiv(individu);
    double X = ((double)Y / pow(2.0, longIndiv)) * (B - A) + A;
    double resultat = -log(X);

    return resultat;
}