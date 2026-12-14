#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include "Snake.h"
#include "BlackJackV2.h"
#include "mastermind.h"
#include "tictactoe.h"
#include "casseBrique.h"

using namespace std;

int main() {
    int choix = 0;

    while (choix != 6) {
        system("cls");
        cout << "=== MENU ===" << endl;
        cout << "1. Snake" << endl;
        cout << "2. BlackJack" << endl;
        cout << "3. Mastermind" << endl;
        cout << "4. Tic Tac Toe" << endl;
        cout << "5. Casse Brique" << endl;
        cout << "6. Quitter" << endl;
        cout << "Votre choix : ";
        cin >> choix;

        if(choix == 1) 
        {
            jeuSnake();
        } 
        else if(choix == 2) 
        {
            jeuBlackJack();
        }
        else if(choix == 3)
        {
            jeuMastermind();
        }
        else if(choix == 4)
        {
            jeuTictactoe();
        }
        else if(choix == 5)
        {
            jeuCasseBrique();
        }
        else if (choix != 5) 
        {
            cout << "Choix invalide." << endl;
        }

        if (choix == 1 || choix == 2 || choix == 3 || choix == 4 || choix == 5) 
        {
            while (_kbhit())
            {
                _getch(); 
            }  
            cout << endl;    
            cout << "Appuyez sur une touche pour revenir au menu";
            _getch();
        }
    }
}