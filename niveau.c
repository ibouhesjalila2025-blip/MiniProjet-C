/* =====================================================================
 * niveau.c : Chargement du niveau et acces a la grille
 * Proprietaire : M2
 * Les prototypes (avec parametres IN/OUT) sont commentes dans niveau.h.
 * Squelette : les fonctions marquees TODO sont a ecrire.
 * ===================================================================== */

#include "niveau.h"

int charger_niveau(Niveau *niveau, int numero)
{
    /* TODO */
    (void)niveau;
    (void)numero;
    return 0;
}

void reinitialiser_niveau(Partie *partie)
{
    /* TODO */
    (void)partie;
}

void trouver_positions(Partie *partie)
{
    /* TODO */
    (void)partie;
}

int niveau_resolu(const Partie *partie)
{
    /* TODO */
    (void)partie;
    return 0;
}

int compter_oiseaux(const Niveau *niveau)
{
    /* TODO */
    (void)niveau;
    return 0;
}

int case_valide(Position p)
{
    /* TODO */
    (void)p;
    return 0;
}

TypeCase lire_case(const Niveau *niveau, Position p)
{
    /* TODO */
    (void)niveau;
    (void)p;
    return CASE_VIDE;
}

void modifier_case(Niveau *niveau, Position p, TypeCase valeur)
{
    /* TODO */
    (void)niveau;
    (void)p;
    (void)valeur;
}
