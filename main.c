#include <stdio.h>
#include <stdlib.h>


#include <time.h>
#include "jeu.c"


int main()
{
    interface();
    char mots[NB_MOTS_MAX][LONGEUR_MAX];
    struct Partie p;

    srand(time(0));

    int nb_mots = migration_mots(mots);
    if (nb_mots == 0) {
        printf("Aucun mot dans fichier texte");
        return 1;
    }
    int choix = rand() % nb_mots;
    init_partie(&p, mots[choix]);
    afficher_partie(&p);
    return 0;
}