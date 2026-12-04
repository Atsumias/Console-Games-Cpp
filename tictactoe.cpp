#include <iostream>
#include <limits>
#include <cstdlib>
#include "tictactoe.h"

// ---------------------------------------------------------------
// TIC TAC STACK
// Chaque joueur a 6 pièces : 2 petites (1), 2 moyennes (2), 2 grandes (3).
// Une pièce peut être posée sur une case vide ou sur une pièce PLUS PETITE
// (la sienne ou celle de l'adversaire). Les cases sont donc des piles.
// À son tour, on peut :
//   1) poser une pièce de sa réserve
//   2) déplacer une de ses pièces visibles (dessus de pile) vers une autre case
// Le premier qui aligne 3 pièces visibles gagne.
// Attention : si en soulevant une pièce on découvre l'alignement de
// l'adversaire, c'est l'adversaire qui gagne !
// ---------------------------------------------------------------

const char SYMBOLE[2] = {'X', 'O'};

struct Piece
{
    int joueur; // 0 ou 1
    int taille; // 1, 2 ou 3
};

struct Case
{
    Piece pile[3];
    int hauteur;
};

struct Jeu
{
    Case grille[3][3];
    int reserve[2][4]; // reserve[joueur][taille]
};

void init(Jeu &jeu)
{
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            jeu.grille[i][j].hauteur = 0;
    for (int p = 0; p < 2; ++p)
        for (int t = 1; t <= 3; ++t)
            jeu.reserve[p][t] = 2;
}

const Piece &dessus(const Case &c)
{
    return c.pile[c.hauteur - 1];
}

bool peutPoser(const Case &c, int taille)
{
    return c.hauteur == 0 || dessus(c).taille < taille;
}

void afficher(const Jeu &jeu)
{
    std::cout << "\n      0    1    2\n";
    for (int i = 0; i < 3; ++i)
    {
        std::cout << "  " << i << "   ";
        for (int j = 0; j < 3; ++j)
        {
            const Case &c = jeu.grille[i][j];
            if (c.hauteur == 0)
                std::cout << "  ";
            else
                std::cout << SYMBOLE[dessus(c).joueur] << dessus(c).taille;
            if (j < 2)
                std::cout << " | ";
        }
        std::cout << '\n';
        if (i < 2)
            std::cout << "     ---+----+---\n";
    }
    std::cout << "\nRéserves (nombre de pièces restantes) :\n";
    for (int p = 0; p < 2; ++p)
    {
        std::cout << "  " << SYMBOLE[p] << " : petites(1) x" << jeu.reserve[p][1]
                  << " | moyennes(2) x" << jeu.reserve[p][2]
                  << " | grandes(3) x" << jeu.reserve[p][3] << '\n';
    }
    std::cout << '\n';
}

bool possede(const Jeu &jeu, int l, int c, int joueur)
{
    const Case &cs = jeu.grille[l][c];
    return cs.hauteur > 0 && dessus(cs).joueur == joueur;
}

bool aGagne(const Jeu &jeu, int j)
{
    for (int i = 0; i < 3; ++i)
    {
        if (possede(jeu, i, 0, j) && possede(jeu, i, 1, j) && possede(jeu, i, 2, j)) return true; // ligne
        if (possede(jeu, 0, i, j) && possede(jeu, 1, i, j) && possede(jeu, 2, i, j)) return true; // colonne
    }
    if (possede(jeu, 0, 0, j) && possede(jeu, 1, 1, j) && possede(jeu, 2, 2, j)) return true;
    if (possede(jeu, 0, 2, j) && possede(jeu, 1, 1, j) && possede(jeu, 2, 0, j)) return true;
    return false;
}

// Lit un entier ; retourne false si la saisie est invalide.
// Quitte proprement si l'entrée est fermée (Ctrl+D / Ctrl+Z).
bool lireEntier(int &n)
{
    if (std::cin >> n)
        return true;
    if (std::cin.eof())
    {
        std::cout << "\nFin de l'entrée, au revoir.\n";
        std::exit(0);
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return false;
}

bool lireCoord(int &l, int &c)
{
    std::cout << "  ligne (0-2) : ";
    if (!lireEntier(l))
    {
        std::cout << "Saisie invalide.\n";
        return false;
    }
    std::cout << "  colonne (0-2) : ";
    if (!lireEntier(c))
    {
        std::cout << "Saisie invalide.\n";
        return false;
    }
    if (l < 0 || l > 2 || c < 0 || c > 2)
    {
        std::cout << "Les coordonnées doivent être entre 0 et 2.\n";
        return false;
    }
    return true;
}

// Fait jouer un coup valide au joueur j (ou abandon).
void jouer(Jeu &jeu, int j, bool &abandon)
{
    while (true)
    {
        std::cout << "Joueur " << SYMBOLE[j]
                  << " - 1) poser une pièce  2) déplacer une pièce  3) abandonner : ";
        int choix;
        if (!lireEntier(choix))
        {
            std::cout << "Saisie invalide.\n";
            continue;
        }

        if (choix == 3)
        {
            abandon = true;
            return;
        }
        else if (choix == 1)
        {
            int t;
            std::cout << "Taille (1=petite, 2=moyenne, 3=grande) : ";
            if (!lireEntier(t) || t < 1 || t > 3)
            {
                std::cout << "Taille invalide.\n";
                continue;
            }
            if (jeu.reserve[j][t] == 0)
            {
                std::cout << "Tu n'as plus de pièce de cette taille.\n";
                continue;
            }
            int l, c;
            std::cout << "Où poser ?\n";
            if (!lireCoord(l, c))
                continue;
            Case &cs = jeu.grille[l][c];
            if (!peutPoser(cs, t))
            {
                std::cout << "Impossible : il faut une case vide ou une pièce plus petite.\n";
                continue;
            }
            cs.pile[cs.hauteur++] = Piece{j, t};
            jeu.reserve[j][t]--;
            return;
        }
        else if (choix == 2)
        {
            int l1, c1, l2, c2;
            std::cout << "Quelle pièce déplacer ?\n";
            if (!lireCoord(l1, c1))
                continue;
            Case &src = jeu.grille[l1][c1];
            if (src.hauteur == 0 || dessus(src).joueur != j)
            {
                std::cout << "Il n'y a pas une de tes pièces visibles ici.\n";
                continue;
            }
            std::cout << "Où la déplacer ?\n";
            if (!lireCoord(l2, c2))
                continue;
            if (l1 == l2 && c1 == c2)
            {
                std::cout << "C'est la même case.\n";
                continue;
            }
            Case &dst = jeu.grille[l2][c2];
            Piece p = dessus(src);
            if (!peutPoser(dst, p.taille))
            {
                std::cout << "Impossible : il faut une case vide ou une pièce plus petite.\n";
                continue;
            }
            src.hauteur--;
            dst.pile[dst.hauteur++] = p;
            return;
        }
        else
        {
            std::cout << "Choix invalide.\n";
        }
    }
}

bool partie()
{
    Jeu jeu;
    init(jeu);
    int j = 0;

    while (true)
    {
        afficher(jeu);
        bool abandon = false;
        jouer(jeu, j, abandon);
        int adv = 1 - j;

        if (abandon)
        {
            std::cout << "Le joueur " << SYMBOLE[j] << " abandonne. Le joueur "
                      << SYMBOLE[adv] << " gagne !\n";
            break;
        }
        // Si l'adversaire a un alignement (même découvert par notre coup), il gagne.
        if (aGagne(jeu, adv))
        {
            afficher(jeu);
            std::cout << "Le joueur " << SYMBOLE[adv] << " a gagné !\n";
            break;
        }
        if (aGagne(jeu, j))
        {
            afficher(jeu);
            std::cout << "Le joueur " << SYMBOLE[j] << " a gagné !\n";
            break;
        }
        j = adv;
    }

    char rep;
    std::cout << "Rejouer ? (o/n) : ";
    std::cin >> rep;
    return rep == 'o' || rep == 'O';
}

void jeuTictactoe()
{
    std::cout << "=== TIC TAC STACK ===\n";
    std::cout << "Pose ou déplace tes pièces (taille 1 < 2 < 3). Une grande pièce\n";
    std::cout << "peut recouvrir une plus petite. Alignez 3 pièces visibles pour gagner !\n";
    while (partie())
    {
    }
    std::cout << "Merci d'avoir joué !\n";
}