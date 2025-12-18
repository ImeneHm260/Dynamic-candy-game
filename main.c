#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "jeu.h"
#include "score.h"
#include "joueur.h"
#include "bonbon.h"
#include "combinaison.h"
#include "distributeur.h"


// --- FONCTIONS DE PARAMETRAGE ---

void parametrerMachine(int *nb_dis, int *max_bonbon) {
    printf("\n||    ==== PARAMETRER MACHINE =====  ||\n");
    printf("||   nombre de distributeurs initial: ");
    scanf("%d", nb_dis);
    printf("||  nbre maximale de bonbons pour un distributeur: ");
    scanf("%d", max_bonbon);
}

int choix_possible(int choix) {
    return (choix > 0 && choix <= 6);
}

void parametrerDistributeur(Jeu *jeu) {
    int choix2;
    int idd;

    while(1) {
        printf("\n======= PARAMETRER DISTRIBUTEUR ========== \n");
        printf("||      1. Ajouter distributeur          ||\n");
        printf("||      2. Supprimer distributeur        ||\n");
        printf("||      3. Ajouter bonbon a un distributeur||\n");
        printf("||      4. Retirer bonbon d'un distributeur||\n");
        printf("||      5. Afficher distributeurs        ||\n");
        printf("||                6. Retour              ||\n");
        printf("========================================== \n");
        printf("Votre choix: ");
        scanf("%d", &choix2);

        if(!choix_possible(choix2)) {
            printf("Choix invalide!\n");
            continue;
        }

        switch(choix2) {
            case 1:
                // l_distributeur creerDistributeur(l_distributeur l_d)
                jeu->distributeurs = creerDistributeur(jeu->distributeurs);
                break;
            case 2:
                printf("ID du distributeur a supprimer: ");
                scanf("%d", &idd);
                // l_distributeur supprimerDistributeur(l_distributeur l_d, int id)
                jeu->distributeurs = supprimerDistributeur(jeu->distributeurs, idd);
                break;
            case 3:
                printf("Donnez l'id du distributeur: ");
                scanf("%d", &idd);
                // void ajouterBonbonDistributeur(l_distributeur l_d, int id)
                ajouterBonbonDistributeur(jeu->distributeurs, idd);
                break;
            case 4:
                printf("Donnez l'id du distributeur: ");
                scanf("%d", &idd);
                // void retirerBonbonDistributeur(l_distributeur l_d, int id)
                retirerBonbonDistributeur(jeu->distributeurs, idd);
                break;
            case 5:
                // void parcourirDistributeurs(l_distributeur l_d)
                parcourirDistributeurs(jeu->distributeurs);
                break;
            case 6:
                return;
        }
    }
}

void parametrerCombinaison(Jeu *jeu) {
    int choix3;
    int id_c;

    while(1) {
        printf("\n==== PARAMETRER COMBINAISON ===== \n");
        printf("||  1. Ajouter combinaison        ||\n");
        printf("||  2. Supprimer combinaison      || \n");
        printf("||  3. Modifier combinaison       ||\n");
        printf("||  4. Afficher combinaisons      ||\n");
        printf("||  5. Retour                     ||\n");
        printf("==================================== \n");
        printf("Votre choix: ");
        scanf("%d", &choix3);

        switch(choix3) {
            case 1: {
                // l_combinaison creeCombinaison()
                l_combinaison temp = creeCombinaison();
                // l_combinaison ajouterCombinaison(l_combinaison l_c, Combinaison c)
                jeu->combinaisons = ajoutercombinaison(jeu->combinaisons, temp->c);
                free(temp); // Libération du maillon temporaire de saisie
                break;
            }
            case 2: {
                Combinaison c_search;
                printf("ID de la combinaison a supprimer: ");
                scanf("%d", &c_search.id);
                // l_combinaison supprimerCombinaison(l_combinaison l_c, Combinaison c)
                jeu->combinaisons = supprimerCombinaison(jeu->combinaisons, c_search);
                break;
            }
            case 3: {
                Combinaison c_mod;
                printf("ID de la combinaison a modifier: ");
                scanf("%d", &c_mod.id);
                // void modifierCombinaison(l_combinaison l_c, Combinaison c)
                modifierCombinaison(jeu->combinaisons, c_mod);
                break;
            }
            case 4:
                // void parcourir_combinaison(l_combinaison l_c)
                parcourir_combinaison(jeu->combinaisons);
                break;
            case 5:
                return;
        }
    }
}

int main() {
    srand(time(NULL));
    Jeu jeu;
    initialiserJeu(&jeu);

    int nb_dis_config = 0;
    int max_bonbon_config = 100;
    int choix;

    while(1) {
        printf("\n================ MACHINE A BONBONS ================\n");
        printf("||1. Jouer une partie automatique vs l'ordinateur  || \n");
        printf("||2.            Jouer une partie                   || \n");
        printf("||3.            Parametrer le jeu                  ||\n");
        printf("||4.            Voir les scores                    ||\n");
        printf("||5.             Quitter le jeu                    ||\n");
        printf("===================================================== \n");
        printf("Votre choix: ");
        scanf("%d", &choix);

        if (choix == 5) break;

        switch(choix) {
            case 1: {
                Joueur h = {"Humain", 0};
                jeu.joueurs = creeJoueur(h);
                lancerPartie(&jeu);
                break;
            }
            case 2: {
                if(jeu.combinaisons == NULL || jeu.distributeurs == NULL) {
                    printf("\nErreur : Configurez d'abord les distributeurs et combinaisons !\n");
                    break;
                }
                int n;
                printf("\nCombien de joueurs ? ");
                scanf("%d", &n);
                for(int i = 0; i < n; i++) {
                    Joueur j;
                    printf("Pseudo Joueur %d : ", i + 1);
                    scanf("%s", j.pseudo);
                    j.scoreTotal = 0;
                    jeu.joueurs = creeJoueur(j);
                    lancerPartie(&jeu);
                }
                break;
            }
            case 3: {
                int choix_p;
                printf("\n1. Machine | 2. Distributeurs | 3. Combinaisons | 4. Retour\nChoix : ");
                scanf("%d", &choix_p);
                if(choix_p == 1) parametrerMachine(&nb_dis_config, &max_bonbon_config);
                else if(choix_p == 2) parametrerDistributeur(&jeu);
                else if(choix_p == 3) parametrerCombinaison(&jeu);
                break;
            }
            case 4:
                if(jeu.scores == NULL) {
                    printf("\nAucun score enregistre !\n");
                } else {
                    trierScore(jeu.scores);
                    afficherScore(jeu.scores);
                }
                break;
        }
    }
    return 0;
}

