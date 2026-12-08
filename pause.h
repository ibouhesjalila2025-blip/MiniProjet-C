#ifndef PAUSE_H
#define PAUSE_H

#include "types.h"

/* Un seul indicateur de pause : partie->timer.en_pause.
 * jeu.c le teste : en pause, Snoopy et la balle ne bougent pas et le timer s'arrete. */

/**
 * Active la pause (appelle pause_timer).
 * @param partie [IN/OUT] partie en cours
 */
void activer_pause(Partie *partie);

/**
 * Annule la pause (appelle reprendre_timer avec le temps fige).
 * @param partie [IN/OUT] partie en cours
 */
void desactiver_pause(Partie *partie);

/**
 * Indique si le jeu est en pause.
 * @param partie [IN] partie en cours
 * @return 1 si en pause, 0 sinon
 */
int jeu_en_pause(const Partie *partie);

#endif
