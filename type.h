#ifndef TYPES_H
#define TYPES_H

#include "config.h"

/* Une position dans la matrice */
typedef struct {
    int ligne;
    int colonne;
} Position;

/* La balle : une position et une direction diagonale (-1 ou +1) */
typedef struct {
    Position pos;
    int dl;   /* déplacement en ligne */
    int dc;   /* déplacement en colonne */
} Balle;

/* Snoopy */
typedef struct {
    Position pos;
    int oiseaux_recuperes;
} Snoopy;

/* Un niveau : le décor, Snoopy et la balle */
typedef struct {
    int numero;
    char mot_de_passe[20];
    char grille[NB_LIGNES][NB_COLONNES];
    char deja_pousse[NB_LIGNES][NB_COLONNES];  /* bloc 6 poussé une seule fois */
    Snoopy snoopy;
    Balle balle;
} Niveau;

/* L'état de la partie en cours */
typedef struct {
    Niveau niveau;
    int vies;
    int score;
    int temps_restant;
} Partie;

/* Une ligne du tableau des scores */
typedef struct {
    char nom[30];
    int score;
} Score;

#endif