# Console Games C++

[English](#english) | [Français](#français)

---

## English

Five small console games written in C++ to practice: **Snake**, **Blackjack**, **Mastermind**, **Tic Tac Stack** and **Brick Breaker**. A text menu lets you choose which one to play.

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

### Mastermind

- A secret code is randomly generated, you have 10 attempts to find it
- Configurable code length (2 to 6) and number of values (3 to 8)
- Enter your guess as separate numbers, e.g. `1 2 3` (not `123`)
- After each attempt: number of well-placed, misplaced and wrong values
- The secret code is revealed on a loss, and you can replay right away
- Input validation on every entry

### Tic Tac Stack

A variant of Tic Tac Toe for two players on the same keyboard.

- 3x3 grid, each player has 6 pieces: 2 small (1), 2 medium (2) and 2 large (3)
- A piece can be placed on an empty cell or on top of a **smaller** piece (yours or your opponent's)
- On your turn you can: place a piece from your reserve, move one of your visible pieces, or give up
- Align 3 visible pieces (row, column or diagonal) to win
- Careful: if lifting a piece reveals your opponent's alignment, your opponent wins!
- Coordinates are entered as row then column (0 to 2)

### Brick Breaker

- 30x20 arena with 3 rows of bricks (`X`), a paddle (`=======`) and a ball (`O`)
- Controls: `Q` (left) and `D` (right) to move the paddle
- The ball bounces off the walls, the ceiling, the paddle and the bricks
- Each destroyed brick gives 1 point
- You have 3 lives: you lose one when the ball goes below the paddle
- You win when every brick is destroyed, and lose when you run out of lives
- The paddle and the bricks are stored in separate arrays (the arena is redrawn every frame)

### Requirements

- Windows (the code uses `conio.h` and `windows.h`)
- A C++ compiler supporting C++11, such as MinGW-w64

### Build and run

```bash
g++ -std=c++11 main.cpp Snake.cpp BlackJackV2.cpp mastermind.cpp tictactoe.cpp casseBrique.cpp -o Jeux.exe
Jeux.exe
```

Or compile every source file at once:

```bash
g++ -std=c++11 *.cpp -o Jeux.exe
```

### Project structure

```
Console-Games-Cpp/
├── main.cpp
├── Snake.cpp
├── Snake.h
├── BlackJackV2.cpp
├── BlackJackV2.h
├── mastermind.cpp
├── mastermind.h
├── tictactoe.cpp
├── tictactoe.h
├── casseBrique.cpp
├── casseBrique.h
├── LICENSE
└── README.md
```

### Known issues and ideas

- In Blackjack, the same card can be drawn twice
- Snake's memory management could be cleaner (the list is not freed at game over)
- No betting system in Blackjack yet
- Input validation is basic in the main menu, Snake and Blackjack
- Accented characters in Tic Tac Stack may display incorrectly in some Windows consoles (try `chcp 65001` before launching)
- No computer opponent in Tic Tac Stack yet
- Brick Breaker: the ball always bounces the same way on the paddle (the angle could depend on where it hits), and no levels or end screen yet
- Not cross-platform for now

### License

See the `LICENSE` file.

---

## Français

Cinq petits jeux en console écrits en C++ pour m'entraîner : **Snake**, **Blackjack**, **Mastermind**, **Tic Tac Stack** et **Casse-briques**. Un menu texte permet de choisir lequel lancer.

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

### Mastermind

- Un code secret est généré aléatoirement, tu as 10 essais pour le trouver
- Taille du code (2 à 6) et nombre de valeurs (3 à 8) configurables
- La proposition se saisit avec des nombres séparés, par exemple `1 2 3` (et non `123`)
- Après chaque essai : nombre de valeurs bien placées, mal placées et de mauvaises couleurs
- Le code secret est révélé en cas de défaite, et on peut rejouer directement
- Validation des saisies à chaque entrée

### Tic Tac Stack

Une variante du Morpion pour deux joueurs sur le même clavier.

- Grille 3x3, chaque joueur possède 6 pièces : 2 petites (1), 2 moyennes (2) et 2 grandes (3)
- Une pièce peut être posée sur une case vide ou sur une pièce **plus petite** (la sienne ou celle de l'adversaire)
- À son tour, on peut : poser une pièce de sa réserve, déplacer une de ses pièces visibles, ou abandonner
- Aligner 3 pièces visibles (ligne, colonne ou diagonale) pour gagner
- Attention : si en soulevant une pièce tu découvres l'alignement de l'adversaire, c'est lui qui gagne !
- Les coordonnées se saisissent en ligne puis colonne (de 0 à 2)

### Casse-briques

- Arène de 30x20 avec 3 rangées de briques (`X`), une raquette (`=======`) et une balle (`O`)
- Commandes : `Q` (gauche) et `D` (droite) pour déplacer la raquette
- La balle rebondit sur les murs, le plafond, la raquette et les briques
- Chaque brique détruite rapporte 1 point
- Tu as 3 vies : tu en perds une quand la balle passe sous la raquette
- Tu gagnes quand toutes les briques sont détruites, et tu perds quand il n'y a plus de vies
- La raquette et les briques sont stockées dans des tableaux séparés (l'arène est redessinée à chaque image)

### Prérequis

- Windows (le code utilise `conio.h` et `windows.h`)
- Un compilateur C++ compatible C++11, comme MinGW-w64

### Compilation et lancement

```bash
g++ -std=c++11 main.cpp Snake.cpp BlackJackV2.cpp mastermind.cpp tictactoe.cpp casseBrique.cpp -o Jeux.exe
Jeux.exe
```

Ou pour compiler tous les fichiers sources d'un coup :

```bash
g++ -std=c++11 *.cpp -o Jeux.exe
```

### Structure du projet

```
Console-Games-Cpp/
├── main.cpp
├── Snake.cpp
├── Snake.h
├── BlackJackV2.cpp
├── BlackJackV2.h
├── mastermind.cpp
├── mastermind.h
├── tictactoe.cpp
├── tictactoe.h
├── casseBrique.cpp
├── casseBrique.h
├── LICENSE
└── README.md
```

### Problèmes connus et idées

- Au Blackjack, la même carte peut être tirée deux fois
- La gestion de la mémoire du Snake peut être plus propre (la liste n'est pas libérée à la fin de la partie)
- Pas encore de système de mises au Blackjack
- La validation des saisies est basique dans le menu principal, le Snake et le Blackjack
- Les caractères accentués du Tic Tac Stack peuvent mal s'afficher dans certaines consoles Windows (essaie `chcp 65001` avant de lancer le programme)
- Pas d'adversaire ordinateur au Tic Tac Stack pour l'instant
- Casse-briques : la balle rebondit toujours de la même façon sur la raquette (l'angle pourrait dépendre de l'endroit touché), et il n'y a pas encore de niveaux ni d'écran de fin
- Pas compatible multiplateforme pour l'instant

### Licence

Voir le fichier `LICENSE`.
