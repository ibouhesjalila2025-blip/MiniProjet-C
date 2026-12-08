#ifndef MOTDEPASSE_H
#define MOTDEPASSE_H

#include "types.h"

/**
 * @param numero [IN] numero du niveau (1 a NB_NIVEAUX)
 * @return mot de passe du niveau (« SNOOPY1 »...), NULL si numero invalide
 */
const char *mdp_du_niveau(int numero);

/**
 * @param mdp [IN] mot de passe saisi
 * @return 1 si le mot de passe existe, 0 sinon
 */
int verifier_mdp(const char *mdp);

/**
 * @param mdp [IN] mot de passe saisi
 * @return numero du niveau, 0 si invalide
 */
int niveau_depuis_mdp(const char *mdp);

/**
 * Affiche le code d'acces du niveau suivant (fin d'un niveau).
 * @param numero_suivant [IN] numero du niveau suivant
 */
void afficher_mdp_suivant(int numero_suivant);

#endif
