/* Déplacement des blocs et alternance d'apparition des blocs temporaires. */
#include "blocks.h"

/* Les cases hors du plateau ne peuvent pas accueillir de bloc. */
static int est_dans_plateau(int x, int y)
{
    return x >= 0 && x < NB_COLONNES && y >= 0 && y < NB_LIGNES;
}

/* Seules les cases vides peuvent recevoir un bloc en mouvement. */
static int case_libre(const Niveau *n, int x, int y)
{
    int type;

    if (!est_dans_plateau(x, y)) {
        return 0;
    }
    type = n->plateau[y][x];
    return type == VIDE;
}

/* Chaque direction possède un bit pour mémoriser les poussées déjà utilisées. */
static unsigned char bit_direction(int dx, int dy)
{
    if (dx == 0 && dy == -1) {
        return (unsigned char)(1U << DIR_HAUT);
    }
    if (dx == 0 && dy == 1) {
        return (unsigned char)(1U << DIR_BAS);
    }
    if (dx == -1 && dy == 0) {
        return (unsigned char)(1U << DIR_GAUCHE);
    }
    if (dx == 1 && dy == 0) {
        return (unsigned char)(1U << DIR_DROITE);
    }
    return 0U;
}

/* Déplace un bloc d'une case si la destination et la règle du bloc le permettent. */
int pousser_bloc(Niveau *n, Position bloc, int dx, int dy)
{
    int nx = bloc.x + dx;
    int ny = bloc.y + dy;
    int type;

    if (n == NULL ||
        !((dx == 0 && (dy == -1 || dy == 1)) ||
          (dy == 0 && (dx == -1 || dx == 1))) ||
        !est_dans_plateau(bloc.x, bloc.y) ||
        !est_dans_plateau(nx, ny)) {
        return 0;
    }
    type = n->plateau[bloc.y][bloc.x];
    if ((type != BLOC_POUSSABLE && type != BLOC_FLECHE) ||
        !case_libre(n, nx, ny)) {
        return 0;
    }
    /* Un bloc poussable ne peut être déplacé qu'une fois dans chaque direction. */
    if (type == BLOC_POUSSABLE) {
        unsigned char bit = bit_direction(dx, dy);

        if (bit == 0U || (n->directionsPoussees[bloc.y][bloc.x] & bit) != 0U) {
            return 0;
        }
        n->directionsPoussees[bloc.y][bloc.x] =
            (unsigned char)(n->directionsPoussees[bloc.y][bloc.x] | bit);
    }
    n->plateau[ny][nx] = type;
    n->plateau[bloc.y][bloc.x] = VIDE;
    /* Un bloc flèche glisse ensuite dans sa propre direction, pas celle du joueur. */
    if (type == BLOC_FLECHE) {
        int direction = n->directionsFleches[bloc.y][bloc.x];

        n->directionsFleches[ny][nx] = direction;
        glisser_bloc_auto(n, (Position){nx, ny},
                          direction == DIR_GAUCHE ? -1 : direction == DIR_DROITE ? 1 : 0,
                          direction == DIR_HAUT ? -1 : direction == DIR_BAS ? 1 : 0);
    } else {
        n->directionsPoussees[ny][nx] = n->directionsPoussees[bloc.y][bloc.x];
        n->directionsPoussees[bloc.y][bloc.x] = 0U;
    }
    return 1;
}

/* Fait avancer un bloc flèche jusqu'à ce qu'une case ne soit plus libre. */
void glisser_bloc_auto(Niveau *n, Position bloc, int dx, int dy)
{
    int x;
    int y;
    int type;
    int direction;

    if (n == NULL ||
        !((dx == 0 && (dy == -1 || dy == 1)) ||
          (dy == 0 && (dx == -1 || dx == 1))) ||
        !est_dans_plateau(bloc.x, bloc.y)) {
        return;
    }
    type = n->plateau[bloc.y][bloc.x];
    direction = n->directionsFleches[bloc.y][bloc.x];
    if (type != BLOC_FLECHE) {
        return;
    }
    x = bloc.x;
    y = bloc.y;
    /* Le bloc s'arrête juste avant le premier obstacle ou le bord du plateau. */
    while (case_libre(n, x + dx, y + dy)) {
        n->plateau[y][x] = VIDE;
        x += dx;
        y += dy;
        n->plateau[y][x] = BLOC_FLECHE;
        n->directionsFleches[y][x] = direction;
    }
}

/* Alterne l'état visible des blocs temporaires toutes les trois secondes. */
void mettre_a_jour_blocs(EtatPartie *e, uint64_t maintenantMs)
{
    if (e == NULL || e->enPause != 0 ||
        maintenantMs - e->dernierTickBlocMs < DELAI_BLOC_TEMPORAIRE_MS) {
        return;
    }
    /* Une seule alternance est appliquée par mise à jour, jamais pendant la pause. */
    e->dernierTickBlocMs = maintenantMs;
    e->bloc5Visible = e->bloc5Visible == 0 ? 1 : 0;
    e->niveau.blocsTemporairesVisibles = e->bloc5Visible;
}
