#ifndef BONBON_H_INCLUDED
#define BONBON_H_INCLUDED

/**********l_bonbon**************/
typedef struct {
    char couleur[20];
    int valeur;
}Bonbon;

typedef struct liste_bonbon liste_bonbon;

struct liste_bonbon{
    Bonbon b;
    liste_bonbon* next;
};

typedef liste_bonbon* l_bonbon;


/**************LES FONCTIONS************/
l_bonbon creeBonbon();
void afficherBonbon(Bonbon b);
void parcourirbonbons (l_bonbon l_b);
l_bonbon ajouterBonbon(l_bonbon l_b, Bonbon b);
l_bonbon liberer_liste(l_bonbon l_b);
l_bonbon suppbonbon(l_bonbon l_b);
l_bonbon supprimerBonbon(l_bonbon l_b, Bonbon b);
void modifierBonbon(l_bonbon l_b, Bonbon b);
l_bonbon ExtraireFichierb(l_bonbon l_b , const char *file);
void SauvegarderFichierb(l_bonbon l_b , const char *file);

#endif // BONBON_H_INCLUDED



