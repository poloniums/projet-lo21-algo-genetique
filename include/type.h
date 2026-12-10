#ifndef TYPE_H
#define TYPE_H

typedef unsigned char Bit; /* Valeur 0 ou 1 */

typedef struct NoeudBit {
    Bit bit;
    struct NoeudBit* suivant;
} NoeudBit;

typedef NoeudBit* Individu;

typedef struct NoeudIndividu {
    Individu indiv;
    struct NoeudIndividu* suivant;
} NoeudIndividu;

typedef NoeudIndividu* Population;

#endif
