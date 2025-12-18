#include "distributeur.h"
#include <stdio.h>
#include <stdlib.h>


/********* Creer un distributeur *********/
l_distributeur creerDistributeur(l_distributeur l_d){
    liste_distributeur* new_d = malloc(sizeof(liste_distributeur));

    if (!new_d) {
        fprintf(stderr, "ERREUR ALLOCATION MEMOIRE\n");
        exit(-1);
    }

    printf("Donner l'identifiant du distributeur: ");
    scanf("%d", &new_d->D.id);

    new_d->D.reserve = NULL;          // liste vide
    new_d->D.nb_bonbons_actuel = 0;   // aucun bonbon
    new_d->next = l_d;               // insertion en tête

    printf("DISTRIBUTEUR CREE AVEC SUCCES\n");
    return new_d;
}

/********* Afficher un distributeur *********/
void afficherDistributeur(Distributeur d){
    printf("\n--- Distributeur %d ---\n", d.id);
    printf("Nombre de bonbons: %d\n", d.nb_bonbons_actuel);
    parcourirbonbons(d.reserve);
}

/********* Parcourir les distributeurs *********/
void parcourirDistributeurs(l_distributeur l_d){
    if (!l_d){
        printf("aucun distributeur\n");
        return;
    }
    while (l_d){
        afficherDistributeur(l_d->D);
        l_d=l_d->next;

    }
}

/********* Ajouter un distributeur *********/
l_distributeur ajouterDistributeur(l_distributeur l_d, Distributeur d)
{
    liste_distributeur* new_d = malloc(sizeof(liste_distributeur));

    if (!new_d) {
        fprintf(stderr, "ERREUR ALLOCATION MEMOIRE\n");
        exit(-1);
    }

    new_d->D = d;
    new_d->next = l_d;

    printf("Distributeur ajoute!\n");
    return new_d;
}

/********* Supprimer un distributeur *********/
l_distributeur supprimerDistributeur(l_distributeur l_d, int id)
{
    if (!l_d) {
        printf("Liste vide\n");
        return l_d;
    }

    if (l_d->D.id == id) {
        l_distributeur tmp = l_d;
        l_d = l_d->next;
        liberer_liste(tmp->D.reserve);
        free(tmp);
        printf("Distributeur supprime!\n");
        return l_d;
    }

    l_distributeur prec = l_d;
    l_distributeur cur = l_d->next;

    while (cur) {
        if (cur->D.id == id) {
            prec->next = cur->next;
            liberer_liste(cur->D.reserve);
            free(cur);
            printf("Distributeur supprime!\n");
            return l_d;
        }
        prec = cur;
        cur = cur->next;
    }

    printf("Distributeur non trouve!\n");
    return l_d;
}

/********* Liberer tous les distributeurs *********/
l_distributeur libererDistributeurs(l_distributeur l_d)
{
    l_distributeur tmp;
    while (l_d) {
        tmp = l_d;
        l_d = l_d->next;
        liberer_liste(tmp->D.reserve);
        free(tmp);
    }
    return NULL;
}

/********* Ajouter un bonbon à un distributeur *********/
void ajouterBonbonDistributeur(l_distributeur l_d, int id)
{
    while (l_d) {
        if (l_d->D.id == id) {
            l_bonbon b = creeBonbon();
            b->next = l_d->D.reserve;
            l_d->D.reserve = b;
            l_d->D.nb_bonbons_actuel++;
            return;
        }
        l_d = l_d->next;
    }
    printf("Distributeur non trouve!\n");
}

/********* Retirer un bonbon d’un distributeur *********/
void retirerBonbonDistributeur(l_distributeur l_d, int id)
{
    l_distributeur courant = l_d;

    while (courant != NULL) {
        if (courant->D.id == id) {
            if (courant->D.reserve != NULL) {

                courant->D.reserve = suppbonbon(courant->D.reserve);
                courant->D.nb_bonbons_actuel--;

                printf("Bonbon retire du distributeur %d.\n", id);
                return;
            }
        }
        courant = courant->next;
    }
    printf("Distributeur %d non trouve!\n", id);
}




