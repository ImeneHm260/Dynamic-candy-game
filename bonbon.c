#include "bonbon.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/*********Creer une cellule bonbon*********/
l_bonbon creeBonbon(){
    liste_bonbon *new_bonbon=malloc(sizeof(liste_bonbon));

    Bonbon b;
    printf("Donner la COULEUR du bonbon: ");//saisie de la couleur
    scanf("%s",b.couleur);
    printf("Donner la VALEUR du bonbon: ");//saisie de la valeur
    scanf("%d",&b.valeur);

    if(!new_bonbon){
        fprintf(stderr,"ERREUR ALLOCATION MEMOIRE");
        exit(-1);
    }
    new_bonbon->b=b;
    new_bonbon->next=NULL;

    printf("NOUVEAU BONBON CREE AVEC SUCCES!\n");
    return new_bonbon;
}

/******Afficher et parcourir bonbon******/
void afficherBonbon(Bonbon b) {
    printf("Couleur: %s, Valeur: %d\n", b.couleur, b.valeur);
}

void parcourirbonbons (l_bonbon l_b){
    l_bonbon tmp = l_b;
    if(l_b==NULL) printf("La liste est vide\n");
    else{
        while(tmp!=NULL){
            afficherBonbon(tmp->b);
            tmp=tmp->next;
        }
    }
}

/********Ajouter debut bonbon********/
l_bonbon ajouterBonbon(l_bonbon l_b, Bonbon b){
    liste_bonbon* new_b = malloc(sizeof(struct liste_bonbon));

    if(!new_b){
        fprintf(stderr, "ECHEC ALLOCATION");
        exit(-1);
    }
    new_b->b=b;
    new_b->next=l_b;

    l_b=new_b;

    printf("BONBON AJOUTEE AVEC SUCCES!\n");
    return(l_b);
}

/********Liberer liste********/
l_bonbon liberer_liste(l_bonbon l_b){
    liste_bonbon *tmp;
    while (l_b != NULL)
    {
        tmp = l_b;
        l_b = l_b->next;
        free(tmp);
    }
    return(l_b);
}

/********Supprimer premier bonbon********/
l_bonbon suppbonbon(l_bonbon l_b){
    if(l_b!=NULL){
        liste_bonbon *tmp=l_b;
        l_b=l_b->next;
        free(tmp);
        tmp=NULL;
    }
    return l_b;
}

/********Supprimer bonbon********/
l_bonbon supprimerBonbon(l_bonbon l_b, Bonbon b)
{
    if (!l_b) {
        puts("Liste vide");
        return l_b;
    }

    if ((strcmp(l_b->b.couleur, b.couleur) == 0) && (l_b->b.valeur == b.valeur))
    {
        return suppbonbon(l_b);
    }

    liste_bonbon *precedante = l_b;
    liste_bonbon *courant = l_b->next;

    while (courant != NULL) {
        if ((strcmp(courant->b.couleur, b.couleur) == 0) && (courant->b.valeur == b.valeur))
        {
            precedante->next = courant->next;
            free(courant);
            return l_b;
        }
        precedante = courant;
        courant = courant->next;
    }

    puts("Bonbon non trouve");
    return l_b;
}


/********modifier bonbon********/
void modifierBonbon(l_bonbon l_b, Bonbon b)
{
    while (l_b != NULL) {
        if ((strcmp(l_b->b.couleur, b.couleur) == 0) && (l_b->b.valeur == b.valeur)){
            printf("Nouvelle couleur: ");
            scanf("%s", l_b->b.couleur);
            printf("Nouvelle valeur: ");
            scanf("%d", &l_b->b.valeur);
            printf("Bonbon modifie avec succes!\n");
            return;
        }
        l_b = l_b->next;
    }

    printf("Bonbon non trouve!\n");
}

l_bonbon ExtraireFichierb(l_bonbon l_b , const char *file)
{
    Bonbon b;
    FILE *fp = fopen(file, "r");

    if (fp == NULL) {
        fprintf(stderr, "Extraction: fichier %s inexistant\n", file);
    }
    else {
        puts("Fichier Bonbon ouvert avec succes. Debut de l'extraction des bonbons ...");

        while (fscanf(fp, "%19s %d", b.couleur, &b.valeur) == 2) {
            l_b = ajouterBonbon(l_b, b);
        }

        if (!feof(fp)) {
            fprintf(stderr, "Attention : erreur de lecture dans le fichier %s\n", file);
        }

        else {
            puts("Extraction des bonbons terminee avec succes.");
        }

        if (fclose(fp) == EOF) {
            fprintf(stderr, "Erreur lors de la fermeture du fichier %s\n", file);
        }
    }

    return l_b;
}

void SauvegarderFichierb(l_bonbon l_b , const char *file)
{
    FILE *fp = fopen(file, "w");

    if (fp == NULL) {
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier %s\n", file);
    }

    else {
        puts("Fichier Bonbon ouvert avec succes. Debut de la sauvegarde des bonbons ...");

        l_bonbon parc = l_b;

        while (parc != NULL) {
            if (fprintf(fp, "%19s %d\n",parc->b.couleur,parc->b.valeur)<0)
            {
                fprintf(stderr, "Erreur d'ecriture dans le fichier %s\n", file);
                break;
            }
            parc = parc->next;
        }

        puts("Sauvegarde des bonbons terminee.");
        if (fclose(fp) == EOF) {
            fprintf(stderr, "Erreur lors de la fermeture du fichier %s\n", file);
        }
        else {
            puts("Fichier ferme correctement.");
        }
    }
}

