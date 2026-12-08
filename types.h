#ifndef TYPES_H
#define TYPES_H

#include <time.h>
#include "config.h"

/* Contenu d'une case (comme ds le fichier.txt) */
typedef enum
{
    CASE_VIDE = 0,
    CASE_CASSABLE = 1,
    CASE_FLECHE = 2,
    CASE_PIEGE = 3,
    CASE_INVINCIBLE = 4,
    CASE_DISPARAIT = 5,
    CASE_POUSSABLE = 6,
    CASE_SNOOPY = 7,
    CASE_BALLE = 8,
    CASE_OISEAU = 9
} TypeCase;

/* État général de la partie (par defaut v=0 ensuite v++)*/
typedef enum
{
    ETAT_MENU,
    ETAT_JEU,
    ETAT_GAMEOVER,
    ETAT_VICTOIRE
} EtatPartie;

// position sur le plateau
typedef struct
{
    int ligne;
    int colonne;
} Position;
// Snoopy
typedef struct
{
    Position position;
    int oiseaux_recuperes; /*nbr */
    int invincible;        /* 1 = Snoopy est invincible, 0 = vulnérable */
    int vivant;            // snoopy encore vivant
} Snoopy;

typedef struct
{
    Position position;
    int dir_ligne;   /* verticale : -1 (haut) ou +1 (bas) */
    int dir_colonne; /* horizontale : -1 (gauche) ou +1 (droite). */
    int gelee; /* 1 = balle immobilisée, 0 = balle en mvt */
} Balle;

typedef struct
{
    int numero;
    TypeCase grille[NB_LIGNES][NB_COLONNES]; // le plateau.2D
    int deja_pousse[NB_LIGNES][NB_COLONNES]; /* bloc 6 : poussé une seule fois */
    int etat_blocs[NB_LIGNES][NB_COLONNES];  /* bloc 5 visible/caché, direction du bloc 2... */
    char mot_de_passe[20];                   // Mot de passe->accéder au niveau
} Niveau;

// Timer : le chronomètre
typedef struct
{
    int temps_restant;
    time_t instant_depart; /* heure de départ (recalée à la reprise) */
    int en_pause;          /* 1 = jeu en pause (l'indicateur unique) */
    int fige;              /* temps restant mémorisé pendant la pause */
} Timer;

typedef struct
{
    Niveau niveau;
    Snoopy snoopy;
    Balle balle;
    Timer timer;
    int vies;
    int score; //	Score actuel.
    EtatPartie etat;
} Partie;

/* Une ligne du tableau des meilleurs scores */
typedef struct
{
    char nom[30];
    int score;
} LigneScore;

#endif