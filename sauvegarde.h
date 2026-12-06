#include "type.h"
int demander_nom_fichier(char *nom, int taille);               // [OUT] nom saisi
int sauvegarder_partie(const char *nom, const Partie *partie); // Snoopy, balle, décor, temps, vies, score
int charger_partie(const char *nom, Partie *partie);           // lit le fichier et remplit la partie