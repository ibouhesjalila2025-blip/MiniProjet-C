#ifndef JEU_H
#define JEU_H

#include "types.h"

/**
 * Met une partie a zero (vies, score, timer, etat).
 * @param partie [OUT] partie initialisee
 */
void initialiser_partie(Partie *partie);

/**
 * Option 2 ou 4 du menu : initialise une partie et charge le niveau voulu.
 * @param partie        [OUT] nouvelle partie
 * @param numero_niveau [IN]  1 pour « nouveau jeu », ou le niveau d'un mot de passe
 */
void nouvelle_partie(Partie *partie, int numero_niveau);

/**
 * Enchaine les niveaux jusqu'au Game Over, a la victoire ou a la sauvegarde.
 * @param partie [IN/OUT] partie en cours
 */
void jouer_partie(Partie *partie);

/**
 * Boucle d'un niveau (touches sans ENTER, balle, timer, pause).
 * @param partie [IN/OUT] partie en cours
 * @return RES_NIVEAU_REUSSI, RES_VIE_PERDUE, RES_SAUVEGARDE ou RES_GAME_OVER
 */
int lancer_niveau(Partie *partie);

/**
 * Lit une touche sans attendre ENTER et sans bloquer (minuscule via tolower).
 * @return 0 si aucune touche, sinon le code de la touche
 */
int lire_touche(void);

/**
 * Execute l'action d'une touche (deplacement, casser, pause, sauvegarde).
 * @param partie [IN/OUT] partie en cours
 * @param touche [IN]     touche lue par lire_touche
 * @return RES_OK, RES_MORT, RES_SAUVEGARDE...
 */
int traiter_touche(Partie *partie, int touche);

/**
 * Gere la mort de Snoopy : snoopy_mort, retirer_vie, puis Game Over
 * (est_gameover) ou recommencer_niveau.
 * @param partie [IN/OUT] partie en cours
 */
void gerer_mort(Partie *partie);

/**
 * Niveau termine : ajoute le score, charge le niveau suivant, affiche son mot de passe.
 * @param partie [IN/OUT] partie en cours
 */
void niveau_suivant(Partie *partie);

/**
 * Recommence le niveau courant avec TEMPS_MAX secondes (une vie vient d'etre perdue).
 * @param partie [IN/OUT] partie en cours
 */
void recommencer_niveau(Partie *partie);

/**
 * Fin de partie : Game Over ou victoire, enregistre le score, retour au menu.
 * @param partie [IN/OUT] partie en cours
 */
void fin_de_partie(Partie *partie);

#endif
