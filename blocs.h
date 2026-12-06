#include "type.h"
#include "type.h"
int  pousser_bloc(Niveau *niveau, Position bloc, int dl, int dc);    // bloc 6 : une seule fois, pas hors du plateau
int  faire_glisser_fleche(Niveau *niveau, Position bloc, int dl, int dc); // bloc 2 : glisse jusqu'à l'obstacle
int  casser_bloc(Niveau *niveau, Position snoopy, int dl, int dc);   // bloc 1 : touche spéciale
int  est_traversable(char id);                                       // 0 pour 1, 2, 4, 6 ; 1 pour vide, oiseau, piège
int  est_piege(char id);                                             // 1 si bloc 3
void mettre_a_jour_blocs_temporaires(Niveau *niveau, int secondes_ecoulees); // bloc 5