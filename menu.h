#ifndef MENU_H
#define MENU_H

#include "types.h"

/** Boucle du menu principal, jusqu'a « Quitter ». Appelee par main. */
void lancer_menu(void);

/** Dessine les 6 options du menu. */
void afficher_menu(void);

/**
 * @return choix du joueur, de 1 a 6
 */
int lire_choix(void);

/** Option 1 : affiche les regles du jeu et les touches. */
void afficher_regles(void);

/**
 * Ecran Game Over.
 * @param partie [IN] partie terminee
 */
void afficher_gameover(const Partie *partie);

/**
 * Ecran de victoire (tous les niveaux termines) avec le score total.
 * @param partie [IN] partie terminee
 */
void afficher_victoire(const Partie *partie);

/** Option 6 : quitte le programme proprement. */
void quitter(void);

#endif
