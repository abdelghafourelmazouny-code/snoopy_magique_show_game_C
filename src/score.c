#include "score.h"

#include "console.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SCORES 128
#define TAILLE_NOM 32

typedef struct {
    char nom[TAILLE_NOM];
    int score;
} EntreeScore;

static int nom_valide(const char *nom)
{
    size_t i;

    if (nom == NULL || nom[0] == '\0' || strlen(nom) >= TAILLE_NOM) {
        return 0;
    }
    for (i = 0; nom[i] != '\0'; ++i) {
        if (!isalnum((unsigned char)nom[i]) && nom[i] != '_' && nom[i] != '-') {
            return 0;
        }
    }
    return 1;
}

static int comparer_scores(const void *gauche, const void *droite)
{
    const EntreeScore *a = (const EntreeScore *)gauche;
    const EntreeScore *b = (const EntreeScore *)droite;

    if (a->score < b->score) {
        return 1;
    }
    if (a->score > b->score) {
        return -1;
    }
    return strcmp(a->nom, b->nom);
}

static size_t charger_scores(EntreeScore scores[MAX_SCORES])
{
    FILE *flux = fopen("data/scores.txt", "r");
    size_t nombre = 0U;

    if (flux == NULL) {
        return 0U;
    }
    while (nombre < MAX_SCORES) {
        char nom[TAILLE_NOM];
        int score;

        if (fscanf(flux, "%31[^|]|%d\n", nom, &score) != 2) {
            break;
        }
        if (nom_valide(nom) != 0 && score >= 0) {
            (void)snprintf(scores[nombre].nom, sizeof(scores[nombre].nom), "%s", nom);
            scores[nombre].score = score;
            ++nombre;
        }
    }
    (void)fclose(flux);
    return nombre;
}

int enregistrer_score(const char *nom, int score)
{
    EntreeScore scores[MAX_SCORES];
    size_t nombre;
    FILE *flux;

    if (nom_valide(nom) == 0 || score < 0) {
        return 0;
    }
    nombre = charger_scores(scores);
    if (nombre >= MAX_SCORES) {
        --nombre;
    } else {
        ++nombre;
    }
    (void)snprintf(scores[nombre - 1U].nom, sizeof(scores[nombre - 1U].nom), "%s", nom);
    scores[nombre - 1U].score = score;
    qsort(scores, nombre, sizeof(scores[0]), comparer_scores);
    flux = fopen("data/scores.txt", "w");
    if (flux == NULL) {
        return 0;
    }
    {
        size_t i;

        for (i = 0U; i < nombre; ++i) {
            if (fprintf(flux, "%s|%d\n", scores[i].nom, scores[i].score) < 0) {
                (void)fclose(flux);
                return 0;
            }
        }
    }
    return fclose(flux) == 0;
}

void afficher_scores(void)
{
    EntreeScore scores[MAX_SCORES];
    size_t nombre = charger_scores(scores);
    size_t i;

    console_effacer();
    (void)puts("MEILLEURS SCORES\n");
    if (nombre == 0U) {
        (void)puts("Aucun score enregistre.");
    }
    qsort(scores, nombre, sizeof(scores[0]), comparer_scores);
    for (i = 0U; i < nombre && i < 10U; ++i) {
        (void)printf("%2zu. %-20s %d\n", i + 1U, scores[i].nom, scores[i].score);
    }
    (void)puts("\nAppuyez sur une touche pour revenir au menu.");
    while (console_lire_touche() == 0) {
        console_pause_ms(20U);
    }
}
