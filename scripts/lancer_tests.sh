#!/bin/bash
# Compile et lance tous les tests du dossier tests/ avec valgrind.
cd "$(dirname "$0")/.." || exit 1
mkdir -p obj

for fichier in tests/test_*.c; do
    nom=$(basename "$fichier" .c)
    echo "===== $nom ====="
    gcc -Wall -Wextra -std=c11 -g -Iinclude "$fichier" src/population.c src/individu.c -o "obj/$nom" -lm || exit 1
    valgrind -q --leak-check=full --error-exitcode=1 "./obj/$nom" || exit 1
done
echo "Tests termines, aucune erreur memoire."
