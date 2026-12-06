/* Point d'entrée : initialise le terminal puis distribue les choix du menu. */
#include "console.h"
#include "game.h"
#include "level.h"
#include "menu.h"
#include "password.h"
#include "save.h"
#include "score.h"
#include "display.h"

#include <stdio.h>
#include <string.h>

/* Demande un nom de sauvegarde, charge l'état et lance la partie reprise. */
static void charger_et_jouer(void)
{
    EtatPartie etat;
    char nom[64];

    console_effacer();
    (void)printf("Nom de la sauvegarde (sans .sav) : ");
    (void)fflush(stdout);
    if (console_lire_ligne(nom, sizeof(nom)) == 0) {
        (void)fprintf(stderr, "Erreur: lecture du nom impossible.\n");
        return;
    }
    /* Le chargeur remplit un état complet avant de démarrer la boucle de jeu. */
    memset(&etat, 0, sizeof(etat));
    if (charger_partie(&etat, nom) == 0) {
        (void)fprintf(stderr, "Erreur: sauvegarde absente, invalide ou corrompue.\n");
        console_pause_ms(1500U);
        return;
    }
    if (executer_partie(&etat) == 0) {
        (void)fprintf(stderr, "Erreur: la partie chargee ne peut pas etre lancee.\n");
        console_pause_ms(1500U);
    }
}

/* Convertit le mot de passe saisi en niveau puis démarre ce niveau. */
static void lancer_par_mot_de_passe(void)
{
    EtatPartie etat;
    char motDePasse[64];
    int numero;

    console_effacer();
    (void)printf("Mot de passe du niveau : ");
    (void)fflush(stdout);
    if (console_lire_ligne(motDePasse, sizeof(motDePasse)) == 0) {
        (void)fprintf(stderr, "Erreur: lecture du mot de passe impossible.\n");
        return;
    }
    /* Un code invalide ramène au menu sans lancer de niveau. */
    numero = niveau_depuis_mot_de_passe(motDePasse);
    if (numero == 0) {
        (void)puts("Mot de passe invalide.");
        console_pause_ms(1200U);
        return;
    }
    memset(&etat, 0, sizeof(etat));
    etat.joueur.vies = VIES_INITIAL;
    etat.tempsRestant = TEMPS_NIVEAU_SECONDES;
    etat.bloc5Visible = 1;
    if (reinitialiser_niveau(numero, &etat.niveau, &etat.joueur) == 0) {
        (void)fprintf(stderr, "Erreur: impossible de charger le niveau %d.\n", numero);
        console_pause_ms(1500U);
        return;
    }
    if (executer_partie(&etat) == 0) {
        (void)fprintf(stderr, "Erreur: impossible de demarrer la partie.\n");
        console_pause_ms(1500U);
    }
}

/* Initialise le terminal et distribue chaque option au module correspondant. */
int main(void)
{
    int choix;

    if (console_initialiser() == 0) {
        (void)fprintf(stderr, "Erreur: impossible d'initialiser la console.\n");
        return 1;
    }
    /* Chaque retour au menu permet de démarrer, reprendre ou quitter une partie. */
    while ((choix = afficher_menu()) != MENU_QUITTER) {
        switch (choix) {
        case MENU_NOUVELLE_PARTIE: {
            EtatPartie etat;

            if (demarrer_nouvelle_partie(&etat) == 0) {
                (void)fprintf(stderr, "Erreur: impossible de demarrer une nouvelle partie.\n");
                console_pause_ms(1500U);
            }
            break;
        }
        case MENU_CHARGER_PARTIE:
            charger_et_jouer();
            break;
        case MENU_MOT_DE_PASSE:
            lancer_par_mot_de_passe();
            break;
        case MENU_SCORES:
            afficher_scores();
            break;
        case MENU_REGLES:
            afficher_regles();
            break;
        default:
            (void)fprintf(stderr, "Erreur: choix de menu non gere.\n");
            console_pause_ms(1000U);
            break;
        }
    }
    console_fermer();
    console_effacer();
    (void)puts("Merci d'avoir joue a La revanche de Snoopy !");
    return 0;
}
