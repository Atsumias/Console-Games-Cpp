#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include "Snake.h"
                    
int LARGEUR = 30;
int HAUTEUR = 20;

struct position {                            //Position du serpent
    int x;
    int y;
};

struct Corps {                               //Corps du serpent composé de la position de la partie du corps, et
    position pos;                            //des pointeurs vers le corps suivant et le corps d'avant
    Corps* prec;
    Corps* suiv;
};

struct Serpent {                            //Tete et queue du serpent 
    Corps* tete;
    Corps* queue;
};

void ajouterTete(Serpent & s, position p) {         
    Corps* nouveau = new Corps;
    nouveau->pos=p;
    nouveau->prec=nullptr;
    nouveau->suiv=s.tete;
    if (s.tete != nullptr){
        s.tete->prec = nouveau;
    }
    else{
        s.queue = nouveau;
    }   
    s.tete = nouveau; 
}

void retirerQueue(Serpent & s) {                    // On créer un pointeur qui prends les valeurs de la queue
    Corps* avant = s.queue;                         // la queue devient l'avant dernier maillon
    s.queue = avant->prec;                          //Si la queue n'est pas null, le maillon suiv est forcément nul
    if (s.queue != nullptr){
        s.queue->suiv = nullptr;
    }
    else{
        s.tete = nullptr;
    }
    delete avant;
}

bool serpentSurCase(const Serpent & s, position p) {                    // On parcourt le corps du serpent, et on vérifie si son corps est sur la case
    for (Corps* c = s.tete; c != nullptr; c = c->suiv){
        if (c->pos.x == p.x && c->pos.y == p.y)
            return true;
    }
    return false;
}

void creationArene(char arene[][100]) {                                 
    for (int i = 0; i < HAUTEUR; ++i) {
        for (int j = 0; j < LARGEUR; ++j) {
            if (i==0 || j==0 || i==HAUTEUR-1 || j==LARGEUR-1){
                arene[i][j] = '#';
            }
            else{
                arene[i][j] = ' ';
            }     
        }
    }
}

void affichage(char arene[][100], int score) {
    for (int i = 0; i < HAUTEUR; ++i) {
        for (int j = 0; j < LARGEUR; ++j)
        std::cout << arene[i][j];
        std::cout << std::endl;
    }
    std::cout << "Score : " << score << std::endl;
}

position nouvellePomme(Serpent & s) {                                  // renvoie une position ( x et y )                                                             */
    position p;
    p.x = rand() % (LARGEUR - 2) + 1;                      //on tire un nombre aléatoire qu'on module a 28, puis on rajoute 1 pour etre entre 1 et 28
    p.y = rand() % (HAUTEUR - 2) + 1;
    while (serpentSurCase(s, p)){
        p.x = rand() % (LARGEUR - 2) + 1;                      
        p.y = rand() % (HAUTEUR - 2) + 1;
    }
    return p;
}

void jeuSnake() {
    srand(time(NULL));                                  // Pour l'aléatoire 

    char arene[100][100];                               //Tableau de l'arene

    position deplacement = {1, 0};                      //Direction par défaut si le joueur ne fait rien 
    bool enVie = true;                                  //Verifie si le joueur a perdu
    int score = 0;                                      //Score du joueur ( s'obtient en mangeant des pommes )

    Serpent serpent;
    serpent.tete=NULL;
    serpent.queue=NULL;
    ajouterTete(serpent, {15, 10});                     // Utilise la liste serpent, en le plaçant a la bonne position 

    position pomme = nouvellePomme(serpent);            //Apparition de la première pomme

    while (enVie) {
        if (_kbhit()) {
            char touche = _getch();
            if(touche == 'z' && deplacement.y != 1){ 
                deplacement = {0, -1}; 
            }
            if(touche == 's' && deplacement.y != -1){ 
                deplacement = {0, 1}; 
            }
            if(touche == 'q' && deplacement.x != 1){ 
                deplacement = {-1, 0}; 
            }
            if(touche == 'd' && deplacement.x != -1){ 
                deplacement = {1, 0};  
            }
        }

        position nouvelle = {serpent.tete->pos.x + deplacement.x , serpent.tete->pos.y + deplacement.y};

        if (nouvelle.x <= 0 || nouvelle.x >= LARGEUR - 1 || nouvelle.y <= 0 || nouvelle.y >= HAUTEUR - 1){
            enVie = false;
        }
        else if (serpentSurCase(serpent, nouvelle)) {
            enVie = false;
        }
        else {
            ajouterTete(serpent, nouvelle);
            if (nouvelle.x == pomme.x && nouvelle.y == pomme.y) {
                ++score;
                pomme = nouvellePomme(serpent);
            } else {
                retirerQueue(serpent);
            }
        }

        creationArene(arene);

        arene[pomme.y][pomme.x] = '*';

        for(Corps* c = serpent.tete; c != nullptr; c = c->suiv){
            if (c == serpent.tete) {
                arene[c->pos.y][c->pos.x] = '0';
            }
            else{
                arene[c->pos.y][c->pos.x] = 'o';
            }
        }

        system("cls");
        affichage(arene, score);
        Sleep(200);
    }

    std::cout << "Perdu ! Score final : " << score << std::endl;
}