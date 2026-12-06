void afficher_menu(void);                  // dessine les 6 options
int  lire_choix_menu(void);                // retourne 1 à 6
void afficher_regles(void);                // option 1
void lancer_nouvelle_partie(void);         // option 2 : niveau 1, 3 vies, score 0
void lancer_partie_chargee(void);          // option 3 : demande le nom, charge, joue
void lancer_niveau_par_mot_de_passe(void); // option 4
void afficher_game_over(void);             // écran GameOver puis retour au menu