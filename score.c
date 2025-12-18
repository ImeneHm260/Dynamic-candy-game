#include "score.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

l_Score creerScore(Score s) {
    liste_Score* nouveau =malloc(sizeof(liste_Score)); //oajouter un element de type score donc om faut lui reserve case memo
    nouveau->sr=s;
    nouveau->next=NULL;
    return nouveau;
}

l_Score ajouterScore(l_Score l, Score s) {
    l_Score nouveau = creerScore(s);
    nouveau->next = l;
    return nouveau; // La nouvelle tête de liste
}

void afficherScore(l_Score l) {
    while(l != NULL) {
        printf("|| Joueur: %s | Score: %d | Date: %s\n", l->sr.pseudo, l->sr.valeur, l->sr.date);
        l = l->next;
    }
}
void trierScore(l_Score l) {//tri a bulles
    if (l == NULL) {
        return; // cas iste vide
    }
    int echange; //nbre de changement
    l_Score ptr1; //ppointeur sur l actuel
    l_Score lptr = NULL; //pointeur sur dernier element trie

    do {
        echange = 0;
        ptr1 = l;
        while (ptr1->next != lptr) {
            //comparaison des valeurs des scores
            if (ptr1->sr.valeur < ptr1->next->sr.valeur) {
                Score temp = ptr1->sr;// temp est la variable auxiliaire
                ptr1->sr = ptr1->next->sr;
                ptr1->next->sr = temp;
                echange = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1; //reduction de la zone de recherche le dernier est deja trie
    } while (echange==1); //conditon est que le nbre dechange est non nul

    printf("=======================================");
    printf("||Scores tries par ordre decroissant! ||\n");
    printf("=======================================");
}


l_Score supprimerScore(l_Score l,char pseudo[]) {
    l_Score courant=l;
    l_Score precedent=NULL;

    while (courant!=NULL && strcmp(courant->sr.pseudo,pseudo) !=0) {//parcoours tant que
        //on n'a pas trouve le pseudo et la liste n est pas termine
        precedent =courant;
        courant=courant->next; //on avance au suivant
    }

    if (courant==NULL) { //si pseudo n'est pas touve dans la lsite
        printf("=================================");
        printf("||Joueur %s non trouve.         ||\n", pseudo);
        printf("=================================");
        return l;//on envoie la liste telle qu elle est
    }

    if (precedent ==NULL) { //si on trouve le pseudo dans la tete de la liste
        l = courant->next;
    }
    else { // si pseudo dans le milieur
        precedent->next=courant->next;
    }

    free(courant); //elimination de la case

    printf("Score de %s est supprme avec succes !!\n", pseudo);
    return l;
}
