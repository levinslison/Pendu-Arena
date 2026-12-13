#include <stdlib.h>
#include <string.h>
#include "jeu.h"
#include "pendu.h"


void reinitialiser_erreurs(struct Partie *p)
{
    if (p == NULL) {
        return;
    }
    p->erreurs = 0;
}

void ajouter_erreur(struct Partie *p)
{
    if (p == NULL) {
        return;
    }

    if (p->erreurs < MAX_ERREURS) {
        p->erreurs++;
    }
}

void retirer_erreur(struct Partie *p)
{
    if (p == NULL) {
        return;
    }

    if (p->erreurs > 0) {
        p->erreurs--;
    }
}

int obtenir_nb_erreurs(const struct Partie *p)
{
    if (p == NULL) {
        return 0;
    }
    return p->erreurs;
}

int obtenir_essais_restants(const struct Partie *p)
{
    if (p == NULL) {
        return 0;
    }

    int restants = MAX_ERREURS - p->erreurs;
    return (restants > 0) ? restants : 0;
}

int obtenir_pourcentage_danger(const struct Partie *p)
{
    if (p == NULL || MAX_ERREURS <= 0) {
        return 0;
    }

    int erreurs = p->erreurs;
    if (erreurs < 0) {
        erreurs = 0;
    } else if (erreurs > MAX_ERREURS) {
        erreurs = MAX_ERREURS;
    }

    return (erreurs * 100) / MAX_ERREURS;
}

int est_perdu(const struct Partie *p)
{
    if (p == NULL) {
        return 0;
    }

    return (p->erreurs >= MAX_ERREURS);
}

const char *obtenir_nom_dernier_trait(const struct Partie *p)
{
    if (p == NULL) {
        return "Aucune erreur";
    }

    switch (p->erreurs) {
        case 0:  return "Aucune erreur";
        case 1:  return "La corde";
        case 2:  return "La tete";
        case 3:  return "Le tronc";
        case 4:  return "Le bras gauche";
        case 5:  return "Le bras droit";
        case 6:  return "La jambe gauche";
        default: return "La jambe droite";
    }
}

void calculer_etat_pendu(const struct Partie *p, EtatPendu *etat)
{
    if (etat == NULL) {
        return;
    }

    int nb_erreurs = (p != NULL) ? p->erreurs : 0;

    /* Chaque erreur active un trait supplementaire (de 1 a 7) */
    etat->corde        = (nb_erreurs >= 1) ? 1 : 0;
    etat->tete         = (nb_erreurs >= 2) ? 1 : 0;
    etat->tronc        = (nb_erreurs >= 3) ? 1 : 0;
    etat->bras_gauche  = (nb_erreurs >= 4) ? 1 : 0;
    etat->bras_droit   = (nb_erreurs >= 5) ? 1 : 0;
    etat->jambe_gauche = (nb_erreurs >= 6) ? 1 : 0;
    etat->jambe_droite = (nb_erreurs >= 7) ? 1 : 0;
}
