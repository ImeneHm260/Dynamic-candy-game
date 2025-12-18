#ifndef JEU_H_INCLUDED
#define JEU_H_INCLUDED

#include "joueur.h"
#include "distributeur.h"
#include "combinaison.h"
#include "score.h"
#include "bonbon.h"


struct Jeu {
    int nbTours;
    int toursEffectues;
    int mode;
    l_joueur joueurs;
    l_distributeur distributeurs;
    l_combinaison combinaisons;
    l_Score scores;
};

typedef struct Jeu Jeu;


typedef struct liste_jeu liste_jeu;

struct liste_jeu{
    Jeu jeu;
    liste_jeu* next;
};

typedef liste_jeu* l_jeu;


void initialiserJeu(Jeu *jeu);
void tirerBonbons(l_distributeur liste_d, Bonbon tirage[3], int *nb_tires);
int verifierCombinaison(Bonbon tirage[3], Combinaison comb);
int calculerPoints(Bonbon tirage[3], l_combinaison liste_c);
void lancerPartie(Jeu *jeu);
void afficherScores(Jeu jeu);
void afficherResultats(Jeu jeu);

#endif
