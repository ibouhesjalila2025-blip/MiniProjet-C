/* =====================================================================
 * jeu.c  -  module M1  -  FINAL VERSION
 *
 * The game loop. This file runs a whole game:
 *   - a new game, a loaded game, or a game started from a password;
 *   - one level at a time: keys, ball, timer (120 s), 3 lives;
 *   - pause (P), save (S), break a block (C);
 *   - end of a level: score = time left x 100, next level loaded
 *     automatically, its password shown;
 *   - end of the game: Game Over or victory, the score is saved.
 *
 * Keys are read with _kbhit()/_getch() (no ENTER needed).
 *
 * Convention for a level WITHOUT a ball (like level 1):
 *   the ball position is (-1, -1), i.e. outside the board.
 *   case_valide(ball position) tells us if the ball exists.
 * ===================================================================== */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>   /* _kbhit, _getch              (Windows) */
#include <windows.h> /* Sleep, GetTickCount         (Windows) */

#include "jeu.h"
#include "menu.h"
#include "niveau.h"
#include "snoopy.h"
#include "balle.h"
#include "blocs.h"
#include "temps.h"
#include "pause.h"
#include "score.h"
#include "sauvegarde.h"
#include "motdepasse.h"
#include "affichage.h"

/* ---------------------------------------------------------------------
 * The last direction Snoopy tried to move. It tells us which block is
 * "in front of" Snoopy when the player presses the break key.
 * (dl = line change, dc = column change). Starts facing right.
 * static = only jeu.c can see these two variables.
 * --------------------------------------------------------------------- */
static int derniere_dl = 0;
static int derniere_dc = 1;

/* ---------------------------------------------------------------------
 * Private helper functions (static = not in jeu.h, so no public
 * prototype is changed).
 * --------------------------------------------------------------------- */
static void redessiner(const Partie *partie);
static int grille_contient(const Niveau *niveau, TypeCase type);
static void preparer_niveau(Partie *partie, int avec_balle);
static int balle_tue_snoopy(const Partie *partie);
static void basculer_pause(Partie *partie);
static void casser_devant(Partie *partie);
static int sauvegarder_et_quitter(Partie *partie);
static void lire_nom(char *dest, int taille);
static int confirmer_quitter(Partie *partie);
/* ---------------------------------------------------------------------
 * initialiser_partie
 * Puts a game back to zero.
 *   1. memset fills the whole structure with 0 (clean start, nothing
 *      is left over from a previous game);
 *   2. the other modules set lives, score and timer;
 *   3. the state is ETAT_MENU: "no game running yet".
 * Parameter: partie [OUT] the game to reset.
 * --------------------------------------------------------------------- */
void initialiser_partie(Partie *partie)
{
    memset(partie, 0, sizeof(Partie));

    init_score(partie);
    init_vies(partie);
    init_timer(&partie->timer);

    partie->etat = ETAT_MENU;
}

/* ---------------------------------------------------------------------
 * grille_contient
 * Looks through the whole grid for one kind of cell.
 * We use it BEFORE trouver_positions(), because that function removes
 * Snoopy and the ball from the grid: it is our only chance to know if
 * the level has a ball.
 * Parameters: niveau [IN] the level to search
 *             type   [IN] the kind of cell we look for
 * Returns: 1 if found, 0 if not.
 * --------------------------------------------------------------------- */
static int grille_contient(const Niveau *niveau, TypeCase type)
{
    int l, c;

    for (l = 0; l < NB_LIGNES; l++)
    {
        for (c = 0; c < NB_COLONNES; c++)
        {
            if (niveau->grille[l][c] == type)
            {
                return 1;
            }
        }
    }
    return 0;
}

/* ---------------------------------------------------------------------
 * preparer_niveau
 * Gets everything ready to START a level (new level or restart):
 *   - Snoopy alive, 0 bird, not invincible, on his start position;
 *   - the ball initialised, or "no ball" marker (-1,-1) if the level
 *     has none;
 *   - a fresh timer of TEMPS_MAX seconds;
 *   - Snoopy faces right again.
 * Parameters: partie     [IN/OUT] the game
 *             avec_balle [IN]     1 if the level has a ball, 0 if not
 * --------------------------------------------------------------------- */
static void preparer_niveau(Partie *partie, int avec_balle)
{
    init_snoopy(&partie->snoopy, partie->snoopy.position);

    if (avec_balle)
    {
        init_balle(&partie->balle, partie->balle.position);
    }
    else
    {
        partie->balle.position.ligne = -1; /* outside the board */
        partie->balle.position.colonne = -1;
        partie->balle.dir_ligne = 1;
        partie->balle.dir_colonne = 1;
        partie->balle.gelee = 1; /* never moves */
    }

    init_timer(&partie->timer);

    derniere_dl = 0;
    derniere_dc = 1;
}

/* ---------------------------------------------------------------------
 * nouvelle_partie
 * Starts a game at the given level (menu options 2 and 4).
 * Steps:
 *   1. reset the game (3 lives, score 0);
 *   2. read the level file into the grid; if it fails we STOP and the
 *      state stays ETAT_MENU (menu.c then shows an error);
 *   3. remember if the level has a ball;
 *   4. find Snoopy and the ball in the grid;
 *   5. prepare the level (Snoopy, ball, timer);
 *   6. state = ETAT_JEU ("game running").
 * Parameters: partie        [OUT] the new game
 *             numero_niveau [IN]  level number, 1 to NB_NIVEAUX
 * --------------------------------------------------------------------- */
void nouvelle_partie(Partie *partie, int numero_niveau)
{
    int avec_balle;

    initialiser_partie(partie);

    if (!charger_niveau(&partie->niveau, numero_niveau))
    {
        return; /* state stays ETAT_MENU */
    }

    avec_balle = grille_contient(&partie->niveau, CASE_BALLE);
    trouver_positions(partie);
    preparer_niveau(partie, avec_balle);

    partie->etat = ETAT_JEU;
}

/* ---------------------------------------------------------------------
 * jouer_partie
 * Plays the game until it ends (called by the menu).
 * Each turn of the loop plays one level (or the rest of it), then
 * looks at how it ended:
 *   - level won  : niveau_suivant() adds the score and loads the next
 *                  level (or the game is won after the last level);
 *   - life lost  : the level was restarted, we play it again;
 *   - game over  : no life left, show the end screen;
 *   - saved      : the game was saved, go back to the menu at once.
 * Parameter: partie [IN/OUT] the running game.
 * --------------------------------------------------------------------- */
void jouer_partie(Partie *partie)
{
    int resultat;

    for (;;)
    {
        resultat = lancer_niveau(partie);

        if (resultat == RES_NIVEAU_REUSSI)
        {
            niveau_suivant(partie);

            if (partie->etat == ETAT_VICTOIRE)
            {
                fin_de_partie(partie);
                return;
            }
            if (partie->etat != ETAT_JEU) /* next level not found */
            {
                return;
            }
        }
        else if (resultat == RES_GAME_OVER)
        {
            partie->etat = ETAT_GAMEOVER;
            fin_de_partie(partie);
            return;
        }
        else if (resultat == RES_SAUVEGARDE)
        {
            return; /* back to the menu */
        }
        /* RES_VIE_PERDUE: just play the level again */
        else if (resultat == RES_QUITTER)
        {
            partie->etat = ETAT_MENU; /* abandoned: back to the menu */
            return;
        }
    }
}

/* ---------------------------------------------------------------------
 * redessiner
 * Draws the whole screen: board, information (level, lives, score,
 * time), help for the keys, and the PAUSE message if the game is
 * paused.
 * We first put the cursor at the top-left corner (line 0, column 0)
 * and draw over the old picture. It flickers much less than clearing
 * the screen every time.
 * Parameter: partie [IN] the game to draw (read only).
 * --------------------------------------------------------------------- */
static void redessiner(const Partie *partie)
{
    Position origine = {0, 0};

    positionner_curseur(origine);
    afficher_plateau(partie);
    afficher_infos(partie);
    afficher_touches();

    if (jeu_en_pause(partie))
    {
        afficher_pause();
    }
}

/* ---------------------------------------------------------------------
 * balle_tue_snoopy
 * Tells if the ball kills Snoopy right now: the ball exists, is on the
 * same square as Snoopy, and Snoopy is not invincible.
 * Parameter: partie [IN] the game (read only).
 * Returns: 1 if Snoopy is touched, 0 if not.
 * --------------------------------------------------------------------- */
static int balle_tue_snoopy(const Partie *partie)
{
    if (partie->snoopy.invincible)
    {
        return 0;
    }
    if (!case_valide(partie->balle.position)) /* level without ball */
    {
        return 0;
    }
    return collision_balle_snoopy(&partie->balle, &partie->snoopy);
}

/* ---------------------------------------------------------------------
 * lancer_niveau
 * The loop of one level. Every turn (about every 20 ms):
 *   1. read a key (without waiting) and execute it;
 *   2. if the 4 birds are collected: level won;
 *   3. if the game is not paused: update the timer, update the
 *      disappearing blocks, move the ball when it is time
 *      (every DELAI_BALLE_MS);
 *   4. if Snoopy died (ball, trap, or time over): lose a life;
 *   5. redraw the screen ONLY if something changed;
 *   6. sleep a few milliseconds so the processor is not used at 100%.
 * Parameter: partie [IN/OUT] the running game.
 * Returns: RES_NIVEAU_REUSSI, RES_VIE_PERDUE (level restarted),
 *          RES_GAME_OVER (no life left) or RES_SAUVEGARDE.
 * --------------------------------------------------------------------- */
int lancer_niveau(Partie *partie)
{
    int touche;
    int resultat;
    int mort;
    int a_redessiner;
    int dernier_temps;
    unsigned long dernier_balle;
    unsigned long maintenant;

    effacer_ecran();
    redessiner(partie);

    dernier_temps = partie->timer.temps_restant;
    dernier_balle = GetTickCount(); /* time in milliseconds */

    for (;;)
    {
        mort = 0;
        a_redessiner = 0;

        /* 1. Keyboard */
        touche = lire_touche();
        if (touche != 0)
        {
            resultat = traiter_touche(partie, touche);
            if (resultat == RES_SAUVEGARDE || resultat == RES_QUITTER)
            {
                return resultat;
            }
            if (resultat == RES_MORT || balle_tue_snoopy(partie))
            {
                mort = 1;
            }
            a_redessiner = 1;
        }

        /* 2. Victory: the last bird was just taken */
        if (!mort && niveau_resolu(partie))
        {
            redessiner(partie);
            return RES_NIVEAU_REUSSI;
        }

        /* 3. Time, blocks and ball (nothing moves during the pause) */
        if (!mort && !jeu_en_pause(partie))
        {
            maj_timer(&partie->timer);

            if (temps_ecoule(&partie->timer))
            {
                mort = 1; /* time over = lose a life */
            }
            if (partie->timer.temps_restant != dernier_temps)
            {
                dernier_temps = partie->timer.temps_restant;
                a_redessiner = 1; /* the clock changed */
            }

            gerer_bloc_disparition(partie);

            maintenant = GetTickCount();
            if (case_valide(partie->balle.position) &&
                maintenant - dernier_balle >= DELAI_BALLE_MS)
            {
                deplacer_balle(partie);
                dernier_balle = maintenant;
                a_redessiner = 1;

                if (balle_tue_snoopy(partie))
                {
                    mort = 1;
                }
            }
        }

        /* 4. Death: lose a life, then restart or Game Over */
        if (mort)
        {
            gerer_mort(partie);

            if (est_gameover(partie))
            {
                return RES_GAME_OVER;
            }
            return RES_VIE_PERDUE;
        }

        /* 5. Redraw only if needed */
        if (a_redessiner)
        {
            redessiner(partie);
        }

        /* 6. Small rest */
        Sleep(DELAI_BOUCLE_MS);
    }
}

/* ---------------------------------------------------------------------
 * lire_touche
 * Reads a key WITHOUT waiting and WITHOUT ENTER.
 *   - _kbhit() says if a key is waiting; if not we return 0 at once
 *     (so the game never freezes waiting for you);
 *   - _getch() reads the key;
 *   - the 4 arrow keys send 2 codes (0 or 0xE0, then 72/80/75/77); we
 *     turn them into the move keys of config.h, so the arrows work as
 *     well as the letter keys;
 *   - tolower makes 'P' and 'p' the same key.
 * Returns: 0 if no key, otherwise the key code.
 * --------------------------------------------------------------------- */
int lire_touche(void)
{
    int c;

    if (!_kbhit())
    {
        return 0;
    }

    c = _getch();

    if (c == 0 || c == 0xE0) /* special key: read the 2nd code */
    {
        c = _getch();
        switch (c)
        {
        case 72:
            return TOUCHE_HAUT; /* arrow up    */
        case 80:
            return TOUCHE_BAS; /* arrow down  */
        case 75:
            return TOUCHE_GAUCHE; /* arrow left  */
        case 77:
            return TOUCHE_DROITE; /* arrow right */
        default:
            return 0; /* other special key: ignore */
        }
    }

    return tolower((unsigned char)c);
}

/* ---------------------------------------------------------------------
 * basculer_pause
 * Pause key: if the game is paused, resume it; if not, pause it.
 * activer_pause / desactiver_pause also stop and restart the timer.
 * When we resume we clear the screen, to erase the PAUSE message.
 * Parameter: partie [IN/OUT] the running game.
 * --------------------------------------------------------------------- */
static void basculer_pause(Partie *partie)
{
    if (jeu_en_pause(partie))
    {
        desactiver_pause(partie);
        effacer_ecran();
    }
    else
    {
        activer_pause(partie);
    }
}

/* ---------------------------------------------------------------------
 * casser_devant
 * Break key: if the square in front of Snoopy (in the last direction
 * he moved) holds a breakable block, we ask the blocs module to
 * break it. Otherwise nothing happens.
 * Parameter: partie [IN/OUT] the running game.
 * --------------------------------------------------------------------- */
static void casser_devant(Partie *partie)
{
    Position devant;

    devant.ligne = partie->snoopy.position.ligne + derniere_dl;
    devant.colonne = partie->snoopy.position.colonne + derniere_dc;

    if (case_valide(devant) &&
        lire_case(&partie->niveau, devant) == CASE_CASSABLE)
    {
        gerer_bloc_cassable(partie, devant);
    }
}

/* ---------------------------------------------------------------------
 * sauvegarder_et_quitter
 * Save key: asks the player for a file name, saves the game, then the
 * game is left (back to the menu).
 * The timer is paused while the player types, so typing time is not
 * taken from the level time.
 * If the save fails, we say so, resume the game and carry on playing.
 * Parameter: partie [IN/OUT] the running game.
 * Returns: RES_SAUVEGARDE if saved, RES_OK if the save failed.
 * --------------------------------------------------------------------- */
static int sauvegarder_et_quitter(Partie *partie)
{
    char nom[LONGUEUR_NOM];
    int etait_en_pause = jeu_en_pause(partie);

    if (!etait_en_pause)
    {
        activer_pause(partie); /* stop the clock */
    }

    effacer_ecran();
    demander_nom_fichier(nom, LONGUEUR_NOM);

    if (sauvegarder_partie(nom, partie))
    {
        printf("\n  Partie sauvegardee. Retour au menu.\n");
        Sleep(1200);
        return RES_SAUVEGARDE;
    }

    printf("\n  Erreur : la sauvegarde a echoue.\n");
    Sleep(1500);

    if (!etait_en_pause)
    {
        desactiver_pause(partie); /* start the clock again */
    }
    effacer_ecran();
    return RES_OK;
}

////////
/* ---------------------------------------------------------------------
 * confirmer_quitter
 * Quit key: asks "Quit without saving ?". The timer is paused while
 * the question is shown. If the player says no, the game goes on.
 * Parameter: partie [IN/OUT] the running game.
 * Returns: 1 if the player really wants to quit, 0 if not.
 * --------------------------------------------------------------------- */
static int confirmer_quitter(Partie *partie)
{
    int rep;
    int etait_en_pause = jeu_en_pause(partie);

    if (!etait_en_pause)
    {
        activer_pause(partie); /* stop the clock */
    }

    printf("\n  Quitter sans sauvegarder ? (o/n) ");
    do
    {
        rep = tolower(_getch());
    } while (rep != 'o' && rep != 'n');

    if (rep == 'o')
    {
        return 1;
    }

    if (!etait_en_pause)
    {
        desactiver_pause(partie); /* start the clock again */
    }
    effacer_ecran();
    return 0;
}

/* ---------------------------------------------------------------------
 * traiter_touche
 * Does what a key asks:
 *   - P : pause / resume (always allowed);
 *   - S : save and go back to the menu (always allowed);
 *   - while paused, every other key is ignored: Snoopy cannot move;
 *   - C : break the block in front of Snoopy;
 *   - move keys: dl = change of line (-1 up, +1 down), dc = change of
 *     column (-1 left, +1 right). deplacer_snoopy() does the move
 *     itself and handles walls, blocks, birds and traps.
 * Any other key does nothing.
 * Parameters: partie [IN/OUT] the running game
 *             touche [IN]     key given by lire_touche()
 * Returns: RES_SAUVEGARDE, or the result of deplacer_snoopy
 *          (RES_OK, RES_BLOQUE, RES_MORT, RES_OISEAU), or RES_OK.
 * --------------------------------------------------------------------- */
int traiter_touche(Partie *partie, int touche)
{
    int dl = 0;
    int dc = 0;

    if (touche == TOUCHE_PAUSE)
    {
        basculer_pause(partie);
        return RES_OK;
    }

    if (touche == TOUCHE_SAUVER)
    {
        return sauvegarder_et_quitter(partie);
    }
    if (touche == TOUCHE_QUITTER)
    {
        return confirmer_quitter(partie) ? RES_QUITTER : RES_OK;
    }
    if (jeu_en_pause(partie))
    {
        return RES_OK; /* frozen */
    }

    if (touche == TOUCHE_CASSER)
    {
        casser_devant(partie);
        return RES_OK;
    }

    if (touche == TOUCHE_HAUT)
        dl = -1;
    else if (touche == TOUCHE_BAS)
        dl = +1;
    else if (touche == TOUCHE_GAUCHE)
        dc = -1;
    else if (touche == TOUCHE_DROITE)
        dc = +1;
    else
        return RES_OK; /* not a known key */

    derniere_dl = dl; /* remember the direction */
    derniere_dc = dc;

    return deplacer_snoopy(partie, dl, dc);
}

/* ---------------------------------------------------------------------
 * gerer_mort
 * What happens when Snoopy dies (ball, trap block, or time over):
 *   1. Snoopy is marked dead;
 *   2. one life is removed;
 *   3. a message is shown for 1.5 seconds;
 *   4. if lives remain, the level restarts from the beginning;
 *      if not, the state becomes ETAT_GAMEOVER (the caller tests
 *      est_gameover() and ends the game).
 * Parameter: partie [IN/OUT] the running game.
 * --------------------------------------------------------------------- */
void gerer_mort(Partie *partie)
{
    snoopy_mort(partie);
    retirer_vie(partie);

    effacer_ecran();
    printf("\n\n  Vous avez perdu une vie !\n");
    printf("  Vies restantes : %d\n", partie->vies);
    Sleep(1500);

    if (est_gameover(partie))
    {
        partie->etat = ETAT_GAMEOVER;
    }
    else
    {
        recommencer_niveau(partie);
    }
}

/* ---------------------------------------------------------------------
 * niveau_suivant
 * A level was just won:
 *   1. add the level score (time left x POINTS_PAR_SEC) to the total;
 *   2. if it was the last level, the state becomes ETAT_VICTOIRE;
 *   3. otherwise load the next level and show the screen with the
 *      score and the PASSWORD of the next level;
 *   4. wait for a key, then prepare the next level, so its 120 s
 *      only start when the player is ready.
 * If the next level file is missing, we say so and the state becomes
 * ETAT_MENU (the game stops and goes back to the menu).
 * Parameter: partie [IN/OUT] the running game.
 * --------------------------------------------------------------------- */
void niveau_suivant(Partie *partie)
{
    int suivant;
    int avec_balle;

    ajouter_score(partie);

    if (partie->niveau.numero >= NB_NIVEAUX)
    {
        partie->etat = ETAT_VICTOIRE;
        return;
    }

    suivant = partie->niveau.numero + 1;

    if (!charger_niveau(&partie->niveau, suivant))
    {
        effacer_ecran();
        printf("\n  Impossible de charger le niveau %d.\n", suivant);
        printf("  Verifiez le dossier \"%s\".\n", DOSSIER_NIVEAUX);
        Sleep(2500);
        partie->etat = ETAT_MENU;
        return;
    }

    avec_balle = grille_contient(&partie->niveau, CASE_BALLE);
    trouver_positions(partie);

    effacer_ecran();
    printf("\n  Niveau termine !\n");
    printf("  Score actuel : %d\n\n", partie->score);
    afficher_mdp_suivant(suivant);
    printf("\n  Appuyez sur une touche pour commencer le niveau %d...",
           suivant);
    _getch();

    preparer_niveau(partie, avec_balle);
}

/* ---------------------------------------------------------------------
 * recommencer_niveau
 * Reloads the current level from the start after a lost life: grid,
 * Snoopy, ball and timer go back to their starting values. Lives and
 * score are kept.
 * First we note if the level has a ball (the ball position is valid),
 * because the reload may overwrite it. reinitialiser_niveau() (niveau
 * module) reloads; preparer_niveau() then sets Snoopy, ball and a
 * fresh timer of TEMPS_MAX seconds.
 * Parameter: partie [IN/OUT] the running game.
 * --------------------------------------------------------------------- */
void recommencer_niveau(Partie *partie)
{
    int avec_balle = case_valide(partie->balle.position);

    reinitialiser_niveau(partie);
    preparer_niveau(partie, avec_balle);
}

/* ---------------------------------------------------------------------
 * lire_nom
 * Reads the player's name at the end of the game, key by key (no
 * ENTER problems). ENTER ends it, BACKSPACE erases the last letter.
 * A space becomes '_' because the scores file stores "name score" on
 * one line, and a space inside the name would break it.
 * If the player types nothing, the name is "JOUEUR".
 * Parameters: dest   [OUT] array that receives the name
 *             taille [IN]  size of the array (end '\0' included)
 * --------------------------------------------------------------------- */
static void lire_nom(char *dest, int taille)
{
    int longueur = 0;
    int c;

    for (;;)
    {
        c = _getch();

        if (c == 0 || c == 0xE0) /* special key: ignore it */
        {
            _getch();
        }
        else if (c == '\r') /* ENTER: stop */
        {
            break;
        }
        else if (c == '\b') /* BACKSPACE */
        {
            if (longueur > 0)
            {
                longueur--;
                printf("\b \b");
            }
        }
        else if (c >= 32 && c < 127 && longueur < taille - 1)
        {
            if (c == ' ')
            {
                c = '_';
            }
            dest[longueur++] = (char)c;
            putchar(c);
        }
    }

    dest[longueur] = '\0';
    putchar('\n');

    if (longueur == 0)
    {
        strcpy(dest, "JOUEUR");
    }
}

/* ---------------------------------------------------------------------
 * fin_de_partie
 * End of the game (Game Over or victory):
 *   1. shows the right end screen (it waits for a key);
 *   2. shows the final score and asks the player's name;
 *   3. saves "name score" in the scores file;
 *   4. returns, so the menu is drawn again.
 * Parameter: partie [IN/OUT] the finished game.
 * --------------------------------------------------------------------- */
void fin_de_partie(Partie *partie)
{
    char nom[LONGUEUR_NOM];

    if (partie->etat == ETAT_VICTOIRE)
    {
        afficher_victoire(partie);
    }
    else
    {
        afficher_gameover(partie);
    }

    effacer_ecran();
    printf("\n  Votre score : %d\n", partie->score);
    printf("  Entrez votre nom : ");
    lire_nom(nom, LONGUEUR_NOM);

    if (sauver_score(nom, partie->score))
    {
        printf("\n  Score enregistre.\n");
    }
    else
    {
        printf("\n  Impossible d'enregistrer le score.\n");
    }
    Sleep(1200);
}
