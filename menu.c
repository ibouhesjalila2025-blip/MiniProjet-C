/* =====================================================================
 * menu.c  -  module M1
 *
 * This file draws the main menu and runs the 6 options:
 *   1 = rules, 2 = new game, 3 = load a game,
 *   4 = start from a password, 5 = best scores, 6 = quit.
 * It also draws the "Game Over" and "Victory" screens.
 *
 * Keyboard reading uses _getch() from <conio.h> (Windows only):
 * it returns a key at once, without waiting for ENTER and without
 * showing the key on the screen.
 *
 * On-screen texts are written without accents, so they look the same
 * in every Windows console code page.
 * ===================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <conio.h>

#include "menu.h"
#include "jeu.h"
#include "affichage.h"
#include "score.h"
#include "sauvegarde.h"
#include "motdepasse.h"
#include "temps.h"

/* ---------------------------------------------------------------------
 * Private helper functions (static = only visible inside menu.c).
 * They are NOT in menu.h, so no public prototype is changed.
 * --------------------------------------------------------------------- */
static int lire_caractere(void);
static void attendre_touche(void);
static void lire_texte(char *dest, int taille);
static void demarrer_partie(int numero_niveau);
static void option_charger_partie(void);
static void option_mot_de_passe(void);
static void option_scores(void);

/* ---------------------------------------------------------------------
 * lire_caractere
 * Reads ONE key from the keyboard, waits for it, no ENTER needed.
 * Special keys (arrows, F1...) send TWO codes: first 0 or 0xE0, then a
 * second code. We read and throw away the second code, and return 0,
 * so the caller can simply ignore the key.
 * Returns: the key code, or 0 for a special key.
 * --------------------------------------------------------------------- */
static int lire_caractere(void)
{
    int c = _getch();

    if (c == 0 || c == 0xE0)
    {
        _getch(); /* throw away the second code */
        return 0;
    }
    return c;
}

/* ---------------------------------------------------------------------
 * attendre_touche
 * Shows a short message and waits until the player presses any key.
 * Used at the end of a screen so the player has time to read it.
 * --------------------------------------------------------------------- */
static void attendre_touche(void)
{
    printf("\nAppuyez sur une touche pour continuer...");
    lire_caractere();
}

/* ---------------------------------------------------------------------
 * lire_texte
 * Reads a short text typed by the player (used for the password).
 * We read key by key with _getch() instead of scanf/fgets, so we never
 * leave a stray ENTER inside the keyboard buffer.
 *   - ENTER ends the text
 *   - BACKSPACE erases the last letter
 *   - letters are shown on screen and stored in CAPITALS
 * Parameters: dest   [OUT] the array that receives the text
 *             taille [IN]  size of the array (the end '\0' is included)
 * --------------------------------------------------------------------- */
static void lire_texte(char *dest, int taille)
{
    int longueur = 0;
    int c;

    for (;;)
    {
        c = lire_caractere();

        if (c == '\r') /* ENTER: stop */
        {
            break;
        }
        else if (c == '\b') /* BACKSPACE: erase one letter */
        {
            if (longueur > 0)
            {
                longueur--;
                printf("\b \b"); /* go back, blank it, go back */
            }
        }
        else if (c >= 32 && c < 127 && longueur < taille - 1)
        {
            c = toupper(c); /* "snoopy2" becomes "SNOOPY2" */
            dest[longueur++] = (char)c;
            putchar(c);
        }
    }

    dest[longueur] = '\0'; /* end of the C string */
    putchar('\n');
}

/* ---------------------------------------------------------------------
 * afficher_menu
 * Clears the screen and draws the title and the 6 options.
 * --------------------------------------------------------------------- */
void afficher_menu(void)
{
    effacer_ecran();

    set_couleur(COULEUR_JAUNE, COULEUR_NOIR);
    printf("\n");
    printf("  ==============================\n");
    printf("      SNOOPY'S MAGIC SHOW\n");
    printf("  ==============================\n\n");

    set_couleur(COULEUR_BLANC, COULEUR_NOIR);
    printf("   1 - Regles du jeu\n");
    printf("   2 - Nouvelle partie\n");
    printf("   3 - Charger une partie\n");
    printf("   4 - Jouer avec un mot de passe\n");
    printf("   5 - Meilleurs scores\n");
    printf("   6 - Quitter\n\n");
    printf("  Votre choix (1 a 6) : ");
}

/* ---------------------------------------------------------------------
 * lire_choix
 * Waits for the player to press a key from '1' to '6'.
 * Any other key is ignored and we wait again.
 * Returns: the choice as a number, from 1 to 6.
 * --------------------------------------------------------------------- */
int lire_choix(void)
{
    int c;

    do
    {
        c = lire_caractere();
    } while (c < '1' || c > '6');

    return c - '0'; /* '3' (code 51) becomes the number 3 */
}

/* ---------------------------------------------------------------------
 * afficher_regles
 * Option 1: shows the goal, the numbers of the game (taken from
 * config.h, so they always match the real rules), the keys, and what
 * each kind of block does. Then waits for a key.
 * The symbols come from caractere_de_case(), the same function the
 * board uses, so the rules show exactly what the player will see.
 * --------------------------------------------------------------------- */
void afficher_regles(void)
{
    effacer_ecran();

    set_couleur(COULEUR_JAUNE, COULEUR_NOIR);
    printf("\n  === REGLES DU JEU ===\n\n");
    set_couleur(COULEUR_BLANC, COULEUR_NOIR);

    printf("  But : recuperer les %d oiseaux %c du niveau.\n",
           NB_OISEAUX, caractere_de_case(CASE_OISEAU));
    printf("  Vous avez %d vies et %d secondes par niveau.\n",
           NB_VIES_DEPART, TEMPS_MAX);
    printf("  Score d'un niveau = temps restant x %d.\n", POINTS_PAR_SEC);
    printf("  A la fin d'un niveau, un mot de passe vous est donne :\n");
    printf("  il permet de reprendre plus tard au niveau suivant.\n\n");

    printf("  Touches (sans ENTER) :\n");
    printf("    Haut : %c   Bas : %c   Gauche : %c   Droite : %c\n",
           TOUCHE_HAUT, TOUCHE_BAS, TOUCHE_GAUCHE, TOUCHE_DROITE);
    printf("    Casser un bloc : %c   Pause : %c   Sauvegarder : %c\n",
           TOUCHE_CASSER, TOUCHE_PAUSE, TOUCHE_SAUVER);
    printf("    6 : retour au menu sans sauvegarder\n\n");
    printf("  Les elements du jeu :\n");
    printf("    %c Snoopy, c'est vous\n", caractere_de_case(CASE_SNOOPY));
    printf("    %c La balle : elle rebondit sur les bords et traverse les blocs.\n",
           caractere_de_case(CASE_BALLE));
    printf("       Si elle vous touche, vous perdez une vie.\n");
    printf("    %c Bloc cassable : touche %c devant le bloc\n",
           caractere_de_case(CASE_CASSABLE), TOUCHE_CASSER);
    printf("    %c Bloc poussable : on le pousse d'une case, une seule fois\n",
           caractere_de_case(CASE_POUSSABLE));
    printf("    %c Bloc fleche : il glisse jusqu'au premier obstacle\n",
           caractere_de_case(CASE_FLECHE));
    printf("    %c Bloc piege : mort immediate !\n",
           caractere_de_case(CASE_PIEGE));
    printf("    %c Bloc invincible : ne bouge pas, ne casse pas\n",
           caractere_de_case(CASE_INVINCIBLE));
    printf("    %c Bloc qui apparait et disparait\n",
           caractere_de_case(CASE_DISPARAIT));

    attendre_touche();
}

/* ---------------------------------------------------------------------
 * afficher_gameover
 * Shows the "Game Over" screen with the level reached and the final
 * score, then waits for a key.
 * Parameter: partie [IN] the finished game (we only read it).
 * --------------------------------------------------------------------- */
void afficher_gameover(const Partie *partie)
{
    effacer_ecran();

    set_couleur(COULEUR_ROUGE, COULEUR_NOIR);
    printf("\n\n");
    printf("  ==============================\n");
    printf("            GAME OVER\n");
    printf("  ==============================\n\n");

    set_couleur(COULEUR_BLANC, COULEUR_NOIR);
    printf("  Niveau atteint : %d\n", partie->niveau.numero);
    printf("  Score final    : %d\n", partie->score);

    attendre_touche();
}

/* ---------------------------------------------------------------------
 * afficher_victoire
 * Shows the victory screen (all levels finished) with the total score,
 * then waits for a key.
 * Parameter: partie [IN] the finished game (we only read it).
 * --------------------------------------------------------------------- */
void afficher_victoire(const Partie *partie)
{
    effacer_ecran();

    set_couleur(COULEUR_VERT, COULEUR_NOIR);
    printf("\n\n");
    printf("  ==============================\n");
    printf("      BRAVO, VOUS AVEZ GAGNE !\n");
    printf("  ==============================\n\n");

    set_couleur(COULEUR_BLANC, COULEUR_NOIR);
    printf("  Les %d niveaux sont termines.\n", NB_NIVEAUX);
    printf("  Score total : %d\n", partie->score);

    attendre_touche();
}

/* ---------------------------------------------------------------------
 * quitter
 * Option 6: puts the console colours back to normal, says goodbye and
 * ends the program with exit(). exit() also closes any open file.
 * --------------------------------------------------------------------- */
void quitter(void)
{
    effacer_ecran();
    set_couleur(COULEUR_BLANC, COULEUR_NOIR);
    printf("\n  A bientot !\n\n");
    exit(EXIT_SUCCESS);
}

/* ---------------------------------------------------------------------
 * demarrer_partie
 * Common code of options 2 and 4: creates a game at the given level
 * and plays it.
 * nouvelle_partie() sets partie.etat to ETAT_JEU only if the level file
 * was loaded. If not, we show an error and go back to the menu.
 * Parameter: numero_niveau [IN] 1 for a new game, or the password level.
 * --------------------------------------------------------------------- */
static void demarrer_partie(int numero_niveau)
{
    Partie partie;

    nouvelle_partie(&partie, numero_niveau);

    if (partie.etat == ETAT_JEU)
    {
        jouer_partie(&partie); /* returns when the game is over */
    }
    else
    {
        printf("\n  Impossible de charger le niveau %d.\n", numero_niveau);
        printf("  Verifiez le dossier \"%s\".\n", DOSSIER_NIVEAUX);
        attendre_touche();
    }
}

/* ---------------------------------------------------------------------
 * option_charger_partie
 * Option 3: asks for a file name, checks the file, loads the saved
 * game and continues playing it.
 * Steps:
 *   1. initialiser_partie() puts safe values everywhere first;
 *   2. charger_partie() overwrites them with the saved values;
 *   3. reprendre_timer() restarts the clock from the saved time left
 *      (without this, the time spent in the menu would be counted).
 * --------------------------------------------------------------------- */
static void option_charger_partie(void)
{
    Partie partie;
    char nom[LONGUEUR_NOM];

    effacer_ecran();
    demander_nom_fichier(nom, LONGUEUR_NOM);

    if (!verifier_sauvegarde(nom))
    {
        printf("\n  Fichier introuvable ou illisible.\n");
        attendre_touche();
        return;
    }

    initialiser_partie(&partie);

    if (!charger_partie(nom, &partie))
    {
        printf("\n  Erreur pendant le chargement.\n");
        attendre_touche();
        return;
    }

    partie.etat = ETAT_JEU;
    reprendre_timer(&partie.timer, partie.timer.temps_restant);
    jouer_partie(&partie);
}

/* ---------------------------------------------------------------------
 * option_mot_de_passe
 * Option 4: asks for a password. niveau_depuis_mdp() returns the level
 * number, or 0 if the password does not exist. A valid password starts
 * a new game (3 lives, score 0) at that level.
 * --------------------------------------------------------------------- */
static void option_mot_de_passe(void)
{
    char mdp[LONGUEUR_MDP];
    int numero;

    effacer_ecran();
    printf("\n  Entrez le mot de passe : ");
    lire_texte(mdp, LONGUEUR_MDP);

    numero = niveau_depuis_mdp(mdp);

    if (numero == 0)
    {
        printf("\n  Mot de passe invalide.\n");
        attendre_touche();
        return;
    }

    demarrer_partie(numero);
}

/* ---------------------------------------------------------------------
 * option_scores
 * Option 5: shows the best scores table, then waits for a key.
 * --------------------------------------------------------------------- */
static void option_scores(void)
{
    effacer_ecran();
    afficher_scores();
    attendre_touche();
}

/* ---------------------------------------------------------------------
 * lancer_menu
 * Main menu loop. It is called once by main().
 * Each turn: draw the menu, read a choice, run the option.
 * The loop never ends by itself: the only way out is option 6,
 * quitter(), which stops the whole program.
 * --------------------------------------------------------------------- */
void lancer_menu(void)
{
    int choix;

    for (;;)
    {
        afficher_menu();
        choix = lire_choix();

        switch (choix)
        {
        case 1:
            afficher_regles();
            break;
        case 2:
            demarrer_partie(1);
            break; /* new game: level 1 */
        case 3:
            option_charger_partie();
            break;
        case 4:
            option_mot_de_passe();
            break;
        case 5:
            option_scores();
            break;
        case 6:
            quitter();
            break;
        }
    }
}
