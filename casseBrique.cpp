// Include 
#include <iostream>
#include <conio.h>      
#include <windows.h>    
#include <cstdlib>
#include "casseBrique.h"   

//Usingnamespace
using namespace std;

//Struct
struct Position
{
    int x, y;
};

struct Balle
{
    Position position;
    int directionX;
    int directionY;
};

//Variable
const int largeur = 30;
const int hauteur = 20;

//Tableau
char arene[hauteur][largeur];
int briques[hauteur][largeur];

//Partie
int score=0;
int vie=3;
bool envie=true;
int briquesRestantes;

//Raquette
int raquettePosition;
int raquetteLargeur;


//Création de l'arène
void creationArene(char arene[hauteur][largeur])
{
    for(int i=0; i<hauteur; ++i)
    {
        for(int j=0; j<largeur; ++j)
        {
            if(i == 0 || j == 0 || i == hauteur-1 || j == largeur-1)
            {
                arene[i][j]='#';
            }
            else
            {
               arene[i][j]=' '; 
            }    
        } 
    }
}

//Placer les briques
void placerBriques(int briques[hauteur][largeur])
{
    briquesRestantes = 0;

    for(int i=0; i<hauteur; ++i)
    {
        for(int j=0; j<largeur; ++j)
        {
            briques[i][j] = 0;                       
        }
    }

    for(int i=2; i<=4; ++i)                          
    {
        for(int j=2; j<largeur-2; ++j)               
        {
            briques[i][j] = 1;
            briquesRestantes++;
        }
    }
}

//Placer la raquette 
void placerRaquette(char arene[hauteur][largeur])
{
    for(int j=raquettePosition; j<raquettePosition+raquetteLargeur; ++j)
    {
        arene[hauteur-2][j] = '=';
    }
}

//Placer la balle
void placerBalle(char arene[hauteur][largeur], Balle balle)
{
    arene[balle.position.y][balle.position.x] = 'O';
}

//Destruction des briques au contact de la balle
void collisionBriques(Balle & balle)
{
    int verifX = balle.position.x + balle.directionX;     
    int verifY = balle.position.y + balle.directionY;

    if(briques[verifY][verifX] == 1)
    {
        briques[verifY][verifX] = 0;
        briquesRestantes--;
        score++;
        balle.directionY = -balle.directionY;

        if(briquesRestantes == 0)                      
        {
            envie = false;
        }
    }
}

//Remettre la balle sur la raquette en cas de perte de vie
void replacerBalle(Balle & balle)
{
    balle.position.x = raquettePosition + raquetteLargeur / 2;
    balle.position.y = hauteur-3;
    balle.directionX = 1;
    balle.directionY = -1;
}

//Deplacement de la balle
void deplacerBalle(Balle & balle)
{
    int mouvementX = balle.position.x + balle.directionX;     
    int mouvementY = balle.position.y + balle.directionY;

    //Inverser la direction sur l'axe X
    if(mouvementX == 0 || mouvementX == largeur-1)
    {
        balle.directionX = -balle.directionX;
    }

    //Inverser la direction sur l'axe Y
    if(mouvementY == 0)
    {
        balle.directionY = -balle.directionY;
    }

    //Condition de retour de balle sur la raquette
    else if(mouvementY == hauteur-2 && mouvementX >= raquettePosition && mouvementX < raquettePosition + raquetteLargeur)
    {
        balle.directionY = -1;
    }

    collisionBriques(balle);

    //Initialiser la nouvelle position de la balle
    balle.position.x = balle.position.x + balle.directionX;
    balle.position.y = balle.position.y + balle.directionY;

    //Si le joueur rate la balle
    if(balle.position.y == hauteur-1)
    {
        vie--;
        if(vie == 0)
        {
            envie = false;
        }
        replacerBalle(balle);
    }
}

//Deplacement de la raquette
void commande()
{
    char touche = 0;

    while(_kbhit())            
    {
        touche = _getch();      
    }

    if(touche == 'q' && raquettePosition > 1)
    {
        raquettePosition--;
    }
    if(touche == 'd' && raquettePosition < largeur-1-raquetteLargeur)
    {
        raquettePosition++;
    }
}

// Affichage du jeu
void affichage(char arene[hauteur][largeur])
{
    for(int i=0; i<hauteur; ++i)
    {
        for(int j=0; j<largeur; ++j)
        {
            if(briques[i][j] == 1)
            {
                arene[i][j] = 'X';
            }

            cout<<arene[i][j];
        }
        cout<<endl;
    }
    cout<<"Score : "<<score<<"   Vies : "<<vie<<endl;
}

// Main
void jeuCasseBrique()
{
    //Raquette
    raquetteLargeur=7;
    raquettePosition = (largeur - raquetteLargeur) / 2;

    //Initialiser la balle
    Balle balle;

    balle.position.x = raquettePosition + raquetteLargeur / 2;
    balle.position.y = hauteur-3;

    balle.directionX=1;
    balle.directionY=-1;

    placerBriques(briques);

     while(envie)
    {
        commande();
        deplacerBalle(balle);      
        creationArene(arene);
        placerRaquette(arene);
        placerBalle(arene, balle); 
    
        system("cls");
        affichage(arene);
        Sleep(80);
    }
}
