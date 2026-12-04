//Include
#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include "Snake.h"

//Variable 
int largeur = 30;
int hauteur = 20;

//Struct
struct position {                            
    int x;
    int y;
};

struct Corps {                               
    position pos;                            
    Corps* prec;
    Corps* suiv;
};

struct Serpent {                            
    Corps* tete;
    Corps* queue;
};

//Fonction & Void
void ajouterTete(Serpent & serpent, position p) {         
    Corps* nouveau = new Corps;
    nouveau->pos=p;
    nouveau->prec=nullptr;
    nouveau->suiv=serpent.tete;
    if (serpent.tete != nullptr){
        serpent.tete->prec = nouveau;
    }
    else{
        serpent.queue = nouveau;
    }   
    serpent.tete = nouveau; 
}

void retirerQueue(Serpent & serpent) {                    
    Corps* temp = serpent.queue;                         
    serpent.queue = temp->prec;                          
    if (serpent.queue != nullptr){
        serpent.queue->suiv = nullptr;
    }
    else{
        serpent.tete = nullptr;
    }
    delete temp;
}

bool serpentSurCase(const Serpent & serpent, position p) {                    
    for (Corps* parcourir = serpent.tete; parcourir != nullptr; parcourir = parcourir->suiv){
        if (parcourir->pos.x == p.x && parcourir->pos.y == p.y)
            return true;
    }
    return false;
}

void creationArene(char arene[][100]) {                                 
    for (int i = 0; i < hauteur; ++i) {
        for (int j = 0; j < largeur; ++j) {
            if (i==0 || j==0 || i==hauteur-1 || j==largeur-1){
                arene[i][j] = '#';
            }
            else{
                arene[i][j] = ' ';
            }     
        }
    }
}

void affichage(char arene[][100], int score) {
    for (int i = 0; i < hauteur; ++i) {
        for (int j = 0; j < largeur; ++j)
        std::cout << arene[i][j];
        std::cout << std::endl;
    }
    std::cout << "Score : " << score << std::endl;
}

position nouvellePomme(Serpent & serpent) {                                                                                              
    position p;
    p.x = rand() % (largeur - 2) + 1;                      //on tire un nombre aléatoire qu'on module a 28, puis on rajoute 1 pour etre entre 1 et 28
    p.y = rand() % (hauteur - 2) + 1;
    while (serpentSurCase(serpent, p)){
        p.x = rand() % (largeur - 2) + 1;                      
        p.y = rand() % (hauteur - 2) + 1;
    }
    return p;
}

void jeuSnake() {
    srand(time(NULL));                                  // Pour l'aléatoire 

    char arene[100][100];                               //Tableau de l'arene

    position deplacement = {1, 0};                      //Direction par défaut si le joueur ne fait rien 
    bool enVie = true;                                  //Verifie si le joueur a perdu
    int score = 0;                                      //Score du joueur ( s'obtient en mangeant des pommes )

    //Création du serpent
    Serpent serpent;
    serpent.tete=NULL;
    serpent.queue=NULL;
    ajouterTete(serpent, {15, 10});                     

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

        //Condition de vie
        if (nouvelle.x <= 0 || nouvelle.x >= largeur - 1 || nouvelle.y <= 0 || nouvelle.y >= hauteur - 1){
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

        for(Corps* verifCorps = serpent.tete; verifCorps != nullptr; verifCorps = verifCorps->suiv){
            if (verifCorps == serpent.tete) {
                arene[verifCorps->pos.y][verifCorps->pos.x] = '0';
            }
            else{
                arene[verifCorps->pos.y][verifCorps->pos.x] = 'o';
            }
        }

        system("cls");
        affichage(arene, score);
        Sleep(200);
    }

    std::cout << "Perdu ! Score final : " << score << std::endl;
}