#ifndef JEU_H
#define JEU_H

#define LONGEUR_MAX  32
#define NB_MOTS_MAX  200
#define MAX_ERREURS  7

struct Partie {
    char mot[LONGEUR_MAX];
    char trouve[LONGEUR_MAX];
    int  lettres[26];
    int  erreurs;
};

int est_lettre(char c);
int migration_mots(char mots[][LONGEUR_MAX]);
void init_partie(struct Partie *p, char *mot);
void afficher_partie(struct Partie *p);

#endif