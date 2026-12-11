/* =====================================================================
 * affichage.c : Affichage console, couleurs, curseur
 * Proprietaire : M3
 * Les prototypes (avec parametres IN/OUT) sont commentes dans affichage.h.
 *
 * Tout passe par l'API console de Windows (windows.h) : pas de
 * system("cls"), donc pas de clignotement. Chaque fonction place elle-meme
 * le curseur a SA ligne, on peut donc les appeler dans n'importe quel ordre.
 *
 * Disposition de l'ecran (numero de ligne, 0 = haut de la console) :
 *   ligne 0         : niveau, vies, score, oiseaux   (afficher_infos)
 *   ligne 1         : barre du temps                 (afficher_timer)
 *   lignes 2 a 13   : cadre + plateau                (afficher_plateau)
 *   lignes 15 et 16 : aide des touches               (afficher_touches)
 *   ligne 18        : message PAUSE                  (afficher_pause)
 * Pour deplacer un element, il suffit de changer les #define ci-dessous.
 * ===================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <windows.h>

#include "affichage.h"
#include "temps.h" /* temps_en_unites (barre du temps) */

/* ---- Disposition (modifiable) ---- */
#define MARGE_GAUCHE 2 /* colonnes vides a gauche de tout l'affichage */
#define LIGNE_INFOS 0
#define LIGNE_TIMER 1
#define LIGNE_CADRE_HAUT 2
#define LIGNE_PLATEAU 3 /* premiere ligne de cases (le cadre bas est juste apres) */
#define LIGNE_TOUCHES (LIGNE_PLATEAU + NB_LIGNES + 2)
#define LIGNE_PAUSE (LIGNE_TOUCHES + 3)

/* Chaque case est dessinee sur 2 colonnes (caractere + espace) :
 * une case de console est 2 fois plus haute que large, ca rend le plateau plus carre. */

/* ---- Caracteres du cadre et de la barre (page de code 850) ---- */
#define CADRE_HG 0xC9         /* coin haut gauche  */
#define CADRE_HD 0xBB         /* coin haut droit   */
#define CADRE_BG 0xC8         /* coin bas gauche   */
#define CADRE_BD 0xBC         /* coin bas droit    */
#define CADRE_H 0xCD          /* trait horizontal  */
#define CADRE_V 0xBA          /* trait vertical    */
#define CAR_BARRE_PLEINE 0xDB /* unite de temps restante */
#define CAR_BARRE_VIDE 0xB0   /* unite de temps ecoulee  */

/* ---- Couleurs propres a l'affichage ---- */
#define BRILLANT 8 /* ajouter a une couleur de config.h pour l'eclaircir */
#define COULEUR_CADRE COULEUR_GRIS
#define COULEUR_SNOOPY (COULEUR_CLAIR)
#define COULEUR_SNOOPY_INVINCIBLE (COULEUR_JAUNE + BRILLANT)
#define COULEUR_BALLE (COULEUR_ROUGE + BRILLANT)

/* ---------------------------------------------------------------------
 * Fonctions privees (static = invisibles hors de ce fichier)
 * --------------------------------------------------------------------- */

/* Place le curseur a (ligne, colonne) de l'ecran. */
static void aller_a(int ligne, int colonne)
{
    Position p;

    p.ligne = ligne;
    p.colonne = colonne;
    positionner_curseur(p);
}

/* Affiche n fois le meme caractere. */
static void repeter_car(unsigned char car, int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        putchar(car);
    }
}

/* Position dans le plateau ? (1 = oui). Sert a savoir si la balle existe :
 * dans un niveau sans balle, jeu.c la met en (-1, -1). */
static int dans_plateau(Position p)
{
    return (p.ligne >= 0 && p.ligne < NB_LIGNES && p.colonne >= 0 && p.colonne < NB_COLONNES);
}

/* Couleur d'affichage d'un type de case. */
static int couleur_de_case(TypeCase type)
{
    switch (type)
    {
    case CASE_CASSABLE:
        return COULEUR_JAUNE;
    case CASE_FLECHE:
        return COULEUR_CYAN;
    case CASE_PIEGE:
        return COULEUR_ROUGE;
    case CASE_INVINCIBLE:
        return COULEUR_GRIS;
    case CASE_DISPARAIT:
        return COULEUR_VIOLET;
    case CASE_POUSSABLE:
        return COULEUR_BLEU + BRILLANT;
    case CASE_OISEAU:
        return COULEUR_VERT + BRILLANT;
    default:
        return COULEUR_BLANC;
    }
}

/* ---------------------------------------------------------------------
 * Fonctions publiques (documentees dans affichage.h)
 * --------------------------------------------------------------------- */

void effacer_ecran(void)
{
    HANDLE sortie = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    COORD origine = {0, 0};
    DWORD ecrits;
    DWORD taille;

    fflush(stdout); /* le texte en attente part avant l'effacement */

    if (!GetConsoleScreenBufferInfo(sortie, &info))
    {
        system("cls"); /* secours si l'API echoue (sortie redirigee...) */
        return;
    }

    /* On remplit tout le tampon de la console avec des espaces,
     * dans la couleur courante, puis on remet le curseur en haut a gauche. */
    taille = (DWORD)info.dwSize.X * (DWORD)info.dwSize.Y;
    FillConsoleOutputCharacterA(sortie, ' ', taille, origine, &ecrits);
    FillConsoleOutputAttribute(sortie, info.wAttributes, taille, origine, &ecrits);
    SetConsoleCursorPosition(sortie, origine);
}

void positionner_curseur(Position p)
{
    COORD c;

    fflush(stdout); /* sinon le texte en attente apparaitrait au mauvais endroit */

    c.X = (SHORT)p.colonne; /* colonne = x */
    c.Y = (SHORT)p.ligne;   /* ligne   = y */
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void cacher_curseur(void)
{
    CONSOLE_CURSOR_INFO info;

    info.dwSize = 1; /* doit rester entre 1 et 100, meme si invisible */
    info.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

void set_couleur(int texte, int fond)
{
    fflush(stdout); /* le texte deja ecrit garde son ancienne couleur */

    /* Attribut Windows : 4 bits de fond (poids fort) + 4 bits de texte. */
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),
                            (WORD)(((fond & 0x0F) << 4) | (texte & 0x0F)));
}

unsigned char caractere_de_case(TypeCase type)
{
    switch (type)
    {
    case CASE_CASSABLE:
        return CAR_CASSABLE;
    case CASE_FLECHE:
        return CAR_FLECHE;
    case CASE_PIEGE:
        return CAR_PIEGE;
    case CASE_INVINCIBLE:
        return CAR_INVINCIBLE;
    case CASE_DISPARAIT:
        return CAR_DISPARAIT;
    case CASE_POUSSABLE:
        return CAR_POUSSABLE;
    case CASE_SNOOPY:
        return CAR_SNOOPY;
    case CASE_BALLE:
        return CAR_BALLE;
    case CASE_OISEAU:
        return CAR_OISEAU;
    case CASE_VIDE:
    default:
        return CAR_VIDE;
    }
}

void afficher_plateau(const Partie *partie)
{
    int l, c;
    int couleur, couleur_courante;
    unsigned char car;
    TypeCase type;
    int balle_presente = dans_plateau(partie->balle.position);

    /* Cadre du haut */
    aller_a(LIGNE_CADRE_HAUT, MARGE_GAUCHE);
    set_couleur(COULEUR_CADRE, COULEUR_NOIR);
    putchar(CADRE_HG);
    repeter_car(CADRE_H, 2 * NB_COLONNES);
    putchar(CADRE_HD);

    /* Les NB_LIGNES lignes du plateau */
    for (l = 0; l < NB_LIGNES; l++)
    {
        aller_a(LIGNE_PLATEAU + l, MARGE_GAUCHE);
        couleur_courante = COULEUR_CADRE;
        set_couleur(couleur_courante, COULEUR_NOIR);
        putchar(CADRE_V);

        for (c = 0; c < NB_COLONNES; c++)
        {
            /* Priorite d'affichage : Snoopy, puis la balle, puis le decor.
             * (Snoopy et la balle ne sont pas dans la grille : ce sont
             * des structures a part.) */
            if (partie->snoopy.position.ligne == l && partie->snoopy.position.colonne == c)
            {
                car = caractere_de_case(CASE_SNOOPY);
                couleur = partie->snoopy.invincible ? COULEUR_SNOOPY_INVINCIBLE : COULEUR_SNOOPY;
            }
            else if (balle_presente && partie->balle.position.ligne == l &&
                     partie->balle.position.colonne == c)
            {
                car = caractere_de_case(CASE_BALLE);
                couleur = COULEUR_BALLE;
            }
            else
            {
                type = partie->niveau.grille[l][c];
                car = caractere_de_case(type);
                couleur = couleur_de_case(type);
            }

            /* On ne change la couleur que si elle est differente de la precedente. */
            if (couleur != couleur_courante)
            {
                set_couleur(couleur, COULEUR_NOIR);
                couleur_courante = couleur;
            }
            putchar(car);
            putchar(' ');
        }

        set_couleur(COULEUR_CADRE, COULEUR_NOIR);
        putchar(CADRE_V);
    }

    /* Cadre du bas */
    aller_a(LIGNE_PLATEAU + NB_LIGNES, MARGE_GAUCHE);
    putchar(CADRE_BG);
    repeter_car(CADRE_H, 2 * NB_COLONNES);
    putchar(CADRE_BD);

    set_couleur(COULEUR_BLANC, COULEUR_NOIR); /* couleur normale pour la suite */
}

void afficher_infos(const Partie *partie)
{
    aller_a(LIGNE_INFOS, MARGE_GAUCHE);
    set_couleur(COULEUR_CLAIR, COULEUR_NOIR);

    /* Largeurs fixes (%6d) et espaces a la fin : on redessine par-dessus
     * l'ancien affichage, il ne doit rester aucun vieux caractere. */
    printf("Niveau : %d   Vies : %d   Score : %6d   Oiseaux : %d/%d    ",
           partie->niveau.numero, partie->vies, partie->score,
           partie->snoopy.oiseaux_recuperes, NB_OISEAUX);

    afficher_timer(&partie->timer);
    set_couleur(COULEUR_BLANC, COULEUR_NOIR);
}

void afficher_touches(void)
{
    aller_a(LIGNE_TOUCHES, MARGE_GAUCHE);
    set_couleur(COULEUR_BLANC, COULEUR_NOIR);
    printf("Deplacer : %c %c %c %c (haut, bas, gauche, droite) ou les fleches",
           toupper((unsigned char)TOUCHE_HAUT), toupper((unsigned char)TOUCHE_BAS),
           toupper((unsigned char)TOUCHE_GAUCHE), toupper((unsigned char)TOUCHE_DROITE));

    aller_a(LIGNE_TOUCHES + 2, MARGE_GAUCHE);
    printf("%c : Casser un bloc       %c : Pause",
           toupper((unsigned char)TOUCHE_CASSER),
           toupper((unsigned char)TOUCHE_PAUSE));

    aller_a(LIGNE_TOUCHES + 3, MARGE_GAUCHE);
    printf("%c : Sauvegarder          %c : Menu",
           toupper((unsigned char)TOUCHE_SAUVER),
           toupper((unsigned char)TOUCHE_QUITTER));
}

void afficher_timer(const Timer *timer)
{
    /* 1 case de la barre = SEC_PAR_UNITE secondes (2 s dans le jeu original). */
    int total = (TEMPS_MAX + SEC_PAR_UNITE - 1) / SEC_PAR_UNITE;
    int restantes = temps_en_unites(timer);
    int pourcent = timer->temps_restant * 100 / TEMPS_MAX;
    int couleur;

    if (restantes > total)
    {
        restantes = total;
    }
    if (restantes < 0)
    {
        restantes = 0;
    }

    /* Vert au debut, jaune sous 50 %, rouge sous 25 %. */
    if (pourcent > 50)
    {
        couleur = COULEUR_VERT + BRILLANT;
    }
    else if (pourcent > 25)
    {
        couleur = COULEUR_JAUNE + BRILLANT;
    }
    else
    {
        couleur = COULEUR_ROUGE + BRILLANT;
    }

    aller_a(LIGNE_TIMER, MARGE_GAUCHE);

    set_couleur(couleur, COULEUR_NOIR);
    repeter_car(CAR_BARRE_PLEINE, restantes);

    set_couleur(COULEUR_GRIS, COULEUR_NOIR);
    repeter_car(CAR_BARRE_VIDE, total - restantes);

    set_couleur(COULEUR_CLAIR, COULEUR_NOIR);
    printf(" %3d s ", timer->temps_restant);

    set_couleur(COULEUR_BLANC, COULEUR_NOIR);
}

void afficher_pause(void)
{
    aller_a(LIGNE_PAUSE, MARGE_GAUCHE);
    set_couleur(COULEUR_JAUNE + BRILLANT, COULEUR_NOIR);
    printf("*** PAUSE ***  (%c pour reprendre)", toupper((unsigned char)TOUCHE_PAUSE));
    set_couleur(COULEUR_BLANC, COULEUR_NOIR);
}
