#ifndef SCORE_H
#define SCORE_H

/* Enregistrement et affichage des meilleurs scores. */

/**
 * Ajoute un score au fichier des meilleurs scores.
 * Paramètres : nom du joueur IN, score IN.
 * Retour : 1 en cas de succès, 0 sinon.
 */
int enregistrer_score(const char *nom, int score);

/**
 * Affiche les meilleurs scores enregistrés.
 */
void afficher_scores(void);

#endif
