#!/bin/bash
# Compile puis lance le programme avec f1 et f2 pour plusieurs parametres.
cd "$(dirname "$0")/.." || exit 1
make || exit 1

for numF in 1 2; do
    for params in "20 50 20" "100 50 50" "100 10 100" "100 90 100" "200 50 200"; do
        echo
        ./algo_genetique $numF $params
        sleep 1   # srand(time(NULL)) change chaque seconde
    done
done
