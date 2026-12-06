#ifndef SAVE_H
#define SAVE_H

/* Écriture et lecture des sauvegardes de partie. */

#include "types.h"

/**
 * Enregistre l'état complet de la partie au format texte.
 * Paramètres : état e IN, nom de fichier sûr nom IN.
 * Retour : 1 en cas de succès, 0 sinon.
 */
int sauvegarder_partie(const EtatPartie *e, const char *nom);

/**
 * Charge et valide une sauvegarde texte.
 * Paramètres : état e OUT, nom de fichier sûr nom IN.
 * Retour : 1 en cas de succès, 0 sinon.
 */
int charger_partie(EtatPartie *e, const char *nom);

#endif
