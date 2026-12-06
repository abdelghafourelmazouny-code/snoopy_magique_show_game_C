#ifndef GAME_H
#define GAME_H

/* Démarrage d'une partie et exécution de sa boucle principale. */

#include "types.h"

/**
 * Exécute le niveau courant jusqu'à victoire, défaite ou sauvegarde.
 * Paramètre : état e IN/OUT.
 * Retour : 1 si la partie est sauvegardée/terminée, 0 si erreur de chargement.
 */
int executer_partie(EtatPartie *e);

/**
 * Initialise une nouvelle partie et enchaîne les niveaux.
 * Paramètre : état e IN/OUT.
 * Retour : 1 si l'exécution s'est déroulée normalement, 0 si erreur fatale.
 */
int demarrer_nouvelle_partie(EtatPartie *e);

#endif
