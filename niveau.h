#include "type.h"
int  charger_niveau(const char *nom_fichier, Niveau *niveau);   // lit le .txt, repère Snoopy et la balle
int  niveau_resolu(const Niveau *niveau);                       // 1 si les 4 oiseaux sont récupérés
void reinitialiser_niveau(Partie *partie);                      // recharge le niveau après une vie perdue
const char *mot_de_passe_du_niveau(int numero);                 // "SNOOPY1"...
int  numero_depuis_mot_de_passe(const char *mdp);               // 0 si mot de passe invalide
int  jouer_niveau(Partie *partie);                              // boucle : touches, balle, timer, pause
int  perdre_vie(Partie *partie);                                // -1 vie, retourne 0 si plus de vies
void mettre_a_jour_timer(Partie *partie);                       // décompte sans bloquer
void gerer_pause(Partie *partie);                               // fige tout jusqu'à la 2e pression de P