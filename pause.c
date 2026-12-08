/* =====================================================================
 * pause.c : Mode pause
 * Proprietaire : M4
 * Les prototypes (avec parametres IN/OUT) sont commentes dans pause.h.
 *
 * Un seul indicateur : partie->timer.en_pause. C'est jeu.c (M1) qui le
 * teste pour figer Snoopy et la balle ; ici on s'occupe du timer.
 * ===================================================================== */

#include "pause.h"
#include "temps.h"

void activer_pause(Partie *partie)
{
    if (!partie->timer.en_pause)
    {
        pause_timer(&partie->timer);
    }
}

void desactiver_pause(Partie *partie)
{
    if (partie->timer.en_pause)
    {
        /* On repart du temps memorise pendant la pause. */
        reprendre_timer(&partie->timer, partie->timer.fige);
    }
}

int jeu_en_pause(const Partie *partie)
{
    return partie->timer.en_pause ? 1 : 0;
}
