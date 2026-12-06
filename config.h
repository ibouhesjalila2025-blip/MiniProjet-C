#ifndef CONFIG_H
#define CONFIG_H

/* ---- Taille du plateau ---- */
#define NB_LIGNES     10
#define NB_COLONNES   20

/* ---- Règles du jeu ---- */
#define NB_VIES_DEPART  3
#define TEMPS_MAX       120   /* secondes par niveau */
#define POINTS_PAR_SEC  100   /* score = temps restant * 100 */
#define NB_OISEAUX      4
#define NB_NIVEAUX      4

/* ---- Identifiants dans les fichiers texte ---- */
#define ID_VIDE        0
#define ID_CASSABLE    1
#define ID_FLECHE      2
#define ID_PIEGE       3
#define ID_INVINCIBLE  4
#define ID_DISPARAIT   5
#define ID_POUSSABLE   6
#define ID_SNOOPY      7
#define ID_BALLE       8
#define ID_OISEAU      9

/* ---- Caractères affichés (page de code 850) ---- */
#define CAR_VIDE        ' '
#define CAR_CASSABLE    0x06
#define CAR_FLECHE      0x1A
#define CAR_PIEGE       0x05
#define CAR_INVINCIBLE  0x0F
#define CAR_DISPARAIT   0xB2   /* attention : 0x0A est un retour à la ligne */
#define CAR_POUSSABLE   0x16
#define CAR_SNOOPY      0x01
#define CAR_BALLE       0x0B
#define CAR_OISEAU      0x0E

/* ---- Touches ---- */
#define TOUCHE_HAUT     'z'
#define TOUCHE_BAS      's'   /* attention : 's' est déjà la sauvegarde dans le sujet */
#define TOUCHE_GAUCHE   'q'
#define TOUCHE_DROITE   'd'
#define TOUCHE_CASSER   ' '
#define TOUCHE_PAUSE    'p'
#define TOUCHE_SAUVER   's'

#endif