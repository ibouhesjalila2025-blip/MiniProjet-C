#ifndef BLOCS_H
#define BLOCS_H

#include "types.h"

/* Codes de bonus pour appliquer_bonus() */
#define BONUS_VIE 1
#define BONUS_INVINCIBLE 2
#define BONUS_GEL_BALLE 3

/**
 * Bloc cassable (1) : le casse (case vide) quand le joueur appuie sur la touche de casse.
 * @param partie [IN/OUT] partie en cours
 * @param bloc   [IN]     position du bloc
 * @return RES_OK si casse, RES_BLOQUE sinon
 */
int gerer_bloc_cassable(Partie *partie, Position bloc);

/**
 * Bloc poussable (6) : pousse d'une case, une seule fois, jamais hors du plateau
 * ni sur un autre bloc.
 * @param partie [IN/OUT] partie en cours
 * @param bloc   [IN]     position du bloc
 * @param dl     [IN]     direction de poussee en ligne
 * @param dc     [IN]     direction de poussee en colonne
 * @return RES_OK si le bloc a bouge, RES_BLOQUE sinon
 */
int gerer_bloc_poussable(Partie *partie, Position bloc, int dl, int dc);

/**
 * Bloc fleche (2) : glisse dans le sens de la poussee jusqu'au premier obstacle.
 * @param partie [IN/OUT] partie en cours
 * @param bloc   [IN]     position du bloc
 * @param dl     [IN]     direction de poussee en ligne
 * @param dc     [IN]     direction de poussee en colonne
 * @return RES_OK si le bloc a glisse, RES_BLOQUE sinon
 */
int gerer_bloc_fleche(Partie *partie, Position bloc, int dl, int dc);

/**
 * Bloc piege (3) : tue Snoopy instantanement (sauf s'il est invincible).
 * @param partie [IN/OUT] partie en cours
 * @return RES_MORT, ou RES_OK si Snoopy est invincible
 */
int gerer_bloc_piege(Partie *partie);

/**
 * Bloc invincible (4) : ne se pousse pas, ne se casse pas, ne se traverse pas.
 * @return RES_BLOQUE
 */
int gerer_bloc_invincible(void);

/**
 * Bloc disparition/apparition (5) : alterne visible/cache selon le temps ecoule.
 * @param partie [IN/OUT] partie en cours (utilise timer et etat_blocs)
 */
void gerer_bloc_disparition(Partie *partie);

/**
 * Applique un bonus.
 * @param partie [IN/OUT] partie en cours
 * @param bonus  [IN]     BONUS_VIE, BONUS_INVINCIBLE ou BONUS_GEL_BALLE
 */
void appliquer_bonus(Partie *partie, int bonus);

#endif
