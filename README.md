# 🎮 Mini Jeu 2D — C + SDL2

Projet pédagogique en C utilisant **SDL2** : un mini jeu d'arcade 2D avec déplacement du joueur, ennemis qui rebondissent, pièces à collecter et score.

**Auteur : Anas Settaf — UM6P**

## ✨ Fonctionnalités
- Boucle de jeu avec **SDL2**
- Joueur contrôlé au clavier (**WASD / flèches**)
- Ennemis (IA simple, rebond écran)
- **Collision** AABB (player/enemy/coin)
- Score (barre visuelle sans police TTF)

## 🧱 Contrôles
- `WASD` ou flèches pour se déplacer
- `ESC` ou fermer la fenêtre pour quitter

## 🔧 Dépendances
- **SDL2** (libs + headers). Sous Ubuntu/Debian :
```bash
sudo apt-get update
sudo apt-get install -y libsdl2-dev
```
> Astuce : le `Makefile` utilise `sdl2-config` pour les flags.

## 🏗️ Build
```bash
make
./jeu_sdl
```

## 📂 Structure
```
include/   # headers (game, player, enemy, utils)
src/       # sources C
assets/    # images/sons (facultatifs, non requis dans cette version)
Makefile
README.md
```

## 📝 Notes
- Pour garder le projet portable (sans police/son), l'UI est **dessinée en rectangles**. Tu peux ajouter `SDL_ttf` / `SDL_mixer` ensuite.
- Dimensions : 960x540. Vitesse joueur : 260 px/s.

## 📄 Licence
MIT
