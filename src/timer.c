/* Gestion du compte à rebours avec une horloge monotone et des pauses. */
#include "timer.h"

/* Soustrait du temps uniquement les secondes entières écoulées depuis le dernier tick. */
void mettre_a_jour_timer(EtatPartie *e, uint64_t maintenantMs)
{
    uint64_t secondes;

    if (e == NULL || e->enPause != 0 || e->enCours == 0) {
        return;
    }
    if (e->dernierTickTimerMs == 0U) {
        e->dernierTickTimerMs = maintenantMs;
        return;
    }
    /* Les fractions de seconde restent accumulées entre deux mises à jour. */
    secondes = (maintenantMs - e->dernierTickTimerMs) / UINT64_C(1000);
    if (secondes > 0U) {
        if (secondes >= (uint64_t)e->tempsRestant) {
            e->tempsRestant = 0;
        } else {
            e->tempsRestant -= (int)secondes;
        }
        e->dernierTickTimerMs += secondes * UINT64_C(1000);
    }
}

/* Bascule la pause ; à la reprise, décale les horloges pour neutraliser sa durée. */
void basculer_pause(EtatPartie *e, uint64_t maintenantMs)
{
    if (e == NULL || e->enCours == 0) {
        return;
    }
    if (e->enPause == 0) {
        e->enPause = 1;
        e->instantPauseMs = maintenantMs;
    } else {
        uint64_t dureePause = maintenantMs - e->instantPauseMs;

        /* Décale les horloges pour que ni le temps, ni les balles ne progressent en pause. */
        e->enPause = 0;
        e->dernierTickTimerMs += dureePause;
        e->dernierTickBalleMs += dureePause;
        e->dernierTickBlocMs += dureePause;
    }
}
