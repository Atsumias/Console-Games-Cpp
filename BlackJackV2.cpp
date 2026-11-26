#include <iostream>
#include <string>
#include <cstdlib> 
#include <ctime>
#include "BlackJackV2.h"

struct carte{
    int numero;                                                         //Numéro des cartes allant de 1 à 13
    int valeur;                                                         //Valeur des cartes allant de 1 à 11
    std::string couleur;                                                //Couleur des cartes ( trèfle, carreau, coeur, pique )
};

void gameOver(){                                                        //Ecran de defaite
    std::cout << R"(
             ______                    _____                   
            / _____)                  / ___ \.                  
           | /  ___  ____ ____   ____| |   | |_   _ ____  ____ 
           | | (___)/ _  |    \ / _  ) |   | | | | / _  )/ ___)
           | \____/( ( | | | | ( (/ /| |___| |\ V ( (/ /| |    
            \_____/ \_||_|_|_|_|\____)\_____/  \_/ \____)_|                                         
    )";
    std::cin.get();     
}

void victoire(){                                                          //Ecran de victoire
     std::cout << R"(
           _    _ _                 _            
          | |  | (_)      _        (_)           
          | |  | |_  ____| |_  ___  _  ____ ____ 
           \ \/ /| |/ ___)  _)/ _ \| |/ ___) _  )
            \  / | ( (___| |_| |_| | | |  ( (/ / 
             \/  |_|\____)\___)___/|_|_|   \____)
                                                                                                  
    )";
    std::cin.get(); 
}

void jeu2carte(carte jeu[]){                                            //Création d'un jeu de carte ( 52 cartes )
    std::string couleurs[4]={"trefle", "carreau", "coeur", "pique"};    //Différente couleur
    for(int i=0; i<13;++i){                                             //Double bloucle for, pour ecrire et attribuer la valeur 
        for(int j=0;j<4;++j){                                           //et le numero des cartes
            jeu[i*4+j].numero=i+1;
            jeu[i*4+j].couleur=couleurs[j];
            if(jeu[i*4+j].numero<10 && jeu[i*4+j].numero>1){
                jeu[i*4+j].valeur=jeu[i*4+j].numero;
            }
            else if(jeu[i*4+j].numero==1){
                jeu[i*4+j].valeur=11;    
            }
            else{
                jeu[i*4+j].valeur=10;
            }
        }
    }
}

void tirer1carte(carte joueur[], carte jeu[], int & somme_j,int & nb_carte_j){                              //Tirer une carte pour le joueur
    int aleatoire = rand() % 52;
    joueur[nb_carte_j].numero=jeu[aleatoire].numero;
    joueur[nb_carte_j].valeur=jeu[aleatoire].valeur;
    joueur[nb_carte_j].couleur=jeu[aleatoire].couleur;
    std::cout << joueur[nb_carte_j].numero << " - " << joueur[nb_carte_j].couleur << " - " << joueur[nb_carte_j].valeur<<std::endl;
    somme_j=somme_j+joueur[nb_carte_j].valeur;
    nb_carte_j++;  
}

void tirer1cartecroupier(carte croupier[], carte jeu[], int & somme_c,int & nb_carte_c){                    //Tirer une carte pour le croupier
    int aleatoire = rand() % 52;
    croupier[nb_carte_c].numero=jeu[aleatoire].numero;
    croupier[nb_carte_c].valeur=jeu[aleatoire].valeur;
    croupier[nb_carte_c].couleur=jeu[aleatoire].couleur;
    somme_c=somme_c+croupier[nb_carte_c].valeur;
    nb_carte_c++; 
}

void bust(carte joueur[], carte croupier[], carte jeu[],int & somme_j,int & somme_c, int nb_carte_j, int nb_carte_c,bool & joueurBust,bool choix,bool & croupierBust){  //Regle de l'AS + Bust
    if(somme_j>21){
        for(int i=0;i<nb_carte_j && somme_j>21;++i){
            if(joueur[i].numero==1 && joueur[i].valeur==11){
                joueur[i].valeur=1;
                somme_j=somme_j-10;
                bust(joueur,croupier,jeu,somme_j,somme_c,nb_carte_j,nb_carte_c,joueurBust,choix,croupierBust);
            }
        }
        
        joueurBust = (somme_j>21);
        
    }
    if(somme_c>21){
        for(int i=0;i<nb_carte_c && somme_c>21;++i){
            if(croupier[i].numero==1 && croupier[i].valeur==11){
                croupier[i].valeur=1;
                somme_c=somme_c-10;
                bust(joueur,croupier,jeu,somme_j,somme_c,nb_carte_j,nb_carte_c,joueurBust,choix,croupierBust);
            }
        }
        
        croupierBust = (somme_c>21);
        
    }
}

void envie2piocher(carte joueur[],carte croupier[],carte jeu[],int & somme_j,int & somme_c,int & nb_carte_j,int nb_carte_c,bool & choix, bool & joueurBust,bool croupierBust){                     //Demande au joueur si il veut piocher une carte
    std::cout<<"Voulez vous piochez une carte ?"<<std::endl;
    std::cin>>choix;
    if(choix==true && joueurBust==0){
        tirer1carte(joueur,jeu,somme_j,nb_carte_j);
        bust(joueur, croupier, jeu, somme_j, somme_c, nb_carte_j, nb_carte_c,joueurBust,choix,croupierBust);
        if(joueurBust==0){
            envie2piocher(joueur,croupier,jeu,somme_j,somme_c,nb_carte_j,nb_carte_c,choix,joueurBust,croupierBust);
        }
    }
    bust(joueur, croupier, jeu, somme_j, somme_c, nb_carte_j, nb_carte_c,joueurBust,choix,croupierBust);
}

void quiaGagne(int somme_j, int somme_c, bool joueurBust,bool croupierBust){
    if(joueurBust==1){
        gameOver();
        std::cout<<"Votre somme :"<<somme_j<<std::endl;
        std::cout<<"Somme du croupier :"<<somme_c<<std::endl;
    }
    else if(croupierBust==1){
        victoire();
        std::cout<<"Votre somme :"<<somme_j<<std::endl;
        std::cout<<"Somme du croupier :"<<somme_c<<std::endl;
    }
    else if(somme_j>somme_c){
        victoire();
        std::cout<<"Votre somme :"<<somme_j<<std::endl;
        std::cout<<"Somme du croupier :"<<somme_c<<std::endl;
    }
    else if(somme_c==somme_j){
        std::cout<<"Match Nul"<<std::endl;
        std::cout<<"Somme du croupier :"<<somme_c<<std::endl;
    }
    else{
        gameOver();
        std::cout<<"Votre somme :"<<somme_j<<std::endl;
        std::cout<<"Somme du croupier :"<<somme_c<<std::endl; 
    }
}

void croupierpioche(carte joueur[],carte croupier[], carte jeu[],int & somme_j, int & somme_c,int & nb_carte_j, int & nb_carte_c,bool joueurBust,bool choix,bool & croupierBust){                    //Le croupier pioche une carte
    while(somme_c<17){
        tirer1cartecroupier(croupier,jeu,somme_c,nb_carte_c);
        std::cout<<"Carte du croupier : "<<croupier[nb_carte_c-1].numero<<" - "<<croupier[nb_carte_c-1].couleur<<" - "<<croupier[nb_carte_c-1].valeur<<std::endl;
        bust(joueur,croupier,jeu,somme_j,somme_c,nb_carte_j,nb_carte_c,joueurBust,choix,croupierBust);
    }
}
void menu(){
    std::cout << R"(
     ______  _             _       _____           _     
    (____  \| |           | |     (_____)         | |    
     ____)  ) | ____  ____| |  _     _  ____  ____| |  _ 
    |  __  (| |/ _  |/ ___) | / )   | |/ _  |/ ___) | / )
    | |__)  ) ( ( | ( (___| |< ( ___| ( ( | ( (___| |< ( 
    |______/|_|\_||_|\____)_| \_|____/ \_||_|\____)_| \_)

    )"; 
    std::cout<<"Press ENTER to play"<<std::endl;
    std::cin.get();
}

void joueurBlackJack(int somme_j,bool & blackJack){
    if(somme_j==21){
        blackJack=1;
    }
}

void jeuBlackJack() {
    srand(time(nullptr));           //Initialiser les cartes tiré au hasard

    carte jeu[52];                  //Création d'un tableau de 52 cases
    carte joueur[10];               //Création d'un tableau pour les cartes tirés par le joueur
    carte croupier[10];             //Création d'un tableau pour les cartes tirés par le croupier
    
    int point=100;                  //Point disponible pour le joueur 
    int somme_j=0;                  //Somme des cartes du joueur
    int somme_c=0;                  //Somme des cartes du croupier
    int nb_carte_j=0;               //Nombre de carte du joueur
    int nb_carte_c=0;               //Nombre de carte du croupier

    bool choix=true;                //Est ce qu'il veut rejouer ?
    bool joueurBust=0;              //Le joueur a t'il BUST ?
    bool croupierBust=0;
    bool blackJack=0;

    jeu2carte(jeu);
    menu();
    std::cout<<"Vos cartes :"<<std::endl;
    tirer1carte(joueur,jeu,somme_j,nb_carte_j);
    tirer1carte(joueur,jeu,somme_j,nb_carte_j);
    tirer1cartecroupier(croupier,jeu,somme_c,nb_carte_c);
    std::cout<<"Carte du croupier : "<<croupier[0].numero<<" - "<<croupier[0].couleur<<" - "<<croupier[0].valeur<<std::endl;
    tirer1cartecroupier(croupier,jeu,somme_c,nb_carte_c);
    joueurBlackJack(somme_j,blackJack);
    if(blackJack==1){
        victoire();
    }
    else{
        envie2piocher(joueur,croupier,jeu,somme_j,somme_c,nb_carte_j,nb_carte_c,choix,joueurBust,croupierBust);
        if(joueurBust==1){
            quiaGagne(somme_j, somme_c,joueurBust,croupierBust);    
        }
        else{
            std::cout<<"Carte du croupier : "<<croupier[0].numero<<" - "<<croupier[0].couleur<<" - "<<croupier[0].valeur<<std::endl;
            std::cout<<"Carte du croupier : "<<croupier[1].numero<<" - "<<croupier[1].couleur<<" - "<<croupier[1].valeur<<std::endl;
            croupierpioche(joueur,croupier,jeu,somme_j,somme_c,nb_carte_j,nb_carte_c,joueurBust,choix,croupierBust);
            quiaGagne(somme_j, somme_c,joueurBust,croupierBust);    
        }
    }
}