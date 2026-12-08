#ifndef SCORE_H
#define SCORE_H

#include "types.h"

/** @param partie [OUT] score remis a 0 */
void init_score(Partie *partie);

/**
 * Score d'un niveau : temps restant * POINTS_PAR_SEC.
 * @param temps_restant [IN] secondes restantes
 * @return score du niveau
 */
int calculer_score_niveau(int temps_restant);

/**
 * Ajoute le score du niveau termine au score total.
 * @param partie [IN/OUT] partie en cours (utilise timer.temps_restant)
 */
void ajouter_score(Partie *partie);

/** @param partie [OUT] vies remises a NB_VIES_DEPART */
void init_vies(Partie *partie);

/** @param partie [IN/OUT] retire une vie (jamais sous 0) */
void retirer_vie(Partie *partie);

/** @param partie [IN/OUT] ajoute une vie */
void ajouter_vie(Partie *partie);

/**
 * @param partie [IN] partie en cours
 * @return 1 si plus aucune vie, 0 sinon
 */
int est_gameover(const Partie *partie);

/**
 * Ajoute une ligne « nom score » dans FICHIER_SCORES.
 * @param nom_joueur [IN] nom du joueur
 * @param score      [IN] score final
 * @return 1 si ecrit, 0 sinon
 */
int sauver_score(const char *nom_joueur, int score);

/**
 * Lit FICHIER_SCORES.
 * @param tableau    [OUT] lignes lues
 * @param taille_max [IN]  taille maximale du tableau
 * @return nombre de lignes lues
 */
int charger_scores(LigneScore tableau[], int taille_max);

/**
 * Trie du meilleur au moins bon score.
 * @param tableau [IN/OUT] lignes a trier
 * @param n       [IN]     nombre de lignes
 */
void trier_scores(LigneScore tableau[], int n);

/** Affiche le tableau des meilleurs scores (option 5 du menu). */
void afficher_scores(void);

#endif
