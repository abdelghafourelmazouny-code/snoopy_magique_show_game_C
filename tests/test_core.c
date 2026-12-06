/* Tests sans interface graphique des règles principales du jeu. */
#include "ball.h"
#include "blocks.h"
#include "level.h"
#include "password.h"
#include "player.h"
#include "save.h"
#include "timer.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

/* Vérifie le chargement, le contenu et les placements de tous les niveaux. */
static void tester_chargement_niveaux(void)
{
    /* Vérifie les quatre cartes, leurs oiseaux et les positions initiales des balles. */
    int numero;

    for (numero = 1; numero <= NB_NIVEAUX; ++numero) {
        Niveau niveau;
        Joueur joueur = {0};

        assert(reinitialiser_niveau(numero, &niveau, &joueur) == 1);
        assert(niveau.numero == numero);
        assert(niveau.oiseauxRestants == 4);
        assert(niveau.plateau[0][0] == OISEAU);
        assert(niveau.plateau[0][NB_COLONNES - 1] == OISEAU);
        assert(niveau.plateau[NB_LIGNES - 1][0] == OISEAU);
        assert(niveau.plateau[NB_LIGNES - 1][NB_COLONNES - 1] == OISEAU);
        assert(niveau.nbBalles == (numero == 4 ? 2 : 1));
        assert(niveau.balles[0].pos.x == 0 && niveau.balles[0].pos.y == 0);
        if (numero == 4) {
            assert(niveau.balles[1].pos.x == NB_COLONNES - 1);
            assert(niveau.balles[1].pos.y == NB_LIGNES - 1);
        }
    }
}

/* Vérifie les limites de poussée et le glissement automatique des blocs fléchés. */
static void tester_poussee_et_glissement(void)
{
    /* Une poussée valide est permise, mais le même sens ne peut pas être répété. */
    Niveau niveau = {0};
    Position bloc = {2, 2};

    niveau.plateau[2][2] = BLOC_POUSSABLE;
    assert(pousser_bloc(&niveau, bloc, 1, 0) == 1);
    bloc.x = 3;
    assert(pousser_bloc(&niveau, bloc, 1, 0) == 0);
    assert(pousser_bloc(&niveau, bloc, -1, 0) == 1);

    memset(&niveau, 0, sizeof(niveau));
    niveau.plateau[2][3] = BLOC_FLECHE;
    niveau.directionsFleches[2][3] = DIR_DROITE;
    niveau.plateau[2][8] = BLOC_INVINCIBLE;
    bloc.x = 3;
    assert(pousser_bloc(&niveau, bloc, 1, 0) == 1);
    assert(niveau.plateau[2][7] == BLOC_FLECHE);
    assert(niveau.plateau[2][8] == BLOC_INVINCIBLE);
    assert(niveau.plateau[2][4] == VIDE);

    niveau.plateau[4][NB_COLONNES - 2] = BLOC_POUSSABLE;
    bloc.x = NB_COLONNES - 2;
    bloc.y = 4;
    assert(pousser_bloc(&niveau, bloc, 1, 0) == 1);
    bloc.x = NB_COLONNES - 1;
    assert(pousser_bloc(&niveau, bloc, 1, 0) == 0);
}

/* Vérifie un rebond, une collision par croisement et l'arrêt du temps en pause. */
static void tester_balle_et_pause(void)
{
    /* Contrôle le rebond, le croisement des trajectoires et le temps mis en pause. */
    Niveau niveau = {0};
    Balle balle = {{0, 0}, -1, -1};
    EtatPartie etat = {0};

    deplacer_balle(&niveau, &balle);
    assert(balle.pos.x == 1 && balle.pos.y == 1);
    assert(balle.dx == 1 && balle.dy == 1);

    etat.niveau.nbBalles = 1;
    etat.niveau.balles[0].pos = (Position){1, 1};
    etat.anciennePosJoueur = (Position){0, 1};
    etat.joueur.pos = (Position){1, 0};
    etat.anciennesPositionsBalles[0] = (Position){0, 0};
    etat.collisionHistoriqueValide = 1;
    assert(detecter_collision(&etat) == 1);

    etat.enCours = 1;
    etat.tempsRestant = 120;
    etat.dernierTickTimerMs = 1000U;
    etat.dernierTickBalleMs = 1000U;
    etat.dernierTickBlocMs = 1000U;
    basculer_pause(&etat, 2000U);
    mettre_a_jour_timer(&etat, 5000U);
    assert(etat.tempsRestant == 120);
    basculer_pause(&etat, 7000U);
    mettre_a_jour_timer(&etat, 8000U);
    assert(etat.tempsRestant == 118);
}

/* Vérifie les déplacements libres et la pénalité associée à un piège. */
static void tester_deplacement_joueur(void)
{
    /* Le joueur avance sur une case libre, mais un piège lui fait perdre une vie. */
    EtatPartie etat = {0};

    etat.enCours = 1;
    etat.bloc5Visible = 1;
    assert(reinitialiser_niveau(3, &etat.niveau, &etat.joueur) == 1);
    deplacer_snoopy(&etat, 'U');
    assert(etat.joueur.pos.x == etat.niveau.departJoueur.x);
    assert(etat.joueur.pos.y == etat.niveau.departJoueur.y - 1);

    etat.joueur.pos = (Position){5, 5};
    etat.niveau.plateau[6][5] = BLOC_PIEGE;
    deplacer_snoopy(&etat, 'D');
    assert(etat.viePerdue == 1);
}

/* Vérifie les codes de niveau et les cas valides et invalides de sauvegarde. */
static void tester_mot_de_passe_et_sauvegarde(void)
{
    /* Vérifie les codes, le rejet des sauvegardes invalides et le cycle sauvegarde/charge. */
    EtatPartie source = {0};
    EtatPartie charge = {0};
    char mot[8];

    assert(generer_mot_de_passe(4, mot, sizeof(mot)) == 1);
    assert(strcmp(mot, "SNO4") == 0);
    assert(niveau_depuis_mot_de_passe("sno4") == 4);
    assert(niveau_depuis_mot_de_passe("FAUX") == 0);
    assert(charger_partie(&charge, "fichier_absent_test") == 0);
    {
        FILE *corrompu = fopen("saves/corrompu_test.sav", "w");

        assert(corrompu != NULL);
        assert(fputs("pas une sauvegarde\n", corrompu) >= 0);
        assert(fclose(corrompu) == 0);
        assert(charger_partie(&charge, "corrompu_test") == 0);
        assert(remove("saves/corrompu_test.sav") == 0);
    }

    source.joueur.vies = VIES_INITIAL;
    source.tempsRestant = TEMPS_NIVEAU_SECONDES;
    source.bloc5Visible = 1;
    assert(reinitialiser_niveau(1, &source.niveau, &source.joueur) == 1);
    source.joueur.vies = 2;
    source.joueur.score = 700;
    assert(sauvegarder_partie(&source, "test_core") == 1);
    assert(charger_partie(&charge, "test_core") == 1);
    assert(charge.niveau.numero == 1);
    assert(charge.joueur.vies == 2);
    assert(charge.joueur.score == 700);
    assert(charge.niveau.balles[0].pos.x == source.niveau.balles[0].pos.x);
    assert(remove("saves/test_core.sav") == 0);
}

/* Lance tous les groupes de tests puis signale leur réussite. */
int main(void)
{
    /* Chaque groupe reste isolé pour faciliter le repérage d'une régression. */
    tester_chargement_niveaux();
    tester_poussee_et_glissement();
    tester_balle_et_pause();
    tester_deplacement_joueur();
    tester_mot_de_passe_et_sauvegarde();
    (void)puts("Tests du coeur : OK");
    return 0;
}
