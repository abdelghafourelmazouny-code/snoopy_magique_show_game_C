#ifndef TYPES_H
#define TYPES_H

#include <stddef.h>
#include <stdint.h>

#define NB_LIGNES 10
#define NB_COLONNES 20
#define MAX_BALLES 2
#define NB_NIVEAUX 4
#define TEMPS_NIVEAU_SECONDES 120
#define VIES_INITIAL 3
#define SCORE_PAR_SECONDE_RESTANTE 100
#define DELAI_BALLE_MS UINT64_C(250)
#define DELAI_BLOC_TEMPORAIRE_MS UINT64_C(3000)

typedef enum {
    VIDE = 0,
    BLOC_CASSABLE = 1,
    BLOC_FLECHE = 2,
    BLOC_PIEGE = 3,
    BLOC_INVINCIBLE = 4,
    BLOC_TEMPORAIRE = 5,
    BLOC_POUSSABLE = 6,
    SNOOPY = 7,
    BALLE = 8,
    OISEAU = 9
} TypeCase;

typedef enum {
    DIR_HAUT = 0,
    DIR_BAS = 1,
    DIR_GAUCHE = 2,
    DIR_DROITE = 3
} Direction;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int dx;
    int dy;
} Balle;

typedef struct {
    Position pos;
    int vies;
    int score;
    int oiseauxRecuperes;
    int invincible;
    int direction;
} Joueur;

typedef struct {
    int numero;
    int plateau[NB_LIGNES][NB_COLONNES];
    int directionsFleches[NB_LIGNES][NB_COLONNES];
    unsigned char directionsPoussees[NB_LIGNES][NB_COLONNES];
    Position departJoueur;
    Balle balles[MAX_BALLES];
    int nbBalles;
    int oiseauxRestants;
    int blocsTemporairesVisibles;
} Niveau;

typedef struct {
    Niveau niveau;
    Joueur joueur;
    int tempsRestant;
    int enPause;
    int enCours;
    int bloc5Visible;
    uint64_t dernierTickTimerMs;
    uint64_t dernierTickBalleMs;
    uint64_t dernierTickBlocMs;
    uint64_t instantPauseMs;
    Position anciennePosJoueur;
    Position anciennesPositionsBalles[MAX_BALLES];
    int collisionHistoriqueValide;
    int viePerdue;
} EtatPartie;

typedef enum {
    MENU_NOUVELLE_PARTIE = 1,
    MENU_CHARGER_PARTIE,
    MENU_MOT_DE_PASSE,
    MENU_SCORES,
    MENU_REGLES,
    MENU_QUITTER
} ChoixMenu;

#endif
