








#include <stdio.h>
#include <string.h>
#include "jeu.h"
#define FICHIER_MOTS "mots.txt"

void interface()
{
    printf("Bienvenue dans le jeu du PENDU\n"); /*<-mehdi fait un salam a tt le monde 
    en mode tu presente le jeu, puis tu fais un switch case selon le numero que tape 
    le client dans un scanf pour le diriger vers une option du menu soit presentation 
    des regles soit credits de nous etc etc*/
}


int est_lettre(char c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
} 

int migration_mots(char mots[][LONGEUR_MAX])
{
    FILE *f = fopen(FICHIER_MOTS, "r");
    if (f == 0)
    {
        printf("Impossible d'ouvrir le fichier mots");
        return 0;
    }

    int nb = 0;
    char ligne[LONGEUR_MAX];

    while (fgets(ligne, LONGEUR_MAX, f) != 0)
    {
        if (nb == NB_MOTS_MAX)
        {
            break;
        }

        if (ligne[strlen(ligne) - 1] == '\n')
        {
            ligne[strlen(ligne) - 1] = '\0';
        }

        if (strlen(ligne) > 0)
        {
            strcpy(mots[nb], ligne);
            nb++;
        }
    }
    fclose(f);
    return nb;
}


int jouer_lettre(struct Partie *p, char c)
{
    int i;
    int num = c - 'A';
    int present = 0;

    /* lettre deja jouee ? */
    if (p->lettres[num] == 1)
    {
        return -1;
    }

    /* on note que la lettre est jouee */
    p->lettres[num] = 1;

    /* on cherche la lettre dans le mot */
    for (i = 0; p->mot[i] != '\0'; i++)
    {
        if (p->mot[i] == c)
        {
            p->trouve[i] = c;
            present = 1;
        }
    }

    /* si la lettre n'est pas dans le mot : une erreur de plus */
    if (present == 0)
    {
        p->erreurs = p->erreurs + 1;
    }

    return present;
}



/* 1 si toutes les lettres sont trouvees */
int est_gagne(struct Partie *p)
{
    for (int i = 0; p->trouve[i] != '\0'; i++) {
        if (p->trouve[i] == '_')
            return 0;
    }
    return 1;
}


void init_partie(struct Partie *p, char *mot)
{
    int i;
    int n = strlen(mot);

    strcpy(p->mot, mot);

    for (i = 0; i < n; i++)
    {
        p->trouve[i] = '_';
    }
    p->trouve[i] = '\0';

    for (i = 0; i < 26; i++)
    {
        p->lettres[i] = 0;
    }

    p->erreurs = 0;
}

void afficher_partie(struct Partie *p)
{
    printf("Mot : ");
    for (int i = 0; p->trouve[i] != '\0'; i++)
        printf("%c ", p->trouve[i]);
    printf("\n");

    printf("Lettres jouees :");
    for (int i = 0; i < 26; i++) {
        if (p->lettres[i] == 1)
            printf(" %c", 'A' + i);
    }
    printf("\n");

    printf("Erreurs : %d/%d\n", p->erreurs, MAX_ERREURS);
}