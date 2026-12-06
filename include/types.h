#ifndef TYPES_H
#define TYPES_H

/* Constantes partagées et structures qui décrivent l'état du jeu. */

#include <stddef.h>
#include <stdint.h>

/* Dimensions du plateau, limites du jeu et délais exprimés en millisecondes. */
#define NB_LIGNES 10
#define NB_COLONNES 20
#define MAX_BALLES 2
#define NB_NIVEAUX 4
#define TEMPS_NIVEAU_SECONDES 120
#define VIES_INITIAL 3
#define SCORE_PAR_SECONDE_RESTANTE 100
#define DELAI_BALLE_MS UINT64_C(250)
#define DELAI_BLOC_TEMPORAIRE_MS UINT64_C(3000)

/* Un enum nomme les codes numériques des cases au lieu d'utiliser des nombres bruts. */
typedef enum {
    VIDE = 0,             /* Case libre. */
    BLOC_CASSABLE = 1,    /* Bloc que Snoopy peut casser. */
    BLOC_FLECHE = 2,      /* Bloc qui glisse dans le sens de sa flèche. */
    BLOC_PIEGE = 3,       /* Case qui fait perdre une vie. */
    BLOC_INVINCIBLE = 4,  /* Bloc solide et immobile. */
    BLOC_TEMPORAIRE = 5,  /* Bloc traversable lorsqu'il est invisible. */
    BLOC_POUSSABLE = 6,   /* Bloc déplaçable une fois par direction. */
    SNOOPY = 7,           /* Position de départ, extraite au chargement. */
    BALLE = 8,            /* Position initiale, extraite au chargement. */
    OISEAU = 9            /* Objet à récupérer dans un coin du plateau. */
} TypeCase;

/* Directions utilisées par Snoopy, les blocs fléchés et les balles. */
typedef enum {
    DIR_HAUT = 0,   /* Vers la ligne précédente. */
    DIR_BAS = 1,    /* Vers la ligne suivante. */
    DIR_GAUCHE = 2, /* Vers la colonne précédente. */
    DIR_DROITE = 3  /* Vers la colonne suivante. */
} Direction;

typedef struct {
    /* x est la colonne et y la ligne, toutes deux à partir de zéro. */
    int x;
    int y;
} Position;

typedef struct {
    /* La balle avance d'une case par tick selon les deux signes de direction. */
    Position pos;
    int dx; /* Sens horizontal : -1 vers la gauche, +1 vers la droite. */
    int dy; /* Sens vertical : -1 vers le haut, +1 vers le bas. */
} Balle;

typedef struct {
    /* État du joueur conservé entre les niveaux et les sauvegardes. */
    Position pos;
    int vies;              /* Nombre de vies restantes. */
    int score;             /* Points accumulés. */
    int oiseauxRecuperes;  /* Nombre d'oiseaux ramassés dans le niveau courant. */
    int invincible;        /* Indique si le joueur bénéficie d'une invincibilité. */
    int direction;         /* Dernière direction prise, de type Direction. */
} Joueur;

typedef struct {
    /* Carte et éléments mobiles qui composent un niveau chargé. */
    int numero; /* Numéro du niveau, de 1 à NB_NIVEAUX. */
    int plateau[NB_LIGNES][NB_COLONNES]; /* Terrain et objets fixes. */
    int directionsFleches[NB_LIGNES][NB_COLONNES]; /* Direction des blocs fléchés. */
    unsigned char directionsPoussees[NB_LIGNES][NB_COLONNES]; /* Masque des poussées déjà faites. */
    Position departJoueur; /* Case de départ extraite de la carte. */
    Balle balles[MAX_BALLES]; /* Balles mobiles, conservées hors de la matrice. */
    int nbBalles; /* Nombre d'éléments valides dans balles. */
    int oiseauxRestants; /* Nombre d'oiseaux encore présents sur la carte. */
    int blocsTemporairesVisibles; /* État visuel courant des blocs temporaires. */
} Niveau;

typedef struct {
    /* État complet nécessaire à la boucle du jeu et à la sauvegarde. */
    Niveau niveau;
    Joueur joueur;
    int tempsRestant; /* Secondes restantes dans le niveau. */
    int enPause; /* Vrai si les horloges et les déplacements sont suspendus. */
    int enCours; /* Vrai tant que la boucle du niveau doit continuer. */
    int bloc5Visible; /* État des blocs temporaires pour le niveau courant. */
    uint64_t dernierTickTimerMs; /* Dernière mise à jour du compte à rebours. */
    uint64_t dernierTickBalleMs; /* Dernier déplacement des balles. */
    uint64_t dernierTickBlocMs; /* Dernière alternance des blocs temporaires. */
    uint64_t instantPauseMs; /* Heure monotone à laquelle la pause a commencé. */
    Position anciennePosJoueur; /* Position du joueur au tick précédent. */
    Position anciennesPositionsBalles[MAX_BALLES]; /* Positions précédentes des balles. */
    int collisionHistoriqueValide; /* Indique si les anciennes positions sont initialisées. */
    int viePerdue; /* Demande à la boucle de retirer une vie et recharger le niveau. */
} EtatPartie;

/* Valeurs retournées par le menu principal. */
typedef enum {
    MENU_NOUVELLE_PARTIE = 1, /* Démarrer au premier niveau. */
    MENU_CHARGER_PARTIE,      /* Reprendre une sauvegarde. */
    MENU_MOT_DE_PASSE,        /* Démarrer un niveau par son code. */
    MENU_SCORES,              /* Afficher les meilleurs scores. */
    MENU_REGLES,              /* Lire les règles du jeu. */
    MENU_QUITTER              /* Fermer le jeu. */
} ChoixMenu;

#endif
