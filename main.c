/* =====================================================================
 * main.c  -  module M1
 *
 * Entry point of the program. main() does only two things:
 *   1. prepare the Windows console,
 *   2. start the main menu.
 * All the real work is done in the other modules (menu, jeu, ...).
 * ===================================================================== */

#include <windows.h>        /* SetConsoleOutputCP (Windows only) */

#include "menu.h"           /* lancer_menu */
#include "affichage.h"      /* cacher_curseur */


/* ---------------------------------------------------------------------
 * main
 * Program start.
 *   - SetConsoleOutputCP(850): selects the console "code page" 850, the
 *     one used in config.h (CAR_SNOOPY, CAR_OISEAU...). Without it, the
 *     special symbols could show as the wrong characters.
 *   - cacher_curseur(): hides the blinking cursor so the screen looks
 *     clean while the game redraws.
 *   - lancer_menu(): runs the menu loop. It only stops when the player
 *     chooses "Quit" (quitter() ends the program with exit()).
 * Returns: 0, the normal "no error" value. In practice we never reach
 * this line because quitter() already ended the program.
 * --------------------------------------------------------------------- */
int main(void)
{
    SetConsoleOutputCP(850);

    cacher_curseur();

    lancer_menu();

    return 0;
}
