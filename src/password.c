#include "password.h"
#include "types.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

static const char *const motsDePasse[NB_NIVEAUX] = {
    "SNO1", "SNO2", "SNO3", "SNO4"
};

int generer_mot_de_passe(int niveau, char *out, size_t tailleOut)
{
    size_t longueur;

    if (niveau < 1 || niveau > NB_NIVEAUX || out == NULL) {
        return 0;
    }
    longueur = strlen(motsDePasse[niveau - 1]);
    if (tailleOut <= longueur) {
        return 0;
    }
    (void)snprintf(out, tailleOut, "%s", motsDePasse[niveau - 1]);
    return 1;
}

int niveau_depuis_mot_de_passe(const char *mdp)
{
    int niveau;
    size_t i;

    if (mdp == NULL) {
        return 0;
    }
    for (niveau = 1; niveau <= NB_NIVEAUX; ++niveau) {
        const char *attendu = motsDePasse[niveau - 1];

        if (strlen(mdp) != strlen(attendu)) {
            continue;
        }
        for (i = 0; mdp[i] != '\0'; ++i) {
            if (toupper((unsigned char)mdp[i]) != attendu[i]) {
                break;
            }
        }
        if (mdp[i] == '\0') {
            return niveau;
        }
    }
    return 0;
}
