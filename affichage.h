#include "type.h"

void effacer_ecran(void);
void positionner_curseur(int colonne, int ligne);   // évite de tout redessiner, donc pas de clignotement
void masquer_curseur(void);
void definir_couleur(int texte, int fond);
char caractere_pour_id(char id);                    // convertit un chiffre en caractère ANSI (config.h)
void afficher_plateau(const Partie *partie);        // matrice + Snoopy + balle
void afficher_infos(const Partie *partie);          // vies, score, niveau, aide des touches
void afficher_timer(int temps_restant);             // compte à rebours ou barre de cases
void afficher_message(const char *texte);           // « PAUSE », « Niveau terminé »...
void afficher_mot_de_passe(const char *mdp);        // à la fin d'un niveau