#ifndef BALL_H
#define BALL_H

/* Déplacements des balles et détection des collisions avec Snoopy. */

#include "types.h"

/**
 * Avance une balle en diagonale et la fait rebondir aux limites du plateau.
 * Paramètres : niveau n IN, balle b IN/OUT.
 */
void deplacer_balle(Niveau *n, Balle *b);

/**
 * Teste le contact ou le croisement de Snoopy et d'une balle.
 * Paramètre : état e IN.
 * Retour : 1 en cas de collision, 0 sinon.
 */
int detecter_collision(const EtatPartie *e);

#endif
