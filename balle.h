#include "type.h"
void initialiser_balle(Balle *balle, Position depart);        // direction diagonale de départ
void deplacer_balle(Balle *balle);                            // avance en diagonale, rebondit sur les bords
int  balle_touche_snoopy(const Balle *balle, const Snoopy *snoopy);  // 1 si collision
//La balle traverse les blocs et ne rebondit que sur les bords de la matrice.