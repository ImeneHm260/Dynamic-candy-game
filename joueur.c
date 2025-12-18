#include "joueur.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

l_joueur creeJoueur(Joueur j) {
    l_joueur nouveau_j = malloc(sizeof(struct liste_joueur)); //ajouter un element de type score donc om faut lui reserve case memo
    nouveau_j->j = j;
    nouveau_j->next = NULL;
    return nouveau_j;
}
void afficherJoueur(Joueur j) {
    printf("Pseudo: %s\nScore = %d\n", j.pseudo, j.scoreTotal);
}

void parcourirJoueurs(l_joueur l_j) {
    l_joueur tmp = l_j;
    if(l_j == NULL) {
        printf("\n=============================\n");
        printf("|| Aucun joueur dans la liste  ||\n");
        printf("\n=============================\n");
    }
    else {
        printf("\n==== Liste des Joueurs =====\n");
        while(tmp != NULL) {
            afficherJoueur(tmp->j);
            tmp = tmp->next;
        }
    }
}


void modifierJoueur(Joueur *j) {
    printf("Nouveau pseudo: ");
    scanf("%s", j->pseudo);
    printf("Nouveau score Total: ");
    scanf("%d", &j->scoreTotal);
    printf("Joueur modifie avec succes!\n");
}

l_joueur supprimerJoueur(l_joueur l_j, char pseudo[]) {
    if (l_j == NULL) {
        puts("Pas de joueurs dans la liste ...");
        return NULL;
    }
    struct liste_joueur *courant = l_j;
    struct liste_joueur *precedent = NULL;

    //recherche du joueur
    while (courant != NULL && strcmp(courant->j.pseudo, pseudo) != 0) {
        precedent = courant;
        courant = courant->next;
    }

        //cas ou le joueur est dans la liste
    if (courant != NULL) {
        if (precedent == NULL) { //le joueur se trouve au debut de a liste
            l_j = courant->next; //la tete devient 2eme dans liste
        }
        else {//milieu ou à la fin
            precedent->next = courant->next; //precdedent saute le courant
        }

        free(courant); //liberation de la case memoire courant
        printf("Joueur %s supprime avec succes!\n", pseudo);
    }
    else {
        printf("Joueur %s non trouve dans la liste...\n", pseudo);
    }
    return l_j;
}

