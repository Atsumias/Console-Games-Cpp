# Console Games C++

[English](#english) | [Français](#français)

---

## English

Two small console games written in C++ to practice: **Snake** and **Blackjack**. A text menu lets you choose which one to play.

### Snake

- 30x20 arena, the snake moves continuously
- Controls: `Z` (up), `Q` (left), `S` (down), `D` (right)
- Random apples, score tracking, the snake grows when it eats
- Game over when hitting a wall or its own body, with the final score displayed
- The snake's body is a doubly linked list using dynamic memory

### Blackjack

- 52-card deck, cards stored in a `struct`
- Controls: `1` to draw a card, `0` to stay
- The dealer plays automatically
- Aces count as 1 or 11
- Bust, win, loss and draw detection, with ASCII art end screens

### Requirements

- Windows (the code uses `conio.h` and `windows.h`)
- A C++ compiler supporting C++11, such as MinGW-w64

### Build and run

```bash
g++ -std=c++11 main.cpp Snake.cpp BlackJackV2.cpp -o Jeux.exe
Jeux.exe
```

### Project structure

```
Console-Games-Cpp/
├── main.cpp
├── Snake.cpp
├── Snake.h
├── BlackJackV2.cpp
├── BlackJackV2.h
├── LICENSE
└── README.md
```

### Known issues and ideas

- In Blackjack, the same card can be drawn twice
- Snake's memory management could be cleaner
- No betting system in Blackjack yet
- Input validation is basic
- Not cross-platform for now

### License

See the `LICENSE` file.

---

## Français

Deux petits jeux en console écrits en C++ pour m'entraîner : **Snake** et **Blackjack**. Un menu texte permet de choisir lequel lancer.

### Snake

- Arène de 30x20, le serpent avance en continu
- Commandes : `Z` (haut), `Q` (gauche), `S` (bas), `D` (droite)
- Pommes aléatoires, score, le serpent grandit quand il mange
- Game over en touchant un mur ou son propre corps, avec le score final affiché
- Le corps du serpent est une liste doublement chaînée en mémoire dynamique

### Blackjack

- Paquet de 52 cartes, cartes stockées dans une `struct`
- Commandes : `1` pour piocher, `0` pour rester
- Le croupier joue automatiquement
- L'as vaut 1 ou 11
- Détection du dépassement de 21, des victoires, défaites et égalités, avec des écrans de fin en ASCII art

### Prérequis

- Windows (le code utilise `conio.h` et `windows.h`)
- Un compilateur C++ compatible C++11, comme MinGW-w64

### Compilation et lancement

```bash
g++ -std=c++11 main.cpp Snake.cpp BlackJackV2.cpp -o Jeux.exe
Jeux.exe
```

### Structure du projet

```
Console-Games-Cpp/
├── main.cpp
├── Snake.cpp
├── Snake.h
├── BlackJackV2.cpp
├── BlackJackV2.h
├── LICENSE
└── README.md
```

### Problèmes connus et idées

- Au Blackjack, la même carte peut être tirée deux fois
- La gestion de la mémoire du Snake peut être plus propre
- Pas encore de système de mises au Blackjack
- La validation des saisies est basique
- Pas compatible multiplateforme pour l'instant

### Licence

Voir le fichier `LICENSE`.