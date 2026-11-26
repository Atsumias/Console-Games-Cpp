#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include "Snake.h"
#include "BlackJackV2.h"

using namespace std;

int main() {
    srand(time(NULL));          // une seule fois pour tout le programme
    int choix = 0;

    while (choix != 3) {
        system("cls");
        cout << "=== MENU ===" << endl;
        cout << "1. Snake" << endl;
        cout << "2. BlackJack" << endl;
        cout << "3. Quitter" << endl;
        cout << "Votre choix : ";
        cin >> choix;

        if (choix == 1) {
            jeuSnake();
        } else if (choix == 2) {
            jeuBlackJack();
        } else if (choix != 3) {
            cout << "Choix invalide." << endl;
            cin.clear();                    // si l'utilisateur tape une lettre
            cin.ignore(10000, '\n');
        }

        if (choix == 1 || choix == 2) {
            while (_kbhit()) _getch();      // vide les touches restantes du jeu
            cout << "\nAppuyez sur une touche pour revenir au menu...";
            _getch();
        }
    }
}