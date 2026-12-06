#ifndef TIMER_H
#define TIMER_H

/* Compte à rebours et gestion de la pause. */

#include "types.h"

/**
 * Met à jour le compte à rebours à partir d'une horloge monotone.
 * Paramètres : état e IN/OUT, temps monotone maintenantMs IN.
 */
void mettre_a_jour_timer(EtatPartie *e, uint64_t maintenantMs);

/**
 * Suspend ou reprend la partie et ajuste l'origine du temps.
 * Paramètres : état e IN/OUT, temps monotone maintenantMs IN.
 */
void basculer_pause(EtatPartie *e, uint64_t maintenantMs);

#endif
