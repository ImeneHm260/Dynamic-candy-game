#include "combinaison.h"
#include <stdio.h>
#include <stdlib.h>

static int compteurCombinaison = 1;

/*********Creer une cellule combinaison*********/
l_combinaison creeCombinaison() {
    liste_combinaison *new_c = malloc(sizeof(liste_combinaison));
    if(!new_c){
        fprintf(stderr,"ERREUR ALLOCATION MEMOIRE");
        exit(-1);
    }

    Combinaison c;
    c.id = compteurCombinaison++;  // assurant l'unicite de l'id
    printf("ID attribue automatiquement: %d\n", c.id);

    for (int i=0;i<3;i++) {
        printf("Couleur %d: ", i + 1);
        scanf("%19s", c.couleurs[i]);//limiter le nombre de caractères lus
    }
    printf("Points: ");
    scanf("%d", &c.points);

    new_c->c=c;
    new_c->next=NULL ;

    printf("COMBINAISON CREE AVEC SUCCES !\n");
    return new_c;
}

/***********Afficher et parcourir combinaison***********/
void afficherCombinaison(Combinaison c) {
    printf("Combinaison %d: %s - %s - %s \nPoints: %d\n",
           c.id, c.couleurs[0], c.couleurs[1], c.couleurs[2], c.points);
}

void parcourir_combinaison (l_combinaison l_c){
    l_combinaison tmp = l_c;
    if(l_c == NULL) {
        printf("La liste est vide\n");
        return;
    }
    else{
        while(tmp!=NULL){
            afficherCombinaison(tmp->c);
            tmp=tmp->next;
        }
    }
}

/********Ajouter combinaison au debut********/
l_combinaison ajoutercombinaison(l_combinaison l_c, Combinaison c){
    liste_combinaison* new_c = malloc(sizeof(struct liste_combinaison));

    if(!new_c){
        fprintf(stderr, "ECHEC ALLOCATION");
        exit(-1);
    }
    new_c->c=c;
    new_c->next=l_c;

    l_c=new_c;

    printf("COMBINAISON AJOUTEE AVEC SUCCES!\n");
    return(l_c);
}

/***********modifier combinaison***********/
void modifierCombinaison(l_combinaison l_c, Combinaison c) {
    while (l_c != NULL) {
        if (l_c->c.id == c.id){
            //saisie les nouveaux parametres
            printf("Modification de la combinaison %d\n", c.id);
            for (int i=0;i<3;i++) {
                    printf("Nouvelle couleur %d: ", i + 1);
                    scanf("%19s", l_c->c.couleurs[i]);
            }
            printf("Nouveaux points: ");
            scanf("%d", &l_c->c.points);
            printf("Combinaison modifiee avec succes !\n");
            return;
        }
        l_c = l_c->next;
    }
    printf("Combinaison non trouvee !\n");
}

/********Supprimer premier combinaison********/
l_combinaison suppcomb(l_combinaison l_c){
    if(l_c!=NULL){
        liste_combinaison *tmp=l_c;
        l_c=l_c->next;
        free(tmp);
        tmp=NULL;
    }
    return l_c;
}

/********Supprimer Combinaison********/
l_combinaison supprimerCombinaison(l_combinaison l_c, Combinaison c)
{
    if (!l_c) puts("Liste vide");
    else{
            if (l_c->c.id == c.id){
                l_c=suppcomb(l_c);
            }
            else{
                liste_combinaison *precedante = l_c;
                liste_combinaison *courant = l_c->next;

                while (courant != NULL) {
                        if (courant->c.id == c.id){
                            break;
                        }
                        else{
                                precedante = courant;
                                courant = courant->next;
                        }
                }
                if(courant!=NULL){
                    precedante->next=courant->next;
                    free(courant);
                    courant=NULL;
                    puts("Combinaison supprimee avec succes !");
                }
                else  {
                        puts("combinaison non trouve");
                }
            }
    }
    return l_c;
}
