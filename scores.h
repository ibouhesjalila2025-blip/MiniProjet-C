#include "type.h"

int  calculer_score_niveau(int temps_restant);                 // temps_restant * POINTS_PAR_SEC
void ajouter_au_score(Partie *partie, int temps_restant);      // score total += score du niveau
int  enregistrer_score(const char *nom_joueur, int score);     // écrit dans scores.txt
int  charger_scores(Score tableau[], int taille_max);          // lit le fichier, retourne le nombre lu
void trier_scores(Score tableau[], int n);                     // du meilleur au moins bon
void afficher_scores(void);                                    // option 5 du menu