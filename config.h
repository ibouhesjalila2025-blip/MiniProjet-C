#ifndef CONFIG_H
#define CONFIG_H

/* =====================================================================
 * config.h : toutes les valeurs modifiables du jeu.
 * Pour changer une règle, un caractère ou une touche,
 * on ne modifie que ce fichier.
 * ===================================================================== */

/* ---- Taille du plateau ---- */
#define NB_LIGNES 10
#define NB_COLONNES 20

/* ---- Règles du jeu ---- */
#define NB_VIES_DEPART 3   /* vies au début d'une partie          */
#define TEMPS_MAX 120      /* secondes par niveau                 */
#define POINTS_PAR_SEC 100 /* score niveau = temps restant * 100  */
#define NB_OISEAUX 4       /* oiseaux à récupérer par niveau      */
#define NB_NIVEAUX 4       /* nombre de niveaux du jeu            */
#define SEC_PAR_UNITE 2    /* 1 case du timer = 2 secondes        */

/* ---- Vitesses (millisecondes) ---- */
#define DELAI_BALLE_MS 300 /* la balle avance toutes les 300 ms   */
#define DELAI_BOUCLE_MS 20 /* attente entre 2 tours de boucle     */

/* ---- Textes et fichiers ---- */
#define LONGUEUR_MDP 20 /* taille max d'un mot de passe        */
#define LONGUEUR_NOM 30 /* taille max d'un nom de fichier/joueur */
#define DOSSIER_NIVEAUX "niveaux/"
#define FICHIER_SCORES "scores.txt"

/* ---- Caractères affichés (page de code 850) ----
 * Évitez les codes de contrôle 0x07, 0x08, 0x09, 0x0A et 0x0D :
 * la console les interprète (bip, tabulation, retour à la ligne...). */
#define CAR_VIDE ' '
#define CAR_CASSABLE 0x06   /* pique */
#define CAR_FLECHE 0x1A     /* fleche */
#define CAR_PIEGE 0x05      /* trefle */
#define CAR_INVINCIBLE 0x0F /* soleil */
#define CAR_DISPARAIT 0xB2  /* bloc grise (0x0A est interdit) */
#define CAR_POUSSABLE 0x16  /* barre */
#define CAR_SNOOPY 0x01     /* visage */
#define CAR_BALLE 0x0B      /* symbole male */
#define CAR_OISEAU 0x0E     /* note de musique */

/* ---- Couleurs de la console Windows (0 à 15) ---- */
#define COULEUR_NOIR 0
#define COULEUR_BLEU 1
#define COULEUR_VERT 2
#define COULEUR_CYAN 3
#define COULEUR_ROUGE 4
#define COULEUR_VIOLET 5
#define COULEUR_JAUNE 6
#define COULEUR_BLANC 7
#define COULEUR_GRIS 8
#define COULEUR_CLAIR 15

/* ---- Touches (clavier AZERTY, sans ENTER) ---- */
#define TOUCHE_HAUT 'z'
#define TOUCHE_BAS 'x' /* pas 's' : réservé à la sauvegarde */
#define TOUCHE_GAUCHE 'q'
#define TOUCHE_DROITE 'd'
#define TOUCHE_CASSER 'c' /* casse le bloc devant Snoopy */
#define TOUCHE_PAUSE 'p'
#define TOUCHE_SAUVER 's'

/* ---- Codes de retour partagés entre les modules ---- */
/* deplacer_snoopy */
#define RES_OK 0     /* déplacement effectué     */
#define RES_BLOQUE 1 /* obstacle, pas de mouvement */
#define RES_MORT 2   /* piège ou balle touché    */
#define RES_OISEAU 3 /* un oiseau a été ramassé  */
/* lancer_niveau (retourné à jeu) */
#define RES_NIVEAU_REUSSI 10
#define RES_VIE_PERDUE 11
#define RES_SAUVEGARDE 12
#define RES_GAME_OVER 13

#endif
