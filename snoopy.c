/* =====================================================================
 * snoopy.c : Deplacement et collisions de Snoopy
 * Proprietaire : M2
 * Les prototypes (avec parametres IN/OUT) sont commentes dans snoopy.h.
 * ===================================================================== */

#include "snoopy.h"
#include "niveau.h"
#include "blocs.h"

void init_snoopy(Snoopy *snoopy, Position depart)
{
    snoopy->position = depart;
    snoopy->oiseaux_recuperes = 0;
    snoopy->invincible = 0;
    snoopy->vivant = 1;
}

int verifier_collision(const Niveau *niveau, Position cible)
{
    TypeCase type;

    if (!case_valide(cible))
    {
        return 1; /* hors plateau */
    }
    type = lire_case(niveau, cible);
    switch (type)
    {
    case CASE_CASSABLE:
    case CASE_FLECHE:
    case CASE_INVINCIBLE:
    case CASE_POUSSABLE:
        return 1; /* bloc non traversable */
    case CASE_DISPARAIT:
        /* etat_blocs = 1 : le bloc est visible, donc il bloque */
        return niveau->etat_blocs[cible.ligne][cible.colonne];
    default:
        return 0; /* vide, oiseau, piege : on peut entrer */
    }
}

int ramasser_oiseau(Partie *partie, Position p)
{
    if (lire_case(&partie->niveau, p) == CASE_OISEAU)
    {
        modifier_case(&partie->niveau, p, CASE_VIDE);
        partie->snoopy.oiseaux_recuperes++;
        return 1;
    }
    return 0;
}
//
void snoopy_mort(Partie *partie)
{
    partie->snoopy.vivant = 0;
}

//
int deplacer_snoopy(Partie *partie, int dl, int dc)
{
    Position cible;
    TypeCase type;

    cible.ligne = partie->snoopy.position.ligne + dl;
    cible.colonne = partie->snoopy.position.colonne + dc;

    if (!case_valide(cible))
    {
        return RES_BLOQUE; /* Snoopy ne sort pas du plateau */
    }
    type = lire_case(&partie->niveau, cible);

    if (type == CASE_PIEGE)
    {
        if (gerer_bloc_piege(partie) == RES_MORT)
        {
            return RES_MORT; /* si Snoopy est invincible, il traverse */
        }
    }
    else if (type == CASE_POUSSABLE)
    {
        /* le bloc doit liberer la case : gerer_bloc_poussable la met a CASE_VIDE */
        if (gerer_bloc_poussable(partie, cible, dl, dc) != RES_OK)
        {
            return RES_BLOQUE;
        }
    }
    else if (type == CASE_FLECHE)
    {
        if (gerer_bloc_fleche(partie, cible, dl, dc) != RES_OK)
        {
            return RES_BLOQUE;
        }
    }
    else if (verifier_collision(&partie->niveau, cible))
    {
        return RES_BLOQUE; /* mur, bloc cassable, bloc invincible... */
    }

    partie->snoopy.position = cible;
    if (ramasser_oiseau(partie, cible))
    {
        return RES_OISEAU;
    }
    return RES_OK;
}