#include "jeu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
//fonction d'initialisation du jeu
void initialiserJeu(Jeu *jeu) {
    jeu->nbTours =10;
    jeu->toursEffectues =0;
    jeu->mode=1;
    jeu->joueurs =NULL;
    jeu->distributeurs =NULL;
    jeu->combinaisons =NULL;
    jeu->scores =NULL;
}

void tirerBonbons(l_distributeur liste_d, Bonbon tirage[3], int *nb_tires) {
    *nb_tires=0;
    l_distributeur tmp_d=liste_d;

    for (int i = 0; i < 3; i++) {
        if (!tmp_d || tmp_d->D.nb_bonbons_actuel == 0) {
            printf("Distributeur %d vide !\n", i);
            return;
        }

        l_bonbon b_tire=tmp_d->D.reserve;//on va prendre le premier bonbon du distributeur actuel
        tirage[i]=b_tire->b; //on copie les infos

        // On retire le bonbon de la liste (suppression en tête)
        tmp_d->D.reserve=b_tire->next;//suppression du bonbon en tete de la liste
        free(b_tire);

        tmp_d->D.nb_bonbons_actuel--;
        (*nb_tires)++;
        tmp_d = tmp_d->next; // On passe au distributeur suivant
    }
}
int verifierCombinaison(Bonbon tirage[3], Combinaison comb) {
    int trouve[3] = {0,0,0};
    for (int i=0;i<3;i++) {
        for (int j=0;j<3;j++) {
            if (!trouve[j] && strcmp(tirage[j].couleur, comb.couleurs[i]) == 0) {
                trouve[j]= 1;
                break;
            }
        }
    }
    return (trouve[0] &&trouve[1] &&trouve[2]);
}

int calculerPoints(Bonbon tirage[3], l_combinaison liste_c) {
    l_combinaison courant = liste_c;

    while (courant !=NULL) {
        if (verifierCombinaison(tirage,courant->c)) {
            return courant->c.points;
        }
        courant=courant->next;
    }
    return 0; //aucune combinaison trouvee
}

void lancerPartie(Jeu *jeu) {
    if (jeu->joueurs == NULL) {
        printf("Aucun joueur! Il faut creer un joueur avant .\n");
        return;
    }

    printf("\n======== DEBUT DE LA PARTIE =========\n");
    printf("Joueur: %s\n", jeu->joueurs->j.pseudo);
    printf("Nombre de tours: %d\n", jeu->nbTours);

    int scorePartie = 0;

    for (int tour = 1; tour <= jeu->nbTours; tour++) {
        printf("\n--- Tour %d/%d ---\n", tour, jeu->nbTours);
        if (jeu->combinaisons == NULL) {
            printf("Aucune combinaison definie! Impossible de jouer.\n");
            return;
        }

         l_distributeur tmp_d = jeu->distributeurs;
        while(tmp_d != NULL) {
            if (tmp_d->D.nb_bonbons_actuel == 0) {
                printf("Il y a un distributeur vide !\n");
                break;
            }
            tmp_d = tmp_d->next;
        }

        printf("Tirage des bonbons se charge \n");
        Bonbon tirage[3];
        int nb_tires = 0;

        tirerBonbons(jeu->distributeurs, tirage, &nb_tires);

        if (nb_tires == 3) {
            printf("Vous avez tire:\n");
            for (int i = 0; i < 3; i++) {
                printf("||%d) ", i + 1);
                afficherBonbon(tirage[i]);
            }
            int points = calculerPoints(tirage, jeu->combinaisons);
            printf("Points de ce tour: %d\n", points);
            scorePartie += points;
            printf("Score total: %d\n", scorePartie);
        } else {
            printf("Erreur lors du tirage!\n");
            break;
        }

        jeu->toursEffectues++;
    }

    printf("\n========= Partie Finie ===========\n");
    printf("Score final: %d points\n", scorePartie);

    jeu->joueurs->j.scoreTotal=scorePartie;// mise a jour du score du joueur actuel en tete de la liste
    //enregistrement de score
    Score s;
    strcpy(s.pseudo,jeu->joueurs->j.pseudo);
    s.valeur = scorePartie;
    strcpy(s.date, "18/12/2025");

    jeu->scores = ajouterScore(jeu->scores, s);
}


void afficherScores(Jeu jeu) {
    printf("\n=== SCORES ACTUELS ===\n");

    if (jeu.joueurs == NULL) {
        printf("Aucun joueur!\n");
        return;
    }
    l_joueur tmp = jeu.joueurs;
    while (tmp != NULL) {
        afficherJoueur(tmp->j);
        tmp = tmp->next;
    }
}

void afficherResultats(Jeu jeu) {
    printf("====== RESULTATS ======\n");
    afficherScores(jeu);

    if (jeu.scores != NULL) {
        printf("\n===== HISTORIQUE DES SCORES ======\n");
        afficherScore(jeu.scores);
    }
}
