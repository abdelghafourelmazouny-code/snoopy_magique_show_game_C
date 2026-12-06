/* Déplacement des balles et détection des collisions, y compris les croisements. */
#include "ball.h"

/* Compare des coordonnées sans dépendre de l'ordre des axes. */
static int meme_position(Position a, Position b)
{
    return a.x == b.x && a.y == b.y;
}

/* Classe trois points : 0 s'ils sont alignés, sinon selon leur orientation. */
static int orientations(Position a, Position b, Position c)
{
    long long valeur = (long long)(b.y - a.y) * (c.x - b.x) -
                       (long long)(b.x - a.x) * (c.y - b.y);

    if (valeur == 0) {
        return 0;
    }
    return valeur > 0 ? 1 : 2;
}

/* Vérifie si un point aligné se trouve entre les deux extrémités du segment. */
static int sur_segment(Position a, Position b, Position c)
{
    return b.x <= (a.x > c.x ? a.x : c.x) &&
           b.x >= (a.x < c.x ? a.x : c.x) &&
           b.y <= (a.y > c.y ? a.y : c.y) &&
           b.y >= (a.y < c.y ? a.y : c.y);
}

/* Détecte aussi les contacts aux extrémités et les segments colinéaires. */
static int segments_se_croisent(Position p1, Position q1, Position p2, Position q2)
{
    int o1 = orientations(p1, q1, p2);
    int o2 = orientations(p1, q1, q2);
    int o3 = orientations(p2, q2, p1);
    int o4 = orientations(p2, q2, q1);

    if (o1 != o2 && o3 != o4) {
        return 1;
    }
    return (o1 == 0 && sur_segment(p1, p2, q1)) ||
           (o2 == 0 && sur_segment(p1, q2, q1)) ||
           (o3 == 0 && sur_segment(p2, p1, q2)) ||
           (o4 == 0 && sur_segment(p2, q1, q2));
}

/* Avance d'une case en diagonale ; chaque axe rebondit indépendamment sur un bord. */
void deplacer_balle(Niveau *n, Balle *b)
{
    int nx;
    int ny;

    if (n == NULL || b == NULL) {
        return;
    }
    nx = b->pos.x + b->dx;
    ny = b->pos.y + b->dy;
    if (nx < 0 || nx >= NB_COLONNES) {
        b->dx = -b->dx;
        nx = b->pos.x + b->dx;
    }
    if (ny < 0 || ny >= NB_LIGNES) {
        b->dy = -b->dy;
        ny = b->pos.y + b->dy;
    }
    b->pos.x = nx;
    b->pos.y = ny;
}

/* Le test des trajectoires évite que Snoopy et une balle se croisent entre deux ticks. */
int detecter_collision(const EtatPartie *e)
{
    int i;

    if (e == NULL) {
        return 0;
    }
    for (i = 0; i < e->niveau.nbBalles; ++i) {
        Position actuelle = e->niveau.balles[i].pos;

        if (meme_position(actuelle, e->joueur.pos) != 0) {
            return 1;
        }
        if (e->collisionHistoriqueValide != 0 &&
            segments_se_croisent(e->anciennesPositionsBalles[i], actuelle,
                                 e->anciennePosJoueur, e->joueur.pos) != 0) {
            return 1;
        }
    }
    return 0;
}
