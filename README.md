# Projet LO21 : algorithme génétique en C

Projet réalisé en binôme par **Nicolas Richard** et **Paul-André Dubail**
(UTBM, UE LO21, automne 2026).

## Objectif

Le programme cherche la valeur qui maximise une fonction de qualité, avec une
version simplifiée d'un algorithme génétique. Un individu est une liste chaînée
de bits et une population est une liste chaînée d'individus.

À chaque génération, la population est croisée, triée par qualité décroissante
avec Quicksort, puis sélectionnée : les meilleurs individus remplacent les
moins bons.

| Fonction | A | B | longIndiv | Maximum attendu |
|---|---|---|---|---|
| f1(X) = -X² | -1 | 1 | 8 | X = 0 |
| f2(X) = -ln(X) | 0.1 | 5 | 16 | X = 0.1 |

## Structure du projet

- `include/` : types (`type.h`) et prototypes des modules
- `src/individu.c` : module Individu (initialisation, décodage, croisement, qualité)
- `src/population.c` : module Population (initialisation, tri, sélection, croisement)
- `src/main.c` : programme principal
- `tests/` : tests du module Population
- `scripts/` : scripts d'exécution
- `docs/` : algorithmes des deux modules

## Prérequis

`gcc`, `make` et `valgrind`. Sous Ubuntu ou WSL :

```
sudo apt install gcc make valgrind
```

## Utilisation

```
make                        # compiler
./algo_genetique            # lancer le programme
make valgrind               # vérifier la mémoire
./scripts/lancer_tests.sh   # lancer les tests
make clean                  # supprimer les fichiers compilés
```
