#ifndef SCORE_H_INCLUDED
#define SCORE_H_INCLUDED

struct Score {
    char pseudo[30];
    int valeur;
    char date[20];
};
typedef struct Score Score;

typedef struct liste_Score liste_Score;

struct liste_Score{
    Score sr;
    liste_Score* next;
};

typedef liste_Score* l_Score;

l_Score creerScore(Score s);
l_Score ajouterScore(l_Score l, Score s);
void afficherScore(l_Score l);
void trierScore(l_Score l);
l_Score supprimerScore(l_Score l,char pseudo[]);


#endif // SCORE_H_INCLUDED
