#ifndef TEMPS_H
#define TEMPS_H

#include "types.h"

/**
 * Demarre le chronometre d'un niveau neuf (TEMPS_MAX secondes).
 * @param timer [OUT] chronometre initialise
 */
void init_timer(Timer *timer);

/**
 * Met a jour temps_restant d'apres l'heure courante (sans effet en pause).
 * @param timer [IN/OUT] chronometre
 */
void maj_timer(Timer *timer);

/**
 * Indique si le temps est ecoule.
 * @param timer [IN] chronometre
 * @return 1 si temps_restant <= 0, 0 sinon
 */
int temps_ecoule(const Timer *timer);

/**
 * Met le chronometre en pause : memorise le temps restant dans fige.
 * @param timer [IN/OUT] chronometre
 */
void pause_timer(Timer *timer);

/**
 * Relance le chronometre a partir d'un temps donne
 * (fin de pause, ou apres le chargement d'une sauvegarde).
 * @param timer         [IN/OUT] chronometre
 * @param temps_restant [IN]     secondes restantes a reprendre
 */
void reprendre_timer(Timer *timer, int temps_restant);

/**
 * Convertit le temps restant en unites de SEC_PAR_UNITE secondes (cases du timer).
 * @param timer [IN] chronometre
 * @return nombre d'unites restantes
 */
int temps_en_unites(const Timer *timer);

#endif
