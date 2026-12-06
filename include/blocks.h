#ifndef BLOCKS_H
#define BLOCKS_H

/* Règles des blocs poussables, fléchés et temporaires. */

#include "types.h"

/**
 * Déplace un bloc poussable d'une case si le déplacement est autorisé.
 * Paramètres : niveau n IN/OUT, position bloc IN, dx/dy IN.
 * Retour : 1 si le bloc a été déplacé, 0 sinon.
 */
int pousser_bloc(Niveau *n, Position bloc, int dx, int dy);

/**
 * Fait glisser un bloc flèche jusqu'au prochain obstacle.
 * Paramètres : niveau n IN/OUT, position bloc IN, dx/dy IN.
 */
void glisser_bloc_auto(Niveau *n, Position bloc, int dx, int dy);

/**
 * Rend les blocs temporaires visibles ou invisibles selon le temps écoulé.
 * Paramètres : état e IN/OUT, temps monotone maintenantMs IN.
 */
void mettre_a_jour_blocs(EtatPartie *e, uint64_t maintenantMs);

#endif
