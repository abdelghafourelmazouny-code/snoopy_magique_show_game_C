#include "game.h"

#include "ball.h"
#include "blocks.h"
#include "console.h"
#include "display.h"
#include "level.h"
#include "password.h"
#include "player.h"
#include "save.h"
#include "score.h"
#include "timer.h"

#include <stdio.h>
#include <string.h>

static void memoriser_positions(EtatPartie *e)
{
    int i;

    e->anciennePosJoueur = e->joueur.pos;
    for (i = 0; i < e->niveau.nbBalles; ++i) {
        e->anciennesPositionsBalles[i] = e->niveau.balles[i].pos;
    }
    e->collisionHistoriqueValide = 1;
}

static void initialiser_horloges(EtatPartie *e)
{
    uint64_t maintenant = console_temps_ms();

    reinitialiser_affichage();
    e->dernierTickTimerMs = maintenant;
    e->dernierTickBalleMs = maintenant;
    e->dernierTickBlocMs = maintenant;
    e->instantPauseMs = 0U;
    e->enPause = 0;
    e->enCours = 1;
    e->viePerdue = 0;
    e->niveau.blocsTemporairesVisibles = e->bloc5Visible;
    memoriser_positions(e);
}

static int recharger_apres_perte(EtatPartie *e)
{
    int vies = e->joueur.vies;
    int score = e->joueur.score;
    uint64_t maintenant;

    if (reinitialiser_niveau(e->niveau.numero, &e->niveau, &e->joueur) == 0) {
        (void)fprintf(stderr, "Erreur: impossible de recharger le niveau %d.\n",
                      e->niveau.numero);
        return 0;
    }
    e->joueur.vies = vies;
    e->joueur.score = score;
    e->tempsRestant = TEMPS_NIVEAU_SECONDES;
    e->bloc5Visible = 1;
    maintenant = console_temps_ms();
    e->dernierTickTimerMs = maintenant;
    e->dernierTickBalleMs = maintenant;
    e->dernierTickBlocMs = maintenant;
    e->enPause = 0;
    e->enCours = 1;
    e->viePerdue = 0;
    e->collisionHistoriqueValide = 0;
    e->niveau.blocsTemporairesVisibles = 1;
    return 1;
}

static void enregistrer_score_final(EtatPartie *e)
{
    char nom[64];

    console_effacer();
    (void)printf("Bravo ! Score final : %d\n", e->joueur.score);
    (void)printf("Entrez un nom pour enregistrer le score (lettres/chiffres, _ ou -) : ");
    (void)fflush(stdout);
    if (console_lire_ligne(nom, sizeof(nom)) == 0) {
        (void)fprintf(stderr, "Erreur: lecture du nom impossible.\n");
        return;
    }
    if (nom[0] != '\0' && enregistrer_score(nom, e->joueur.score) == 0) {
        (void)fprintf(stderr, "Erreur: impossible d'enregistrer le score.\n");
    }
}

static int sauver_et_retour_menu(EtatPartie *e)
{
    char nom[64];

    console_positionner(0, NB_LIGNES + 4);
    (void)printf("Nom de sauvegarde (lettres/chiffres, _ ou -) : ");
    (void)fflush(stdout);
    if (console_lire_ligne(nom, sizeof(nom)) == 0) {
        (void)fprintf(stderr, "Erreur: lecture du nom de sauvegarde impossible.\n");
        return 0;
    }
    if (sauvegarder_partie(e, nom) == 0) {
        (void)fprintf(stderr, "Erreur: sauvegarde impossible (nom ou fichier invalide).\n");
        return 0;
    }
    console_effacer();
    (void)printf("Partie sauvegardee dans saves/%s.sav. Retour au menu.\n", nom);
    console_pause_ms(1200U);
    e->enCours = 0;
    return 1;
}

static void afficher_mot_de_passe_suivant(int numero)
{
    char motDePasse[8];

    if (generer_mot_de_passe(numero, motDePasse, sizeof(motDePasse)) == 0) {
        return;
    }
    console_effacer();
    (void)printf("Niveau resolu ! Mot de passe du niveau %d : %s\n",
                 numero, motDePasse);
    (void)puts("Appuyez sur une touche pour continuer.");
    while (console_lire_touche() == 0) {
        console_pause_ms(20U);
    }
}

static char direction_depuis_touche(int touche)
{
    switch (touche) {
    case TOUCHE_HAUT: return 'U';
    case TOUCHE_BAS: return 'D';
    case TOUCHE_GAUCHE: return 'L';
    case TOUCHE_DROITE: return 'R';
    case 'i': case 'I': return 'U';
    case 'k': case 'K': return 'D';
    case 'j': case 'J': return 'L';
    case 'l': case 'L': return 'R';
    default: return '\0';
    }
}

int executer_partie(EtatPartie *e)
{
    if (e == NULL || e->niveau.numero < 1 || e->niveau.numero > NB_NIVEAUX ||
        e->joueur.vies < 1) {
        return 0;
    }
    initialiser_horloges(e);
    while (e->joueur.vies > 0 && e->niveau.numero <= NB_NIVEAUX) {
        while (e->enCours != 0) {
            uint64_t maintenant = console_temps_ms();
            int touche;
            char direction;
            int i;

            memoriser_positions(e);
            mettre_a_jour_timer(e, maintenant);
            mettre_a_jour_blocs(e, maintenant);
            touche = console_lire_touche();
            if (touche == 'p' || touche == 'P') {
                basculer_pause(e, maintenant);
            } else if (touche == 's' || touche == 'S') {
                mettre_a_jour_timer(e, maintenant);
                if (e->tempsRestant <= 0) {
                    e->viePerdue = 1;
                } else {
                    if (sauver_et_retour_menu(e) != 0) {
                        return 1;
                    }
                }
            } else if (touche == ' ' && e->enPause == 0) {
                (void)casser_bloc(e);
            } else if (e->enPause == 0) {
                direction = direction_depuis_touche(touche);
                if (direction != '\0') {
                    deplacer_snoopy(e, direction);
                }
            }

            if (e->enPause == 0) {
                if (detecter_collision(e) != 0) {
                    e->viePerdue = 1;
                }
                maintenant = console_temps_ms();
                mettre_a_jour_timer(e, maintenant);
                mettre_a_jour_blocs(e, maintenant);
                while (maintenant - e->dernierTickBalleMs >= DELAI_BALLE_MS &&
                       e->viePerdue == 0) {
                    e->anciennePosJoueur = e->joueur.pos;
                    for (i = 0; i < e->niveau.nbBalles; ++i) {
                        e->anciennesPositionsBalles[i] = e->niveau.balles[i].pos;
                    }
                    for (i = 0; i < e->niveau.nbBalles; ++i) {
                        deplacer_balle(&e->niveau, &e->niveau.balles[i]);
                    }
                    e->dernierTickBalleMs += DELAI_BALLE_MS;
                    if (detecter_collision(e) != 0) {
                        e->viePerdue = 1;
                    }
                    maintenant = console_temps_ms();
                }
            }

            if (e->tempsRestant <= 0) {
                e->viePerdue = 1;
            }
            if (e->viePerdue != 0) {
                --e->joueur.vies;
                if (e->joueur.vies <= 0) {
                    e->enCours = 0;
                    break;
                }
                if (recharger_apres_perte(e) == 0) {
                    return 0;
                }
                continue;
            }
            if (niveau_resolu(&e->niveau, &e->joueur) != 0) {
                e->joueur.score += e->tempsRestant * SCORE_PAR_SECONDE_RESTANTE;
                if (e->niveau.numero == NB_NIVEAUX) {
                    e->enCours = 0;
                    enregistrer_score_final(e);
                    return 1;
                }
                afficher_mot_de_passe_suivant(e->niveau.numero + 1);
                if (reinitialiser_niveau(e->niveau.numero + 1,
                                         &e->niveau, &e->joueur) == 0) {
                    (void)fprintf(stderr, "Erreur: impossible de charger le niveau %d.\n",
                                  e->niveau.numero + 1);
                    return 0;
                }
                e->tempsRestant = TEMPS_NIVEAU_SECONDES;
                e->bloc5Visible = 1;
                initialiser_horloges(e);
                break;
            }
            afficher_plateau(&e->niveau, &e->joueur, e->tempsRestant);
            if (e->enPause != 0) {
                console_positionner(0, NB_LIGNES + 4);
                (void)printf("%-79s", "PAUSE - P pour reprendre");
            } else {
                console_positionner(0, NB_LIGNES + 4);
                (void)printf("%-79s", "");
            }
            console_pause_ms(20U);
        }
        if (e->joueur.vies <= 0) {
            afficher_game_over();
            return 1;
        }
        if (e->niveau.numero > NB_NIVEAUX) {
            return 1;
        }
    }
    return 1;
}

int demarrer_nouvelle_partie(EtatPartie *e)
{
    if (e == NULL) {
        return 0;
    }
    memset(e, 0, sizeof(*e));
    e->joueur.vies = VIES_INITIAL;
    e->joueur.score = 0;
    e->tempsRestant = TEMPS_NIVEAU_SECONDES;
    e->bloc5Visible = 1;
    if (reinitialiser_niveau(1, &e->niveau, &e->joueur) == 0) {
        (void)fprintf(stderr, "Erreur: impossible de charger levels/niveau1.txt.\n");
        return 0;
    }
    return executer_partie(e);
}

