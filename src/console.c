#define _POSIX_C_SOURCE 200809L
/* Adaptation des entrées, couleurs et commandes d'écran à chaque système. */
#include "console.h"

#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>

static HANDLE sortieConsole;
static WORD attributInitial;
#else
#include <sys/select.h>
#include <sys/time.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

static struct termios terminalInitial;
static int terminalModifie;
#endif

static int terminalPret;

/* Prépare l'entrée clavier sans ligne sous POSIX ou configure la console Windows. */
int console_initialiser(void)
{
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO infos;

    sortieConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    if (sortieConsole == INVALID_HANDLE_VALUE) {
        return 0;
    }
    if (GetConsoleScreenBufferInfo(sortieConsole, &infos) != 0) {
        attributInitial = infos.wAttributes;
    } else {
        attributInitial = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
    }
    SetConsoleOutputCP(850);
    terminalPret = 1;
#else
    /* Le mode sans ligne permet de lire les touches sans attendre Entrée. */
    if (isatty(STDIN_FILENO) != 0 && tcgetattr(STDIN_FILENO, &terminalInitial) == 0) {
        struct termios modeBrut = terminalInitial;

        modeBrut.c_lflag &= (tcflag_t) ~(ICANON | ECHO);
        modeBrut.c_cc[VMIN] = 0;
        modeBrut.c_cc[VTIME] = 0;
        if (tcsetattr(STDIN_FILENO, TCSANOW, &modeBrut) != 0) {
            return 0;
        }
        terminalModifie = 1;
    }
    terminalPret = 1;
#endif
    return 1;
}
/* Restaure les paramètres de terminal enregistrés à l'initialisation. */
void console_fermer(void)
{
#ifndef _WIN32
    if (terminalModifie != 0) {
        (void)tcsetattr(STDIN_FILENO, TCSANOW, &terminalInitial);
        terminalModifie = 0;
    }
#else
    if (sortieConsole != NULL && sortieConsole != INVALID_HANDLE_VALUE) {
        (void)SetConsoleTextAttribute(sortieConsole, attributInitial);
    }
#endif
    terminalPret = 0;
}

#ifndef _WIN32
/* Attend brièvement la suite d'une séquence ANSI, utilisée par les flèches. */
static int caractere_disponible(int attenteUs)
{
    fd_set lecteurs;
    struct timeval delai;

    FD_ZERO(&lecteurs);
    FD_SET(STDIN_FILENO, &lecteurs);
    delai.tv_sec = attenteUs / 1000000;
    delai.tv_usec = attenteUs % 1000000;
    return select(STDIN_FILENO + 1, &lecteurs, NULL, NULL, &delai) > 0;
}
#endif

/* Retourne immédiatement la touche disponible, ou zéro si le clavier est inactif. */
int console_lire_touche(void)
{
    if (terminalPret == 0) {
        return 0;
    }
#ifdef _WIN32
    if (_kbhit() == 0) {
        return 0;
    }
    {
        int touche = _getch();

        if (touche == 0 || touche == 224) {
            int fleche = _getch();

            if (fleche == 72) {
                return TOUCHE_HAUT;
            }
            if (fleche == 80) {
                return TOUCHE_BAS;
            }
            if (fleche == 75) {
                return TOUCHE_GAUCHE;
            }
            if (fleche == 77) {
                return TOUCHE_DROITE;
            }
            if (fleche == 60) {
                return TOUCHE_F2;
            }
            return 0;
        }
        return touche;
    }
#else
    {
        unsigned char caractere;

        /* Les flèches arrivent sous forme de séquences d'échappement ESC [ lettre. */
        if (read(STDIN_FILENO, &caractere, 1) != 1) {
            return 0;
        }
        if (caractere != 27) {
            return (int)caractere;
        }
        if (caractere_disponible(20000) == 0 ||
            read(STDIN_FILENO, &caractere, 1) != 1 || caractere != '[') {
            return 27;
        }
        if (read(STDIN_FILENO, &caractere, 1) != 1) {
            return 27;
        }
        switch (caractere) {
        case 'A': return TOUCHE_HAUT;
        case 'B': return TOUCHE_BAS;
        case 'C': return TOUCHE_DROITE;
        case 'D': return TOUCHE_GAUCHE;
        default: return 0;
        }
    }
#endif
}

/* Lit une ligne en mode texte puis réactive la lecture directe des touches. */
int console_lire_ligne(char *buffer, size_t taille)
{
    if (buffer == NULL || taille == 0U) {
        return 0;
    }
#ifndef _WIN32
    /* Les saisies de texte utilisent le mode normal avec écho et validation par Entrée. */
    if (terminalModifie != 0) {
        (void)tcsetattr(STDIN_FILENO, TCSANOW, &terminalInitial);
        terminalModifie = 0;
    }
#endif

    if (fgets(buffer, (int)taille, stdin) == NULL) {
        buffer[0] = '\0';
        (void)console_initialiser();
        return 0;
    }
    buffer[strcspn(buffer, "\r\n")] = '\0';
    (void)console_initialiser();
    return 1;
}

/* Efface l'écran avec l'API Windows ou la séquence ANSI du terminal. */
void console_effacer(void)
{
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO infos;
    DWORD ecrits;
    DWORD taille;
    COORD origine = {0, 0};

    if (GetConsoleScreenBufferInfo(sortieConsole, &infos) != 0) {
        taille = (DWORD)(infos.dwSize.X * infos.dwSize.Y);
        (void)FillConsoleOutputCharacterA(sortieConsole, ' ', taille, origine, &ecrits);
        (void)FillConsoleOutputAttribute(sortieConsole, attributInitial, taille, origine, &ecrits);
        (void)SetConsoleCursorPosition(sortieConsole, origine);
    }
#else
    /* Les terminaux compatibles ANSI interprètent cette séquence comme un effacement. */
    (void)fputs("\033[2J\033[H", stdout);
#endif
    (void)fflush(stdout);
}

/* Déplace le curseur à la colonne x et à la ligne y, à partir de zéro. */
void console_positionner(int x, int y)
{
#ifdef _WIN32
    COORD position;

    position.X = (SHORT)x;
    position.Y = (SHORT)y;
    (void)SetConsoleCursorPosition(sortieConsole, position);
#else
    (void)printf("\033[%d;%dH", y + 1, x + 1);
#endif
}

/* Applique l'une des huit couleurs standard du terminal. */
void console_couleur(int couleur)
{
    static const int couleursAnsi[8] = {30, 31, 32, 33, 34, 35, 36, 37};

    int index = couleur;

    if (index < 0 || index > 7) {
        index = 7;
    }

#ifdef _WIN32
    {
        static const WORD couleursWindows[8] = {
            0, FOREGROUND_RED, FOREGROUND_GREEN,
            FOREGROUND_RED | FOREGROUND_GREEN, FOREGROUND_BLUE,
            FOREGROUND_RED | FOREGROUND_BLUE, FOREGROUND_GREEN | FOREGROUND_BLUE,
            FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE
        };
        (void)SetConsoleTextAttribute(sortieConsole, couleursWindows[index]);
    }
#else
    (void)printf("\033[%dm", couleursAnsi[index]);
#endif
}

/* Attend la durée demandée sans occuper la boucle avec une attente active. */
void console_pause_ms(unsigned int ms)
{
#ifdef _WIN32
    Sleep(ms);
#else
    struct timeval delai;

    delai.tv_sec = (time_t)(ms / 1000U);
    delai.tv_usec = (suseconds_t)((ms % 1000U) * 1000U);
    (void)select(0, NULL, NULL, NULL, &delai);
#endif
}

/* Lit une horloge monotone et convertit son résultat en millisecondes. */
uint64_t console_temps_ms(void)
{
#ifdef _WIN32
    return (uint64_t)GetTickCount64();
#else
    struct timespec maintenant;

    /* Une horloge monotone ne recule pas si l'heure système est modifiée. */
    if (clock_gettime(CLOCK_MONOTONIC, &maintenant) != 0) {
        perror("clock_gettime");
        return 0U;
    }
    return (uint64_t)maintenant.tv_sec * UINT64_C(1000) +
           (uint64_t)maintenant.tv_nsec / UINT64_C(1000000);
#endif
}
