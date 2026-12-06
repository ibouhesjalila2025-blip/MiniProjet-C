#include "type.h"
int  deplacer_snoopy(Niveau *niveau, int dl, int dc);        // une case, gère les collisions
int  case_est_libre(const Niveau *niveau, Position p);       // dans le plateau et traversable ?
int  ramasser_oiseau(Niveau *niveau, Position p);            // 1 si un oiseau est pris
int  snoopy_touche_piege(const Niveau *niveau);              // 1 si Snoopy est sur un bloc piégé
int  snoopy_touche_balle(const Niveau *niveau);              // 1 si même case que la balle