/* =====================================================================
 * balle.c : Mouvement et rebonds de la balle
 * Proprietaire : M2
 * Les prototypes (avec parametres IN/OUT) sont commentes dans balle.h.
 * La balle va en diagonale, rebondit sur les bords du plateau,
    et traverse tous les blocs.
 * ===================================================================== */

#include "balle.h"

void init_balle(Balle *balle, Position depart)
{
    balle->position = depart;
    balle->dir_ligne = 1; /* diagonale de depart : bas-droite */
    balle->dir_colonne = 1;
    balle->gelee = 0;
}

//
void rebondir(Balle *balle)
{
    int suivante_l = balle->position.ligne + balle->dir_ligne;
    int suivante_c = balle->position.colonne + balle->dir_colonne;

    /* si la prochaine case sort du plateau, on inverse la direction */
    if (suivante_l < 0 || suivante_l >= NB_LIGNES)
    {
        balle->dir_ligne = -balle->dir_ligne;
    }
    if (suivante_c < 0 || suivante_c >= NB_COLONNES)
    {
        balle->dir_colonne = -balle->dir_colonne;
    }
}

//
void deplacer_balle(Partie *partie)
{
    Balle *b = &partie->balle;

    if (b->gelee || partie->timer.en_pause)
    {
        return; /* balle figee ou jeu en pause */
    }
    rebondir(b); /* corrige la direction si on touche un bord */
    b->position.ligne += b->dir_ligne;
    b->position.colonne += b->dir_colonne;
}

int collision_balle_snoopy(const Balle *balle, const Snoopy *snoopy)
{
    return balle->position.ligne == snoopy->position.ligne && balle->position.colonne == snoopy->position.colonne;
}

void geler_balle(Balle *balle, int gelee)
{
    balle->gelee = gelee;
}