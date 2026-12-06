/* Conversion des commandes clavier et application des règles de déplacement. */
#include "player.h"

#include "blocks.h"

/* Vérifie que les coordonnées restent dans les limites du plateau. */
static int est_dans_plateau(int x, int y)
{
    return x >= 0 && x < NB_COLONNES && y >= 0 && y < NB_LIGNES;
}

/* Traduit la touche en déplacement x/y et en direction mémorisée par le joueur. */
static void direction_touche(char touche, int *dx, int *dy, int *direction)
{
    *dx = 0;
    *dy = 0;
    /* Les lettres U/D/L/R et I/K/J/L aboutissent aux mêmes déplacements. */
    switch (touche) {
    case 'U': case 'i': case 'I':
        *dy = -1;
        *direction = DIR_HAUT;
        break;
    case 'D': case 'k': case 'K':
        *dy = 1;
        *direction = DIR_BAS;
        break;
    case 'L': case 'j': case 'J':
        *dx = -1;
        *direction = DIR_GAUCHE;
        break;
    case 'R': case 'l':
        *dx = 1;
        *direction = DIR_DROITE;
        break;
    default:
        *direction = -1;
        break;
    }
}

/* Déplace Snoopy ou applique l'effet de la case qu'il tente de rejoindre. */
void deplacer_snoopy(EtatPartie *e, char touche)
{
    int dx;
    int dy;
    int direction;
    int x;
    int y;
    int type;

    if (e == NULL || e->enPause != 0 || e->enCours == 0) {
        return;
    }
    direction_touche(touche, &dx, &dy, &direction);
    if (direction < 0) {
        return;
    }
    e->joueur.direction = direction;
    x = e->joueur.pos.x + dx;
    y = e->joueur.pos.y + dy;
    if (!est_dans_plateau(x, y)) {
        return;
    }
    type = e->niveau.plateau[y][x];
    /* Les blocs solides bloquent le joueur ; les pièges, eux, lui font perdre une vie. */
    if (type == BLOC_INVINCIBLE || type == BLOC_CASSABLE) {
        return;
    }
    if (type == BLOC_POUSSABLE || type == BLOC_FLECHE) {
        Position bloc = {x, y};

        if (pousser_bloc(&e->niveau, bloc, dx, dy) == 0) {
            return;
        }
    } else if (type == BLOC_PIEGE) {
        e->anciennePosJoueur = e->joueur.pos;
        e->joueur.pos.x = x;
        e->joueur.pos.y = y;
        e->viePerdue = 1;
        return;
    } else if (type == BLOC_TEMPORAIRE && e->bloc5Visible != 0) {
        return;
    }
    e->anciennePosJoueur = e->joueur.pos;
    e->joueur.pos.x = x;
    e->joueur.pos.y = y;
    if (type == OISEAU) {
        e->niveau.plateau[y][x] = VIDE;
        --e->niveau.oiseauxRestants;
        ++e->joueur.oiseauxRecuperes;
    }
}

/* Casse le bloc cassable situé devant Snoopy, dans sa direction actuelle. */
int casser_bloc(EtatPartie *e)
{
    /* L'ordre des tableaux correspond aux valeurs DIR_HAUT à DIR_DROITE. */
    static const int dx[4] = {0, 0, -1, 1};
    static const int dy[4] = {-1, 1, 0, 0};
    int direction;
    int x;
    int y;

    if (e == NULL || e->enPause != 0 || e->joueur.direction < 0 ||
        e->joueur.direction > 3) {
        return 0;
    }
    direction = e->joueur.direction;
    x = e->joueur.pos.x + dx[direction];
    y = e->joueur.pos.y + dy[direction];
    if (!est_dans_plateau(x, y) || e->niveau.plateau[y][x] != BLOC_CASSABLE) {
        return 0;
    }
    e->niveau.plateau[y][x] = VIDE;
    return 1;
}
