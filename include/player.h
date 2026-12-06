#ifndef PLAYER_H
#define PLAYER_H

/* Déplacement de Snoopy et interaction avec les cases du plateau. */

#include "types.h"

/**
 * Déplace Snoopy ou applique l'interaction associée à la case visée.
 * Paramètres : état e IN/OUT, touche touche IN.
 */
void deplacer_snoopy(EtatPartie *e, char touche);

/**
 * Casse le bloc cassable placé devant Snoopy.
 * Paramètre : état e IN/OUT.
 * Retour : 1 si un bloc a été cassé, 0 sinon.
 */
int casser_bloc(EtatPartie *e);

#endif
