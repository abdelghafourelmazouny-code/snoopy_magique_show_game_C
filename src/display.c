/* Rendu du plateau dans le terminal, avec un cache pour limiter les écritures. */
#include "display.h"

#include "console.h"

#include <stdio.h>
#include <string.h>

static char casesAffichees[NB_LIGNES][NB_COLONNES];
static int niveauAffiche = -1;
static int affichageInitialise;
/* Ce cache persistant permet de ne redessiner que les cases modifiees. */

/* Compare deux coordonnées du plateau. */
static int meme_position(Position a, Position b)
{
    return a.x == b.x && a.y == b.y;
}

/* Traduit le type de case en symbole visible, y compris l'orientation des flèches. */
static char caractere_case(const Niveau *n, int x, int y)
{
    int type = n->plateau[y][x];

    switch (type) {
    case BLOC_CASSABLE: return AFF_CASSABLE;
    case BLOC_FLECHE:
        switch (n->directionsFleches[y][x]) {
        case DIR_HAUT: return AFF_FLECHE_HAUT;
        case DIR_BAS: return AFF_FLECHE_BAS;
        case DIR_GAUCHE: return AFF_FLECHE_GAUCHE;
        default: return AFF_FLECHE;
        }
    case BLOC_PIEGE: return AFF_PIEGE;
    case BLOC_INVINCIBLE: return AFF_INVINCIBLE;
    case BLOC_TEMPORAIRE: return AFF_TEMPORAIRE;
    case BLOC_POUSSABLE: return AFF_POUSSABLE;
    case OISEAU: return AFF_OISEAU;
    default: return AFF_VIDE;
    }
}

/* Associe la couleur du terminal au type d'obstacle. */
static int couleur_case(int type)
{
    switch (type) {
    case BLOC_CASSABLE: return COULEUR_CASSABLE;
    case BLOC_FLECHE: return COULEUR_FLECHE;
    case BLOC_PIEGE: return COULEUR_PIEGE;
    case BLOC_INVINCIBLE: return COULEUR_INVINCIBLE;
    case BLOC_TEMPORAIRE: return COULEUR_TEMPORAIRE;
    case BLOC_POUSSABLE: return COULEUR_POUSSABLE;
    case OISEAU: return COULEUR_OISEAU;
    default: return COULEUR_DEFAUT;
    }
}

/* Oublie les anciennes cases dessinées après un changement d'écran ou de niveau. */
void reinitialiser_affichage(void)
{
    (void)memset(casesAffichees, 0, sizeof(casesAffichees));
    niveauAffiche = -1;
    affichageInitialise = 0;
}

/* Met à jour le statut et les seules cases dont le symbole a changé. */
void afficher_plateau(const Niveau *n, const Joueur *j, int tempsRestant)
{
    char statut[128];
    int y;
    int x;

    if (n == NULL || j == NULL) {
        return;
    }
    if (affichageInitialise == 0 || niveauAffiche != n->numero) {
        console_effacer();
        (void)memset(casesAffichees, 0, sizeof(casesAffichees));
        niveauAffiche = n->numero;
        affichageInitialise = 1;
        console_positionner(0, 1);
        console_couleur(COULEUR_DEFAUT);
        (void)printf("%-79s", "Touches: fleches ou I/J/K/L, ESPACE casser, P pause, S sauvegarder");
    }
    console_positionner(0, 0);
    console_couleur(tempsRestant <= 10 ? COULEUR_PIEGE : COULEUR_DEFAUT);
    (void)snprintf(statut, sizeof(statut),
                   "Niveau %d | Vies: %d | Score: %d | Oiseaux: %d/4 | Temps: %3d s",
                   n->numero, j->vies, j->score, j->oiseauxRecuperes, tempsRestant);
    (void)printf("%-79s", statut);
    for (y = 0; y < NB_LIGNES; ++y) {
        for (x = 0; x < NB_COLONNES; ++x) {
            Position pos = {x, y};
            int type = n->plateau[y][x];
            char affichage = caractere_case(n, x, y);
            int couleur = couleur_case(type);
            int i;

            if (type == BLOC_TEMPORAIRE && n->blocsTemporairesVisibles == 0) {
                affichage = AFF_VIDE;
            }
            /* Le joueur puis les balles recouvrent visuellement la case sous eux. */
            if (meme_position(j->pos, pos) != 0) {
                affichage = AFF_SNOOPY;
                couleur = COULEUR_SNOOPY;
            } else {
                for (i = 0; i < n->nbBalles; ++i) {
                    if (meme_position(n->balles[i].pos, pos) != 0) {
                        affichage = AFF_BALLE;
                        couleur = COULEUR_BALLE;
                        break;
                    }
                }
            }
            if (casesAffichees[y][x] != affichage) {
                console_positionner(x, y + 2);
                console_couleur(couleur);
                (void)putchar(affichage);
                casesAffichees[y][x] = affichage;
            }
        }
    }
    console_couleur(COULEUR_DEFAUT);
    console_positionner(0, NB_LIGNES + 3);
    (void)printf("%-79s",
                 "Legende: # cassable  fleches: direction  X piege  + invincible  % temporaire  O poussable  o oiseau");
    (void)fflush(stdout);
}

/* Présente les règles puis attend une touche pour retourner au menu. */
void afficher_regles(void)
{
    console_effacer();
    (void)puts("REGLES - La revanche de Snoopy\n");
    (void)puts("Ramassez les 4 oiseaux places aux coins avant la fin des 120 secondes.");
    (void)puts("Evitez les balles diagonales et les blocs pieges. Une collision fait perdre une vie.");
    (void)puts("Les balles rebondissent sur les bords et traversent les obstacles.");
    (void)puts("Les blocs # se cassent avec ESPACE lorsque Snoopy leur fait face.");
    (void)puts("Les blocs O ne peuvent etre pousses qu'une fois par direction.");
    (void)puts("Les blocs > glissent dans le sens de leur fleche apres avoir ete pousses.");
    (void)puts("Les blocs % sont traversables lorsqu'ils sont invisibles.");
    (void)puts("P : pause/reprise, S : sauvegarder et retourner au menu.");
    (void)puts("\nAppuyez sur une touche pour revenir au menu.");
    while (console_lire_touche() == 0) {
        console_pause_ms(20U);
    }
}

/* Présente l'écran de défaite puis attend une touche avant le retour au menu. */
void afficher_game_over(void)
{
    console_effacer();
    console_couleur(COULEUR_PIEGE);
    (void)puts("GAME OVER");
    console_couleur(COULEUR_DEFAUT);
    (void)puts("Vous avez utilise toutes vos vies.");
    (void)puts("\nAppuyez sur une touche pour revenir au menu.");
    while (console_lire_touche() == 0) {
        console_pause_ms(20U);
    }
}
