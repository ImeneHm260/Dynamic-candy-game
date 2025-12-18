#ifndef COMBINAISON_H_INCLUDED
#define COMBINAISON_H_INCLUDED

/**********l_combinaison**************/
typedef struct {
    int id;
    char couleurs[3][20];
    int points;
}Combinaison ;

typedef struct liste_combinaison liste_combinaison ;

struct liste_combinaison{
    Combinaison c;
    liste_combinaison* next ;
};

typedef liste_combinaison* l_combinaison ;

/**************LES FONCTIONS************/
l_combinaison creeCombinaison();
void afficherCombinaison(Combinaison c);
void parcourir_combinaison (l_combinaison l_c);
l_combinaison ajoutercombinaison(l_combinaison l_c, Combinaison c);
void modifierCombinaison(l_combinaison l_c, Combinaison c);
l_combinaison suppcomb(l_combinaison l_c);
l_combinaison supprimerCombinaison(l_combinaison l_c, Combinaison c);

#endif // COMBINAISON_H_INCLUDED


