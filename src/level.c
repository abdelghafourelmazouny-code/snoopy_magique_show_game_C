/* Lecture des cartes texte, validation et placement du joueur. */
#include "level.h"

#include <stdio.h>
#include <string.h>

/* Vérifie les coordonnées avant tout accès à la matrice du plateau. */
static int est_dans_plateau(int x, int y)
{
    return x >= 0 && x < NB_COLONNES && y >= 0 && y < NB_LIGNES;
}

/* Ajoute une balle et choisit son sens initial selon son ordre dans la carte. */
static int ajouter_balle(Niveau *n, int x, int y)
{
    Balle *balle;

    if (n->nbBalles >= MAX_BALLES) {
        return 0;
    }
    balle = &n->balles[n->nbBalles];
    balle->pos.x = x;
    balle->pos.y = y;
    balle->dx = n->nbBalles == 0 ? 1 : -1;
    balle->dy = 1;
    ++n->nbBalles;
    return 1;
}

/* Construit le chemin d'accès au fichier du niveau demandé. */
int chemin_niveau(int numero, char *buffer, size_t taille)
{
    int longueur;

    if (buffer == NULL || taille == 0U || numero < 1 || numero > NB_NIVEAUX) {
        return 0;
    }
    longueur = snprintf(buffer, taille, "levels/niveau%d.txt", numero);
    return longueur >= 0 && (size_t)longueur < taille;
}

/* Lit la grille et ses directives, puis refuse la carte si une règle n'est pas respectée. */
int charger_niveau(const char *fichier, Niveau *n)
{
    FILE *flux;
    char ligne[256];
    Niveau charge;
    int lignePlateau = 0;
    int joueurTrouve = 0;
    int oiseaux = 0;
    int y;

    if (fichier == NULL || n == NULL) {
        return 0;
    }
    flux = fopen(fichier, "r");
    if (flux == NULL) {
        return 0;
    }
    /* Le chargement se fait dans une copie temporaire : une carte invalide ne
       laisse pas le niveau fourni par l'appelant dans un état partiel. */
    memset(&charge, 0, sizeof(charge));
    for (y = 0; y < NB_LIGNES; ++y) {
        int x;

        for (x = 0; x < NB_COLONNES; ++x) {
            charge.directionsFleches[y][x] = DIR_DROITE;
        }
    }

    while (fgets(ligne, sizeof(ligne), flux) != NULL) {
        size_t longueur = strlen(ligne);
        size_t i;
        int estLignePlateau = 1;

        while (longueur > 0U &&
               (ligne[longueur - 1U] == '\n' || ligne[longueur - 1U] == '\r')) {
            ligne[--longueur] = '\0';
        }
        if (longueur == 0U) {
            continue;
        }
        /* Une ligne numérique appartient à la grille ; les autres lignes sont
           des directives comme B (balle) ou F (orientation d'une flèche). */
        for (i = 0; i < longueur; ++i) {
            if (ligne[i] < '0' || ligne[i] > '9') {
                estLignePlateau = 0;
                break;
            }
        }
        if (estLignePlateau != 0) {
            if (longueur != NB_COLONNES || lignePlateau >= NB_LIGNES) {
                (void)fclose(flux);
                return 0;
            }
            for (i = 0; i < NB_COLONNES; ++i) {
                int valeur = ligne[i] - '0';
                int x = (int)i;
                int yCourant = lignePlateau;

                if (valeur == SNOOPY) {
                    if (joueurTrouve != 0) {
                        (void)fclose(flux);
                        return 0;
                    }
                    charge.departJoueur.x = x;
                    charge.departJoueur.y = yCourant;
                    joueurTrouve = 1;
                    valeur = VIDE;
                } else if (valeur == BALLE) {
                    if (ajouter_balle(&charge, x, yCourant) == 0) {
                        (void)fclose(flux);
                        return 0;
                    }
                    valeur = VIDE;
                } else if (valeur == OISEAU) {
                    ++oiseaux;
                }
                charge.plateau[yCourant][x] = valeur;
            }
            ++lignePlateau;
            continue;
        }
        if (lignePlateau != NB_LIGNES) {
            (void)fclose(flux);
            return 0;
        }
        {
            int x;
            int yMeta;
            char type;
            char surplus;

            if (sscanf(ligne, "%c", &type) != 1) {
                (void)fclose(flux);
                return 0;
            }
            if (type == 'B') {
                /* Une directive permet de placer une balle sur un oiseau. */
                if (sscanf(ligne, "B %d %d %c", &x, &yMeta, &surplus) != 2 ||
                    !est_dans_plateau(x, yMeta) ||
                    ajouter_balle(&charge, x, yMeta) == 0) {
                    (void)fclose(flux);
                    return 0;
                }
            } else {
                char orientation;

                if (sscanf(ligne, "F %d %d %c %c", &x, &yMeta, &orientation,
                           &surplus) != 3 ||
                    !est_dans_plateau(x, yMeta) ||
                    charge.plateau[yMeta][x] != BLOC_FLECHE) {
                    (void)fclose(flux);
                    return 0;
                }
                switch (orientation) {
                case 'U': charge.directionsFleches[yMeta][x] = DIR_HAUT; break;
                case 'D': charge.directionsFleches[yMeta][x] = DIR_BAS; break;
                case 'L': charge.directionsFleches[yMeta][x] = DIR_GAUCHE; break;
                case 'R': charge.directionsFleches[yMeta][x] = DIR_DROITE; break;
                default:
                    (void)fclose(flux);
                    return 0;
                }
            }
        }
    }
    {
        int lectureValide = ferror(flux) == 0;
        int fermetureValide = fclose(flux) == 0;

        if (lectureValide == 0 || fermetureValide == 0 ||
            lignePlateau != NB_LIGNES || joueurTrouve == 0 ||
            charge.nbBalles < 1 || oiseaux != 4) {
            return 0;
        }
    }
    if (charge.plateau[0][0] != OISEAU ||
        charge.plateau[0][NB_COLONNES - 1] != OISEAU ||
        charge.plateau[NB_LIGNES - 1][0] != OISEAU ||
        charge.plateau[NB_LIGNES - 1][NB_COLONNES - 1] != OISEAU) {
        return 0;
    }
    charge.oiseauxRestants = oiseaux;
    *n = charge;
    return 1;
}

/* Recharge une carte et replace le joueur à son départ sans toucher à ses vies ni son score. */
int reinitialiser_niveau(int numero, Niveau *n, Joueur *j)
{
    char chemin[64];

    if (n == NULL || j == NULL || chemin_niveau(numero, chemin, sizeof(chemin)) == 0 ||
        charger_niveau(chemin, n) == 0) {
        return 0;
    }
    /* Seuls les champs de partie du joueur sont réinitialisés ici ; vies et score restent intacts. */
    n->numero = numero;
    j->pos = n->departJoueur;
    j->oiseauxRecuperes = 0;
    j->invincible = 0;
    j->direction = DIR_BAS;
    return 1;
}

/* Indique si les quatre oiseaux ont été ramassés et si le niveau est terminé. */
int niveau_resolu(const Niveau *n, const Joueur *j)
{
    return n != NULL && j != NULL && n->oiseauxRestants == 0 &&
           j->oiseauxRecuperes == 4;
}
