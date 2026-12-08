/* =====================================================================
 * temps.c : Chronometre du niveau
 * Proprietaire : M4
 * Les prototypes (avec parametres IN/OUT) sont commentes dans temps.h.
 *
 * Principe : on ne decremente pas un compteur a la main. On memorise
 * l'heure de depart (instant_depart) et on recalcule le temps restant
 * a chaque appel de maj_timer :
 *     temps_restant = TEMPS_MAX - (heure_actuelle - instant_depart)
 * A la reprise (apres pause ou chargement), instant_depart est "recale"
 * pour que le calcul redonne exactement le temps restant voulu.
 * ===================================================================== */

#include <time.h>
#include "temps.h"

void init_timer(Timer *timer)
{
    timer->temps_restant = TEMPS_MAX;
    timer->instant_depart = time(NULL);
    timer->en_pause = 0;
    timer->fige = TEMPS_MAX;
}

void maj_timer(Timer *timer)
{
    long ecoule;

    /* En pause, le temps ne s'ecoule pas : on ne change rien. */
    if (timer->en_pause)
    {
        return;
    }

    ecoule = (long)(time(NULL) - timer->instant_depart);
    timer->temps_restant = TEMPS_MAX - (int)ecoule;

    /* Le temps restant ne descend jamais sous 0. */
    if (timer->temps_restant < 0)
    {
        timer->temps_restant = 0;
    }
}

int temps_ecoule(const Timer *timer)
{
    return (timer->temps_restant <= 0) ? 1 : 0;
}

void pause_timer(Timer *timer)
{
    if (timer->en_pause)
    {
        return; /* deja en pause : on garde le temps deja fige */
    }

    maj_timer(timer);                    /* dernier calcul avant l'arret */
    timer->fige = timer->temps_restant;  /* on memorise le temps restant */
    timer->en_pause = 1;
}

void reprendre_timer(Timer *timer, int temps_restant)
{
    if (temps_restant < 0)
    {
        temps_restant = 0;
    }
    if (temps_restant > TEMPS_MAX)
    {
        temps_restant = TEMPS_MAX;
    }

    timer->temps_restant = temps_restant;
    timer->fige = temps_restant;
    timer->en_pause = 0;

    /* Recalage : comme si le niveau avait demarre il y a
     * (TEMPS_MAX - temps_restant) secondes. */
    timer->instant_depart = time(NULL) - (time_t)(TEMPS_MAX - temps_restant);
}

int temps_en_unites(const Timer *timer)
{
    if (timer->temps_restant <= 0)
    {
        return 0;
    }
    /* Arrondi au-dessus : 1 seconde restante = encore 1 case allumee. */
    return (timer->temps_restant + SEC_PAR_UNITE - 1) / SEC_PAR_UNITE;
}
