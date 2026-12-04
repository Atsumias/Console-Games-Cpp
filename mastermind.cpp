#include <iostream>
#include <ctime>
#include <cstdlib>
#include "mastermind.h"

 
//constantes

const int taille_min=2;
const int taille_max=6;
const int valeur_min=3;
const int valeur_max=8;
const int essai_max=10;

//debut des sous programmes

void Vider_saisie(){
    std::cin.clear();
    std::cin.ignore(1000, '\n');
}

void Taille_jeu(int & taille, int min, int max){
    do {
    std::cout<<"Taille du jeu ? (entre 2 et 6)"<<std::endl;
    std::cin>>taille;
        if(std::cin.fail()){
            Vider_saisie();
            taille=0;
        }
    } while(taille<min || taille>max);
} 

void Nombre_couleurs(int & valeurs, int v_min, int v_max){
    do {

    std::cout<<"Nombre de valeurs ? (entre 3 et 8)"<<std::endl;
    std::cin>>valeurs;
        if(std::cin.fail()){
            Vider_saisie();
            valeurs=0;

        }
    } while(valeurs<v_min || valeurs>v_max);
} 
    
void Generation_mastermind(int tab[], int taille, int min, int max)
{
    for(int i=0; i<taille; i++){
            tab[i]=std::rand() % (max-min+1) + min; 
        }  
}

void Proposition_joueur(int rep_tab[], int taille, int valeurs){
    for(int i=0; i<taille; i++){
        do {
		std::cin>> rep_tab[i];
        if(std::cin.fail()){
            Vider_saisie();
            rep_tab[i]=0;
        }

		if(rep_tab[i]<1 || rep_tab[i]>valeurs){
		    std::cout<<"Saisissez une valeur entre 1 et "<<valeurs<<" !"<<std::endl;
		}
        } while(rep_tab[i]<1 || rep_tab[i]>valeurs);
        
	}
    std::cout<<std::endl;
    } 
    
int Bien_places(int tab[], int rep_tab[], int taille){
    int compteur = 0;
    for (int i=0;i<taille;i++){
        if(tab[i] == rep_tab[i]){
        compteur++;
        }
    }
    return compteur;
}

int Mal_places(int tab[], int rep_tab[], int taille){
    int compteur=0;
    int utilise_secret[taille_max]={0};
    int utilise_rep[taille_max]={0};
    for (int i=0;i<taille;i++){
        if(tab[i] == rep_tab[i]){
            utilise_secret[i]=1;
            utilise_rep[i]=1;
        }
    }

    for(int i=0;i<taille;i++){
        if(utilise_rep[i] == 0){
            for(int j=0;j<taille;j++){
                if (utilise_secret[j] == 0 && tab[j] == rep_tab[i]){
                    utilise_secret[j]=1;
                    compteur++;
                    break;
                }
            }
        }
    }
    return compteur;
}

int Mauvaise_couleur(int taille, int bien, int mal){
    return taille-bien-mal;
}

void Affichage_resultat(int bien, int mal, int mauvais){
    std::cout<<"Nombre de chiffres bien places : "<<bien<<std::endl;
    std::cout<<"Nombre de chiffres mal places : "<<mal<<std::endl;
    std::cout<<"Nombre de mauvaises couleurs : "<<mauvais<<std::endl;
}

void Affichage_secret(int tab[], int taille){
    for(int j=0; j<taille; j++)
    {
        std::cout<<"["<<tab[j]<<"]";
    }
    std::cout<<std::endl;
}

//fin sous programmes

void jeuMastermind()
{
    std::srand(std::time(0));

    int taille=0, min=taille_min, max=taille_max, valeurs=0, v_min=valeur_min, v_max=valeur_max;
    char reponse;

    std::cout<<"Bienvenue dans le Mastermind !"<<std::endl;
    do{
        Taille_jeu(taille,min,max);
        int tab[taille_max], rep_tab[taille_max];
        Nombre_couleurs(valeurs,v_min,v_max);
        Generation_mastermind(tab,taille,1,valeurs);

        int essai=0;
        bool gagne=false;
        std::cout<<"Veuillez saisir "<<taille<<" valeurs, comprises entre 1 et "<<valeurs<<" a noter, que la reponse doit etre sous la forme 1 2 3, et non 123."<<std::endl;
        while(essai<essai_max && !gagne){
            essai++;
            std::cout<<"Essais restants : "<<essai_max-essai<<std::endl;
            Proposition_joueur(rep_tab,taille,valeurs);
    
            int bien = Bien_places(tab,rep_tab,taille);
            int mal = Mal_places(tab,rep_tab,taille);
            int mauvais = Mauvaise_couleur(taille,bien,mal);
    
            Affichage_resultat(bien,mal,mauvais);
            if(bien==taille){
            gagne=true;
            }
        }
        if(gagne){
            std::cout<<"Felicitations, vous avez gagne en "<<essai<<" essai(s) !"<<std::endl;
        }
        else{
            std::cout<<"Dommage, vous ferez mieux la prochaine fois !"<<std::endl;
            std::cout<<"Le code secret a trouver etait : "; 
            Affichage_secret(tab,taille);
        }
        std::cout<<"Souhaitez-vous rejouer ? (o/n)"<<std::endl;
        std::cin>>reponse;
        std::cin.ignore(1000,'\n');
    } while (reponse=='o' || reponse == 'O');
}