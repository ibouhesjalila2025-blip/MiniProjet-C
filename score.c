/* =====================================================================
 * score.c : Score, vies, tableau des meilleurs scores
 * Proprietaire : M4
 * Les prototypes (avec parametres IN/OUT) sont commentes dans score.h.
 * ===================================================================== */

#include <stdio.h>
#include <string.h>
#include "score.h"

#ifdef _WIN32
#include <conio.h>
#endif

/* Nombre maximum de lignes lues dans le fichier des scores. */
#define MAX_SCORES 100
/* Nombre de scores affiches dans le classement. */
#define NB_SCORES_AFFICHES 10

/* Attend l'appui sur une touche (sans ENTER sous Windows). */
static void attendre_touche(void)
{
    printf("\nAppuyez sur une touche pour revenir au menu...\n");
#ifdef _WIN32
    _getch();
#else
    getchar();
#endif
}

void init_score(Partie *partie)
{
    partie->score = 0;
}

int calculer_score_niveau(int temps_restant)
{
    if (temps_restant < 0)
    {
        temps_restant = 0;
    }
    return temps_restant * POINTS_PAR_SEC;
}

void ajouter_score(Partie *partie)
{
    partie->score += calculer_score_niveau(partie->timer.temps_restant);
}

void init_vies(Partie *partie)
{
    partie->vies = NB_VIES_DEPART;
}

void retirer_vie(Partie *partie)
{
    if (partie->vies > 0)
    {
        partie->vies--;
    }
}

void ajouter_vie(Partie *partie)
{
    partie->vies++;
}

int est_gameover(const Partie *partie)
{
    return (partie->vies <= 0) ? 1 : 0;
}

int sauver_score(const char *nom_joueur, int score)
{
    FILE *f;
    char nom[LONGUEUR_NOM];
    int i;

    /* Nom vide : on met un nom par defaut. */
    if (nom_joueur == NULL || nom_joueur[0] == '\0')
    {
        strcpy(nom, "Anonyme");
    }
    else
    {
        strncpy(nom, nom_joueur, LONGUEUR_NOM - 1);
        nom[LONGUEUR_NOM - 1] = '\0';
    }

    /* Le fichier est "nom score" : un espace dans le nom casserait la lecture. */
    for (i = 0; nom[i] != '\0'; i++)
    {
        if (nom[i] == ' ' || nom[i] == '\t')
        {
            nom[i] = '_';
        }
    }

    f = fopen(FICHIER_SCORES, "a");
    if (f == NULL)
    {
        return 0;
    }
    fprintf(f, "%s %d\n", nom, score);
    fclose(f);
    return 1;
}

int charger_scores(LigneScore tableau[], int taille_max)
{
    FILE *f;
    int n = 0;
    char nom[LONGUEUR_NOM];
    int score;

    f = fopen(FICHIER_SCORES, "r");
    if (f == NULL)
    {
        return 0; /* pas encore de fichier : aucun score */
    }

    while (n < taille_max && fscanf(f, "%29s %d", nom, &score) == 2)
    {
        strcpy(tableau[n].nom, nom);
        tableau[n].score = score;
        n++;
    }
    fclose(f);
    return n;
}

void trier_scores(LigneScore tableau[], int n)
{
    int i, j;
    LigneScore tmp;

    /* Tri par insertion, du meilleur au moins bon. */
    for (i = 1; i < n; i++)
    {
        tmp = tableau[i];
        j = i - 1;
        while (j >= 0 && tableau[j].score < tmp.score)
        {
            tableau[j + 1] = tableau[j];
            j--;
        }
        tableau[j + 1] = tmp;
    }
}

void afficher_scores(void)
{
    LigneScore tab[MAX_SCORES];
    int n, i;

    n = charger_scores(tab, MAX_SCORES);
    trier_scores(tab, n);

    printf("\n===== MEILLEURS SCORES =====\n\n");
    if (n == 0)
    {
        printf("Aucun score enregistre pour le moment.\n");
    }
    for (i = 0; i < n && i < NB_SCORES_AFFICHES; i++)
    {
        printf("%2d. %-20s %6d\n", i + 1, tab[i].nom, tab[i].score);
    }
    attendre_touche();
}
