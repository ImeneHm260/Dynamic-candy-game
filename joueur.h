#ifndef JOUEUR_H_INCLUDED
#define JOUEUR_H_INCLUDED

struct Joueur {
    char pseudo[30];
    int scoreTotal;
};
typedef struct Joueur Joueur;

typedef struct liste_joueur liste_joueur;

struct liste_joueur{
    Joueur j;
    liste_joueur* next;
};

typedef liste_joueur* l_joueur;


l_joueur creeJoueur(Joueur j);
void afficherJoueur(Joueur j);
void parcourirJoueurs(l_joueur l_j);
void modifierJoueur(Joueur *j);
l_joueur supprimerJoueur(l_joueur l_j, char pseudo[]);


#endif // JOUEUR_H_INCLUDED
