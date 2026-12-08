#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#include "types.h"

/**
 * Demande a l'utilisateur le nom du fichier de sauvegarde.
 * @param nom    [OUT] nom saisi
 * @param taille [IN]  taille du tableau nom
 */
void demander_nom_fichier(char *nom, int taille);

/**
 * Sauvegarde : position de Snoopy et de la balle, decor restant, temps restant,
 * vies, score, numero du niveau.
 * @param nom_fichier [IN] nom du fichier
 * @param partie      [IN] partie a sauvegarder
 * @return 1 si OK, 0 sinon
 */
int sauvegarder_partie(const char *nom_fichier, const Partie *partie);

/**
 * Charge une sauvegarde (lire dans EXACTEMENT l'ordre de l'ecriture).
 * @param nom_fichier [IN]  nom du fichier
 * @param partie      [OUT] partie rechargee
 * @return 1 si OK, 0 sinon
 */
int charger_partie(const char *nom_fichier, Partie *partie);

/**
 * Verifie que le fichier existe et qu'il est lisible.
 * @param nom_fichier [IN] nom du fichier
 * @return 1 si valide, 0 sinon
 */
int verifier_sauvegarde(const char *nom_fichier);

#endif
