#ifndef SNOOPY_H
#define SNOOPY_H

#include "types.h"

/* NB : la logique des blocs (pousser, casser, glisser) est dans blocs.c.
 * snoopy.c regarde la case visee et appelle gerer_bloc_xxx(). */

/**
 * Initialise Snoopy.
 * @param snoopy [OUT] Snoopy initialise (0 oiseau, vivant, non invincible)
 * @param depart [IN]  position de depart
 */
void init_snoopy(Snoopy *snoopy, Position depart);

/**
 * Deplace Snoopy d'une case (haut, bas, gauche, droite), en gerant la case visee.
 * @param partie [IN/OUT] partie en cours
 * @param dl     [IN]     deplacement en ligne (-1, 0 ou +1)
 * @param dc     [IN]     deplacement en colonne (-1, 0 ou +1)
 * @return RES_OK, RES_BLOQUE, RES_MORT ou RES_OISEAU
 */
int deplacer_snoopy(Partie *partie, int dl, int dc);

/**
 * Indique si Snoopy peut entrer sur une case (hors plateau ou bloc non traversable).
 * @param niveau [IN] niveau
 * @param cible  [IN] case visee
 * @return 1 si la case est bloquante, 0 si Snoopy peut y aller
 */
int verifier_collision(const Niveau *niveau, Position cible);

/**
 * Ramasse l'oiseau situe en p (si present) : vide la case, incremente le compteur.
 * @param partie [IN/OUT] partie en cours
 * @param p      [IN]     case de Snoopy
 * @return 1 si un oiseau a ete ramasse, 0 sinon
 */
int ramasser_oiseau(Partie *partie, Position p);

/**
 * Marque Snoopy comme mort (vivant = 0). gerer_mort() (jeu) fait la suite.
 * @param partie [IN/OUT] partie en cours
 */
void snoopy_mort(Partie *partie);

#endif
