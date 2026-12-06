/* Affichage du menu principal et attente d'une touche valide. */
#include "menu.h"

#include "console.h"

#include <stdio.h>

/* Attend une touche parmi 1 à 6 et retourne le choix correspondant au menu. */
int afficher_menu(void)
{
    int touche = 0;

    /* Le menu est réaffiché après chaque choix invalide. */
    while (touche < '1' || touche > '6') {
        console_effacer();
        (void)puts("================================");
        (void)puts("     LA REVANCHE DE SNOOPY");
        (void)puts("================================\n");
        (void)puts("1. Nouveau jeu");
        (void)puts("2. Charger une partie");
        (void)puts("3. Lancer un niveau via son mot de passe");
        (void)puts("4. Scores");
        (void)puts("5. Regles du jeu");
        (void)puts("6. Quitter\n");
        (void)puts("Choisissez une option (1-6) :");
        while ((touche = console_lire_touche()) == 0) {
            console_pause_ms(20U);
        }
        if (touche < '1' || touche > '6') {
            (void)puts("Choix invalide.");
            console_pause_ms(500U);
        }
    }
    return touche - '0';
}
