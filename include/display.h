#ifndef DISPLAY_H
#define DISPLAY_H

/* Caractères, couleurs et fonctions d'affichage du jeu. */

#include "types.h"

#define AFF_VIDE ' '
#define AFF_CASSABLE '#'
#define AFF_FLECHE '>'
#define AFF_PIEGE 'X'
#define AFF_INVINCIBLE '+'
#define AFF_TEMPORAIRE '%'
#define AFF_POUSSABLE 'O'
#define AFF_SNOOPY '@'
#define AFF_BALLE '*'
#define AFF_OISEAU 'o'
#define AFF_FLECHE_HAUT '^'
#define AFF_FLECHE_BAS 'v'
#define AFF_FLECHE_GAUCHE '<'
#define COULEUR_DEFAUT 7
#define COULEUR_CASSABLE 3
#define COULEUR_FLECHE 6
#define COULEUR_PIEGE 1
#define COULEUR_INVINCIBLE 7
#define COULEUR_TEMPORAIRE 5
#define COULEUR_POUSSABLE 2
#define COULEUR_SNOOPY 3
#define COULEUR_BALLE 1
#define COULEUR_OISEAU 4

/**
 * Invalide le cache du rendu après un changement d'écran.
 */
void reinitialiser_affichage(void);

/**
 * Affiche le statut et le plateau sans effacer l'écran à chaque rafraîchissement.
 * Paramètres : niveau n IN, joueur j IN, temps restant tempsRestant IN.
 */
void afficher_plateau(const Niveau *n, const Joueur *j, int tempsRestant);

/**
 * Affiche les règles et les commandes.
 */
void afficher_regles(void);

/**
 * Affiche l'écran de fin de partie.
 */
void afficher_game_over(void);

#endif
