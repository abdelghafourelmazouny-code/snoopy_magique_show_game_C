#ifndef CONSOLE_H
#define CONSOLE_H

/* Interface portable pour les entrées clavier et le terminal. */

#include <stddef.h>
#include <stdint.h>

/* Codes internes distincts des caractères ordinaires lus au clavier. */
#define TOUCHE_HAUT 1001
#define TOUCHE_BAS 1002
#define TOUCHE_GAUCHE 1003
#define TOUCHE_DROITE 1004
#define TOUCHE_F2 1005

/**
 * Initialise le terminal et configure l'encodage console.
 * Retour : 1 si l'initialisation a réussi, 0 sinon.
 */
int console_initialiser(void);

/**
 * Restaure les paramètres initiaux du terminal.
 */
void console_fermer(void);

/**
 * Lit une touche sans attendre.
 * Retour : code de touche, ou 0 si aucune touche n'est disponible.
 */
int console_lire_touche(void);

/**
 * Lit une ligne après avoir temporairement restauré le mode terminal.
 * Paramètres : buffer OUT, taille IN.
 * Retour : 1 si une ligne a été lue, 0 sinon.
 */
int console_lire_ligne(char *buffer, size_t taille);

/**
 * Efface l'écran et replace le curseur en haut à gauche.
 */
void console_effacer(void);

/**
 * Positionne le curseur en coordonnées console (x, y).
 * Paramètres : x IN, y IN, origine en haut à gauche.
 */
void console_positionner(int x, int y);

/**
 * Sélectionne une couleur de texte portable.
 * Paramètre : couleur IN, valeur de 0 à 7.
 */
void console_couleur(int couleur);

/**
 * Attend au plus le nombre de millisecondes demandé.
 * Paramètre : ms IN.
 */
void console_pause_ms(unsigned int ms);

/**
 * Retourne le temps monotone écoulé depuis le démarrage en millisecondes.
 */
uint64_t console_temps_ms(void);

#endif
