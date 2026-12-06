#ifndef LEVEL_H
#define LEVEL_H

/* Chargement des cartes et gestion de leur progression. */

#include "types.h"

/**
 * Charge et valide un niveau texte.
 * Paramètres : fichier IN, niveau n OUT.
 * Retour : 1 si le fichier contient un niveau valide, 0 sinon.
 */
int charger_niveau(const char *fichier, Niveau *n);

/**
 * Recharge le niveau demandé et replace le joueur à son départ.
 * Paramètres : numero IN, niveau n OUT, joueur j OUT (vies/score préservés).
 * Retour : 1 en cas de succès, 0 sinon.
 */
int reinitialiser_niveau(int numero, Niveau *n, Joueur *j);

/**
 * Retourne le chemin du fichier correspondant au niveau.
 * Paramètres : numero IN, buffer OUT, taille IN.
 * Retour : 1 si le chemin a été écrit, 0 si le numéro est invalide.
 */
int chemin_niveau(int numero, char *buffer, size_t taille);

/**
 * Vérifie si les quatre oiseaux du niveau ont été récupérés.
 * Paramètres : niveau n IN, joueur j IN.
 * Retour : 1 si le niveau est résolu, 0 sinon.
 */
int niveau_resolu(const Niveau *n, const Joueur *j);

#endif
