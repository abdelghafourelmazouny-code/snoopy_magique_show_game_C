/* Persistance des parties dans un format texte versionné et vérifié au chargement. */
#include "save.h"

#include "console.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

/* Valide un nom de sauvegarde avant de le concaténer à un chemin. */
static int nom_fichier_valide(const char *nom)
{
    size_t i;

    if (nom == NULL || nom[0] == '\0' || strlen(nom) > 32U) {
        return 0;
    }
    /* Refuse les séparateurs de chemin afin de garder les fichiers dans saves/. */
    for (i = 0U; nom[i] != '\0'; ++i) {
        if (!isalnum((unsigned char)nom[i]) && nom[i] != '_' && nom[i] != '-') {
            return 0;
        }
    }
    return 1;
}

/* Construit saves/<nom>.sav uniquement si le nom et le buffer sont valides. */
static int construire_chemin(const char *nom, char *chemin, size_t taille)
{
    int longueur;

    if (nom_fichier_valide(nom) == 0) {
        return 0;
    }
    longueur = snprintf(chemin, taille, "saves/%s.sav", nom);
    return longueur >= 0 && (size_t)longueur < taille;
}

/* Écrit les données nécessaires pour reprendre la partie au même état. */
int sauvegarder_partie(const EtatPartie *e, const char *nom)
{
    char chemin[64];
    FILE *flux;
    int y;

    if (e == NULL || construire_chemin(nom, chemin, sizeof(chemin)) == 0) {
        return 0;
    }
    flux = fopen(chemin, "w");
    if (flux == NULL) {
        return 0;
    }
    /* Les étiquettes rendent les différentes sections identifiables à la lecture. */
    if (fprintf(flux, "SNOOPY_SAVE 1\nLEVEL %d\n",
                e->niveau.numero) < 0 ||
        fprintf(flux, "PLAYER %d %d %d %d %d %d %d\n",
                e->joueur.pos.x, e->joueur.pos.y, e->joueur.vies,
                e->joueur.score, e->joueur.oiseauxRecuperes,
                e->joueur.invincible, e->joueur.direction) < 0 ||
        fprintf(flux, "TIME %d\nTEMP %d\nBALLS %d %d\nBOARD\n",
                e->tempsRestant, e->bloc5Visible, e->niveau.nbBalles,
                e->niveau.oiseauxRestants) < 0) {
        (void)fclose(flux);
        return 0;
    }
    for (y = 0; y < NB_LIGNES; ++y) {
        int x;

        for (x = 0; x < NB_COLONNES; ++x) {
            if (fprintf(flux, "%d", e->niveau.plateau[y][x]) < 0) {
                (void)fclose(flux);
                return 0;
            }
        }
        if (fputc('\n', flux) == EOF) {
            (void)fclose(flux);
            return 0;
        }
    }
    /* Les tableaux auxiliaires conservent l'orientation et l'historique des blocs. */
    if (fputs("ARROWS\n", flux) == EOF) {
        (void)fclose(flux);
        return 0;
    }
    for (y = 0; y < NB_LIGNES; ++y) {
        int x;

        for (x = 0; x < NB_COLONNES; ++x) {
            int direction = e->niveau.directionsFleches[y][x];

            if (direction < DIR_HAUT || direction > DIR_DROITE ||
                fputc('0' + direction, flux) == EOF) {
                (void)fclose(flux);
                return 0;
            }
        }
        if (fputc('\n', flux) == EOF) {
            (void)fclose(flux);
            return 0;
        }
    }
    if (fputs("PUSHED\n", flux) == EOF) {
        (void)fclose(flux);
        return 0;
    }
    for (y = 0; y < NB_LIGNES; ++y) {
        int x;

        for (x = 0; x < NB_COLONNES; ++x) {
            unsigned char masque = e->niveau.directionsPoussees[y][x];

            if (masque > 15U || fputc("0123456789ABCDEF"[masque], flux) == EOF) {
                (void)fclose(flux);
                return 0;
            }
        }
        if (fputc('\n', flux) == EOF) {
            (void)fclose(flux);
            return 0;
        }
    }
    if (fputs("BALL_DATA\n", flux) == EOF) {
        (void)fclose(flux);
        return 0;
    }
    {
        int i;

        for (i = 0; i < e->niveau.nbBalles; ++i) {
            const Balle *b = &e->niveau.balles[i];

            if (fprintf(flux, "%d %d %d %d\n",
                        b->pos.x, b->pos.y, b->dx, b->dy) < 0) {
                (void)fclose(flux);
                return 0;
            }
        }
    }
    if (fputs("END\n", flux) == EOF) {
        (void)fclose(flux);
        return 0;
    }
    if (fclose(flux) != 0) {
        return 0;
    }
    return 1;
}

/* Lit et compare l'étiquette attendue dans le fichier de sauvegarde. */
static int lire_tag(FILE *flux, const char *attendu)
{
    char tag[32];

    return fscanf(flux, "%31s", tag) == 1 && strcmp(tag, attendu) == 0;
}

/* Lit une ligne de 20 chiffres et la convertit en cases de la matrice. */
static int lire_ligne_matrice(FILE *flux, int *ligne)
{
    char texte[NB_COLONNES + 1];
    int x;

    if (fscanf(flux, "%20s", texte) != 1 ||
        strlen(texte) != NB_COLONNES) {
        return 0;
    }
    for (x = 0; x < NB_COLONNES; ++x) {
        int valeur;

        if (texte[x] < '0' || texte[x] > '9') {
            return 0;
        }
        valeur = texte[x] - '0';
        ligne[x] = valeur;
    }
    return 1;
}

/* Décode une ligne hexadécimale en masques de directions déjà poussées. */
static int lire_ligne_poussee(FILE *flux, unsigned char *ligne)
{
    char texte[NB_COLONNES + 1];
    int x;

    if (fscanf(flux, "%20s", texte) != 1 ||
        strlen(texte) != NB_COLONNES) {
        return 0;
    }
    for (x = 0; x < NB_COLONNES; ++x) {
        char c = (char)toupper((unsigned char)texte[x]);

        if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F'))) {
            return 0;
        }
        /* Un chiffre hexadécimal stocke les quatre directions déjà utilisées. */
        ligne[x] = (unsigned char)(c <= '9' ? c - '0' : c - 'A' + 10);
    }
    return 1;
}

/* Charge une sauvegarde entière et ne modifie l'état actif qu'après validation. */
int charger_partie(EtatPartie *e, const char *nom)
{
    char chemin[64];
    char signature[32];
    int version;
    int y;
    int oiseauxComptes = 0;
    EtatPartie charge;
    FILE *flux;

    if (e == NULL || construire_chemin(nom, chemin, sizeof(chemin)) == 0) {
        return 0;
    }
    flux = fopen(chemin, "r");
    if (flux == NULL) {
        return 0;
    }
    /* Toutes les données sont validées dans charge avant de remplacer l'état actif. */
    memset(&charge, 0, sizeof(charge));
    if (fscanf(flux, "%31s %d", signature, &version) != 2 ||
        strcmp(signature, "SNOOPY_SAVE") != 0 || version != 1 ||
        lire_tag(flux, "LEVEL") == 0 ||
        fscanf(flux, "%d", &charge.niveau.numero) != 1 ||
        lire_tag(flux, "PLAYER") == 0 ||
        fscanf(flux, "%d %d %d %d %d %d %d",
               &charge.joueur.pos.x, &charge.joueur.pos.y, &charge.joueur.vies,
               &charge.joueur.score, &charge.joueur.oiseauxRecuperes,
               &charge.joueur.invincible, &charge.joueur.direction) != 7 ||
        lire_tag(flux, "TIME") == 0 ||
        fscanf(flux, "%d", &charge.tempsRestant) != 1 ||
        lire_tag(flux, "TEMP") == 0 ||
        fscanf(flux, "%d", &charge.bloc5Visible) != 1 ||
        lire_tag(flux, "BALLS") == 0 ||
        fscanf(flux, "%d %d", &charge.niveau.nbBalles,
               &charge.niveau.oiseauxRestants) != 2 ||
        lire_tag(flux, "BOARD") == 0) {
        (void)fclose(flux);
        return 0;
    }
    if (charge.niveau.numero < 1 || charge.niveau.numero > NB_NIVEAUX ||
        charge.joueur.vies < 1 || charge.joueur.vies > VIES_INITIAL ||
        charge.joueur.score < 0 || charge.joueur.oiseauxRecuperes < 0 ||
        charge.joueur.oiseauxRecuperes > 4 || charge.joueur.invincible < 0 ||
        charge.joueur.invincible > 1 || charge.joueur.direction < 0 ||
        charge.joueur.direction > 3 || charge.tempsRestant < 1 ||
        charge.tempsRestant > TEMPS_NIVEAU_SECONDES ||
        charge.bloc5Visible < 0 || charge.bloc5Visible > 1 ||
        charge.niveau.nbBalles < 1 || charge.niveau.nbBalles > MAX_BALLES ||
        charge.niveau.oiseauxRestants < 0 || charge.niveau.oiseauxRestants > 4) {
        (void)fclose(flux);
        return 0;
    }
    for (y = 0; y < NB_LIGNES; ++y) {
        int x;

        if (lire_ligne_matrice(flux, charge.niveau.plateau[y]) == 0) {
            (void)fclose(flux);
            return 0;
        }
        for (x = 0; x < NB_COLONNES; ++x) {
            int type = charge.niveau.plateau[y][x];

            if (type > BLOC_POUSSABLE && type != OISEAU) {
                (void)fclose(flux);
                return 0;
            }
            if (type == OISEAU) {
                ++oiseauxComptes;
            }
        }
    }
    if (lire_tag(flux, "ARROWS") == 0) {
        (void)fclose(flux);
        return 0;
    }
    for (y = 0; y < NB_LIGNES; ++y) {
        if (lire_ligne_matrice(flux, charge.niveau.directionsFleches[y]) == 0) {
            (void)fclose(flux);
            return 0;
        }
        {
            int x;

            for (x = 0; x < NB_COLONNES; ++x) {
                if (charge.niveau.directionsFleches[y][x] > DIR_DROITE) {
                    (void)fclose(flux);
                    return 0;
                }
            }
        }
    }
    if (lire_tag(flux, "PUSHED") == 0) {
        (void)fclose(flux);
        return 0;
    }
    for (y = 0; y < NB_LIGNES; ++y) {
        if (lire_ligne_poussee(flux, charge.niveau.directionsPoussees[y]) == 0) {
            (void)fclose(flux);
            return 0;
        }
    }
    if (lire_tag(flux, "BALL_DATA") == 0) {
        (void)fclose(flux);
        return 0;
    }
    {
        int i;

        for (i = 0; i < charge.niveau.nbBalles; ++i) {
            Balle *b = &charge.niveau.balles[i];

            if (fscanf(flux, "%d %d %d %d",
                       &b->pos.x, &b->pos.y, &b->dx, &b->dy) != 4 ||
                b->pos.x < 0 || b->pos.x >= NB_COLONNES ||
                b->pos.y < 0 || b->pos.y >= NB_LIGNES ||
                (b->dx != -1 && b->dx != 1) ||
                (b->dy != -1 && b->dy != 1)) {
                (void)fclose(flux);
                return 0;
            }
        }
    }
    {
        /* Le nombre de cases oiseaux et la position du joueur doivent être cohérents. */
        int valide = lire_tag(flux, "END") != 0 &&
                     charge.joueur.pos.x >= 0 &&
                     charge.joueur.pos.x < NB_COLONNES &&
                     charge.joueur.pos.y >= 0 &&
                     charge.joueur.pos.y < NB_LIGNES &&
                     charge.niveau.oiseauxRestants == oiseauxComptes &&
                     charge.joueur.oiseauxRecuperes +
                         charge.niveau.oiseauxRestants == 4;

        if (valide != 0) {
            int type = charge.niveau.plateau[charge.joueur.pos.y]
                                            [charge.joueur.pos.x];

            valide = type == VIDE ||
                     (type == BLOC_TEMPORAIRE && charge.bloc5Visible == 0);
        }
        if (fclose(flux) != 0 || valide == 0) {
            return 0;
        }
    }
    charge.niveau.blocsTemporairesVisibles = charge.bloc5Visible;
    charge.anciennePosJoueur = charge.joueur.pos;
    for (y = 0; y < charge.niveau.nbBalles; ++y) {
        charge.anciennesPositionsBalles[y] = charge.niveau.balles[y].pos;
    }
    charge.collisionHistoriqueValide = 0;
    charge.enCours = 1;
    *e = charge;
    return 1;
}
