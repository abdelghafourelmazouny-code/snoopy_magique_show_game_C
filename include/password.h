#ifndef PASSWORD_H
#define PASSWORD_H

/* Conversion entre les mots de passe et les numéros de niveau. */

#include <stddef.h>

/**
 * Écrit le mot de passe du niveau dans out.
 * Paramètres : niveau IN, out OUT, tailleOut IN.
 * Retour : 1 en cas de succès, 0 si le niveau ou la capacité est invalide.
 */
int generer_mot_de_passe(int niveau, char *out, size_t tailleOut);

/**
 * Recherche le niveau associé à un mot de passe.
 * Paramètre : mdp IN.
 * Retour : numéro du niveau, ou 0 si le mot de passe est invalide.
 */
int niveau_depuis_mot_de_passe(const char *mdp);

#endif
