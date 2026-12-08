#ifndef BALLE_H
#define BALLE_H

#include "types.h"

/**
 * Initialise la balle avec une direction diagonale de depart.
 * @param balle  [OUT] balle initialisee
 * @param depart [IN]  position de depart
 */
void init_balle(Balle *balle, Position depart);

/**
 * Avance la balle d'une case en diagonale (rebondit sur les bords).
 * La balle traverse tous les blocs. Sans effet si balle->gelee ou jeu en pause.
 * @param partie [IN/OUT] partie en cours
 */
void deplacer_balle(Partie *partie);

/**
 * Inverse la direction de la balle quand sa prochaine case sort du plateau.
 * @param balle [IN/OUT] balle
 */
void rebondir(Balle *balle);

/**
 * Teste si la balle est sur la meme case que Snoopy.
 * @param balle  [IN] balle
 * @param snoopy [IN] Snoopy
 * @return 1 si collision, 0 sinon
 */
int collision_balle_snoopy(const Balle *balle, const Snoopy *snoopy);

/**
 * Fige ou libere la balle (bonus « gel de la balle »).
 * @param balle [IN/OUT] balle
 * @param gelee [IN]     1 pour figer, 0 pour liberer
 */
void geler_balle(Balle *balle, int gelee);

#endif
