#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "types.h"

/** Efface toute la console. */
void effacer_ecran(void);

/**
 * Place le curseur (evite de tout redessiner, donc pas de clignotement).
 * @param p [IN] position a l'ecran (colonne = x, ligne = y)
 */
void positionner_curseur(Position p);

/** Cache le curseur clignotant de la console. */
void cacher_curseur(void);

/**
 * Change la couleur du texte et du fond.
 * @param texte [IN] couleur du texte (COULEUR_...)
 * @param fond  [IN] couleur du fond (COULEUR_...)
 */
void set_couleur(int texte, int fond);

/**
 * Convertit un type de case en caractere affichable (constantes CAR_... de config.h).
 * @param type [IN] type de la case
 * @return caractere a afficher
 */
unsigned char caractere_de_case(TypeCase type);

/**
 * Dessine le plateau : grille, Snoopy et balle.
 * @param partie [IN] partie en cours
 */
void afficher_plateau(const Partie *partie);

/**
 * Affiche niveau, vies, score et temps restant.
 * @param partie [IN] partie en cours
 */
void afficher_infos(const Partie *partie);

/** Affiche l'aide des touches (construite a partir des TOUCHE_... de config.h). */
void afficher_touches(void);

/**
 * Affiche le temps restant (compte a rebours ou cases de SEC_PAR_UNITE secondes).
 * @param timer [IN] chronometre
 */
void afficher_timer(const Timer *timer);

/** Affiche le message « PAUSE ». */
void afficher_pause(void);

#endif
