# Run for Love

Jeu 2D en SFML 2.

## Compilation

```bash
cmake -S . -B build
cmake --build build
./build/game
```

## Commandes

- **PLAY** : lancer la partie
- **ABOUT** : afficher la page d'information
- **EXIT** : quitter le jeu
- **ESPACE / Flèche Haut** : saut
- **Flèche Bas** : se baisser
- **ENTREE** : revenir au menu après victoire ou défaite

## Principe

Le prince court dans la forêt pour rejoindre sa princesse.
Il doit éviter les obstacles et les oiseaux.
Chaque collision enlève un coeur. Au bout de 3 pertes, la partie est perdue.
Les pièces augmentent le score.
