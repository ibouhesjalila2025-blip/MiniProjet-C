/* =====================================================================
 * blocs.c : Logique de tous les blocs
 * Proprietaire : M3 (cassable, poussable, invincible) et M4 (fleche, piege, disparition)
 * Les prototypes (avec parametres IN/OUT) sont commentes dans blocs.h.
 * ===================================================================== */

#include "blocs.h"
#include "score.h" /* ajouter_vie (utilise par appliquer_bonus) */

/* Duree (en secondes) d'une phase visible OU cachee du bloc 5.
 * A deplacer dans config.h si l'equipe est d'accord. */
#ifndef PERIODE_DISPARITION
#define PERIODE_DISPARITION 5
#endif

/* Valeurs de etat_blocs pour un bloc de type 5. */
#define ETAT_BLOC_VISIBLE 1
#define ETAT_BLOC_CACHE 2

/* Position dans le plateau ? (1 = oui). Local a ce fichier pour ne pas
 * dependre de case_valide() de niveau.c (M2). */
static int dans_plateau(int ligne, int colonne)
{
    return (ligne >= 0 && ligne < NB_LIGNES && colonne >= 0 && colonne < NB_COLONNES);
}

/* ---------------------------------------------------------------------
 * gerer_bloc_cassable (M3)
 * Casse le bloc : la case devient vide, donc traversable. Aucun objet
 * n'est libere (consigne du sujet). jeu.c l'appelle quand le joueur
 * appuie sur la touche de casse devant un bloc cassable.
 * --------------------------------------------------------------------- */
int gerer_bloc_cassable(Partie *partie, Position bloc)
{
    /* Securite : la case doit etre dans le plateau ET contenir un bloc cassable. */
    if (!dans_plateau(bloc.ligne, bloc.colonne) ||
        partie->niveau.grille[bloc.ligne][bloc.colonne] != CASE_CASSABLE)
    {
        return RES_BLOQUE;
    }

    partie->niveau.grille[bloc.ligne][bloc.colonne] = CASE_VIDE;
    return RES_OK;
}

/* ---------------------------------------------------------------------
 * gerer_bloc_poussable (M3)
 * Pousse le bloc d'une case dans la direction (dl, dc), UNE SEULE FOIS.
 * Refuse si : le bloc a deja ete pousse, la case d'arrivee est hors du
 * plateau, ou elle n'est pas vide (autre bloc, oiseau, bloc 5 cache...).
 * Quand le bloc bouge, sa case d'origine devient vide : snoopy.c y fait
 * ensuite entrer Snoopy. L'indicateur deja_pousse suit le bloc.
 * --------------------------------------------------------------------- */
int gerer_bloc_poussable(Partie *partie, Position bloc, int dl, int dc)
{
    int l = bloc.ligne;
    int c = bloc.colonne;
    int nl = l + dl; /* case d'arrivee */
    int nc = c + dc;

    /* Securite : un bloc poussable doit bien etre a cet endroit, avec une vraie direction. */
    if (!dans_plateau(l, c) || partie->niveau.grille[l][c] != CASE_POUSSABLE || (dl == 0 && dc == 0))
    {
        return RES_BLOQUE;
    }
    /* Un bloc ne se pousse qu'une seule fois. */
    if (partie->niveau.deja_pousse[l][c])
    {
        return RES_BLOQUE;
    }
    /* Il ne sort jamais du plateau. */
    if (!dans_plateau(nl, nc))
    {
        return RES_BLOQUE;
    }
    /* La case d'arrivee doit etre vide (et ne pas cacher un bloc 5 qui va reapparaitre).
     * La balle traverse tout : on ne la teste pas. */
    if (partie->niveau.grille[nl][nc] != CASE_VIDE ||
        partie->niveau.etat_blocs[nl][nc] == ETAT_BLOC_CACHE)
    {
        return RES_BLOQUE;
    }

    partie->niveau.grille[l][c] = CASE_VIDE;
    partie->niveau.grille[nl][nc] = CASE_POUSSABLE;
    partie->niveau.deja_pousse[l][c] = 0;
    partie->niveau.deja_pousse[nl][nc] = 1; /* plus jamais repoussable */
    return RES_OK;
}

int gerer_bloc_fleche(Partie *partie, Position bloc, int dl, int dc)
{
    int l = bloc.ligne;
    int c = bloc.colonne;
    int deplace = 0;

    /* Securite : il faut bien un bloc fleche a cet endroit et une vraie direction. */
    if (!dans_plateau(l, c) || partie->niveau.grille[l][c] != CASE_FLECHE || (dl == 0 && dc == 0))
    {
        return RES_BLOQUE;
    }

    /* Le bloc glisse tant que la case suivante est dans le plateau ET vide.
     * Tout le reste (mur, bloc, oiseau...) est un obstacle qui l'arrete.
     * La balle traverse tout : on ne la teste pas. */
    while (dans_plateau(l + dl, c + dc) && partie->niveau.grille[l + dl][c + dc] == CASE_VIDE)
    {
        l += dl;
        c += dc;
        deplace = 1;
    }

    if (!deplace)
    {
        return RES_BLOQUE; /* obstacle juste derriere : le bloc ne bouge pas */
    }

    partie->niveau.grille[bloc.ligne][bloc.colonne] = CASE_VIDE;
    partie->niveau.grille[l][c] = CASE_FLECHE;
    return RES_OK;
}

int gerer_bloc_piege(Partie *partie)
{
    /* Invincible : le piege est sans effet. Sinon : mort instantanee
     * (jeu.c / gerer_mort s'occupe de retirer la vie). */
    if (partie->snoopy.invincible)
    {
        return RES_OK;
    }
    return RES_MORT;
}

/* ---------------------------------------------------------------------
 * gerer_bloc_invincible (M3)
 * Ce bloc ne se pousse pas, ne se casse pas, ne se traverse pas :
 * il bloque toujours.
 * --------------------------------------------------------------------- */
int gerer_bloc_invincible(void)
{
    return RES_BLOQUE;
}

void gerer_bloc_disparition(Partie *partie)
{
    int l, c;
    int ecoule = TEMPS_MAX - partie->timer.temps_restant;
    int visible;

    if (ecoule < 0)
    {
        ecoule = 0;
    }
    /* Phase 0 : visible, phase 1 : cache, phase 2 : visible... */
    visible = ((ecoule / PERIODE_DISPARITION) % 2 == 0);

    for (l = 0; l < NB_LIGNES; l++)
    {
        for (c = 0; c < NB_COLONNES; c++)
        {
            /* Premier passage : on repere les blocs 5 venant d'etre charges. */
            if (partie->niveau.grille[l][c] == CASE_DISPARAIT &&
                partie->niveau.etat_blocs[l][c] == 0)
            {
                partie->niveau.etat_blocs[l][c] = ETAT_BLOC_VISIBLE;
            }

            if (visible && partie->niveau.etat_blocs[l][c] == ETAT_BLOC_CACHE)
            {
                /* Le bloc reapparait, sauf si Snoopy est dessus (on ne
                 * l'emmure pas) ou si la case est deja occupee. */
                if (partie->niveau.grille[l][c] == CASE_VIDE &&
                    !(partie->snoopy.position.ligne == l && partie->snoopy.position.colonne == c))
                {
                    partie->niveau.grille[l][c] = CASE_DISPARAIT;
                    partie->niveau.etat_blocs[l][c] = ETAT_BLOC_VISIBLE;
                }
            }
            else if (!visible && partie->niveau.etat_blocs[l][c] == ETAT_BLOC_VISIBLE &&
                     partie->niveau.grille[l][c] == CASE_DISPARAIT)
            {
                /* Le bloc disparait : la case devient vide (traversable). */
                partie->niveau.grille[l][c] = CASE_VIDE;
                partie->niveau.etat_blocs[l][c] = ETAT_BLOC_CACHE;
            }
        }
    }
}

void appliquer_bonus(Partie *partie, int bonus)
{
    switch (bonus)
    {
    case BONUS_VIE:
        ajouter_vie(partie);
        break;
    case BONUS_INVINCIBLE:
        partie->snoopy.invincible = 1;
        break;
    case BONUS_GEL_BALLE:
        partie->balle.gelee = 1; /* equivaut a geler_balle(&partie->balle, 1) */
        break;
    default:
        break;
    }
}
