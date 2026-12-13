#ifndef PENDU_H
#define PENDU_H

#include "jeu.h"

/* Dimensions du dessin du pendu (7 lignes x 10 caracteres + '\0') */
#define HAUTEUR_PENDU       7
#define LARGEUR_PENDU       11
#define TAILLE_BUFFER_PENDU 128

/* Etat de chaque trait du pendu (0 = cache, 1 = visible) */
typedef struct {
    int corde;
    int tete;
    int tronc;
    int bras_gauche;
    int bras_droit;
    int jambe_gauche;
    int jambe_droite;
} EtatPendu;

/* --- Gestion des erreurs --- */

/* Remet le compteur d'erreurs a 0 */
void reinitialiser_erreurs(struct Partie *p);

/* Ajoute une erreur (sans depasser MAX_ERREURS) */
void ajouter_erreur(struct Partie *p);

/* Retire une erreur si possible (utile pour un bonus, reste >= 0) */
void retirer_erreur(struct Partie *p);

/* --- Informations sur l'avancement --- */

/* Retourne le nombre d'erreurs actuel */
int obtenir_nb_erreurs(const struct Partie *p);

/* Retourne le nombre d'essais restants avant la defaite */
int obtenir_essais_restants(const struct Partie *p);

/* Retourne le pourcentage de danger (de 0 a 100) */
int obtenir_pourcentage_danger(const struct Partie *p);

/* Retourne 1 si le joueur a perdu (erreurs >= MAX_ERREURS), 0 sinon */
int est_perdu(const struct Partie *p);

/* Retourne le nom du dernier trait ajoute (ex: "La tete") */
const char *obtenir_nom_dernier_trait(const struct Partie *p);

/* --- Construction des donnees du pendu (pour l'interface) --- */

/* Remplit la structure EtatPendu (1 trait actif par erreur) -> pour interface graphique */
void calculer_etat_pendu(const struct Partie *p, EtatPendu *etat);


#endif /* PENDU_H */