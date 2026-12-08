#ifndef NIVEAU_H
#define NIVEAU_H

#include "types.h"

/**
 * Charge le fichier niveaux/niveauN.txt dans la grille.
 * @param niveau [OUT] numero et grille remplis (deja_pousse et etat_blocs remis a 0)
 * @param numero [IN]  numero du niveau, de 1 a NB_NIVEAUX
 * @return 1 si le chargement a reussi, 0 si le fichier est absent ou mal forme
 */
int charger_niveau(Niveau *niveau, int numero);

/**
 * Recharge le niveau courant apres une vie perdue (grille, Snoopy, balle, timer).
 * Les vies et le score ne sont pas modifies.
 * @param partie [IN/OUT] partie en cours
 */
void reinitialiser_niveau(Partie *partie);

/**
 * Cherche Snoopy (7) et la balle (8) dans la grille, initialise leurs positions,
 * puis remplace ces deux cases par CASE_VIDE.
 * @param partie [IN/OUT] la grille est lue, snoopy et balle sont remplis
 */
void trouver_positions(Partie *partie);

/**
 * Indique si le niveau est resolu (les NB_OISEAUX oiseaux sont recuperes).
 * @param partie [IN] partie en cours
 * @return 1 si resolu, 0 sinon
 */
int niveau_resolu(const Partie *partie);

/**
 * Compte les oiseaux encore presents dans la grille.
 * @param niveau [IN] niveau a analyser
 * @return nombre d'oiseaux restants
 */
int compter_oiseaux(const Niveau *niveau);

/**
 * Verifie qu'une position est dans le plateau.
 * @param p [IN] position a tester
 * @return 1 si dans le plateau, 0 sinon
 */
int case_valide(Position p);

/**
 * Lit le contenu d'une case. Hors plateau : retourne CASE_INVINCIBLE (mur).
 * @param niveau [IN] niveau
 * @param p      [IN] position
 * @return type de la case
 */
TypeCase lire_case(const Niveau *niveau, Position p);

/**
 * Modifie le contenu d'une case (ne fait rien si hors plateau).
 * @param niveau [IN/OUT] niveau modifie
 * @param p      [IN]     position
 * @param valeur [IN]     nouveau contenu
 */
void modifier_case(Niveau *niveau, Position p, TypeCase valeur);

#endif
