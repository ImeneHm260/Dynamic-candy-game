#ifndef DISTRIBUTEUR_H_INCLUDED
#define DISTRIBUTEUR_H_INCLUDED
#include "bonbon.h"

//****************l_distributeur****************//
typedef struct {
    int id;
    l_bonbon reserve;          // liste chaînée de bonbons
    int nb_bonbons_actuel;     // nombre actuel de bonbons
} Distributeur;

typedef struct liste_distributeur {
    Distributeur D;
    struct liste_distributeur* next;
} liste_distributeur;

typedef liste_distributeur* l_distributeur;


/********* FONCTIONS *********/
l_distributeur creerDistributeur(l_distributeur l_d);
void afficherDistributeur(Distributeur d);
void parcourirDistributeurs(l_distributeur l_d);
l_distributeur ajouterDistributeur(l_distributeur l_d, Distributeur d);
l_distributeur supprimerDistributeur(l_distributeur l_d, int id);
l_distributeur libererDistributeurs(l_distributeur l_d);
void ajouterBonbonDistributeur(l_distributeur l_d, int id);
void retirerBonbonDistributeur(l_distributeur l_d, int id);


#endif // DISTRIBUTEUR_H_INCLUDED





