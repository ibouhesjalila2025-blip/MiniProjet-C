/* =====================================================================
 * blocs.c : Logique de tous les blocs
 * Proprietaire : M3 (cassable, poussable, invincible) et M4 (fleche, piege, disparition)
 * Les prototypes (avec parametres IN/OUT) sont commentes dans blocs.h.
 * Squelette : les fonctions marquees TODO sont a ecrire.
 * ===================================================================== */

#include "blocs.h"

int gerer_bloc_cassable(Partie *partie, Position bloc)
{
    /* TODO */
    (void)partie;
    (void)bloc;
    return 0;
}

int gerer_bloc_poussable(Partie *partie, Position bloc, int dl, int dc)
{
    /* TODO */
    (void)partie;
    (void)bloc;
    (void)dl;
    (void)dc;
    return 0;
}

int gerer_bloc_fleche(Partie *partie, Position bloc, int dl, int dc)
{
    /* TODO */
    (void)partie;
    (void)bloc;
    (void)dl;
    (void)dc;
    return 0;
}

int gerer_bloc_piege(Partie *partie)
{
    /* TODO */
    (void)partie;
    return 0;
}

int gerer_bloc_invincible(void)
{
    /* TODO */
    return 0;
}

void gerer_bloc_disparition(Partie *partie)
{
    /* TODO */
    (void)partie;
}

void appliquer_bonus(Partie *partie, int bonus)
{
    /* TODO */
    (void)partie;
    (void)bonus;
}
