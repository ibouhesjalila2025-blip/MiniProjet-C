/* =====================================================================
 * sauvegarde.c : Sauvegarde et chargement d'une partie
 * Proprietaire : M4
 * Les prototypes (avec parametres IN/OUT) sont commentes dans sauvegarde.h.
 *
 * Format du fichier (texte), dans CET ORDRE (lecture = ecriture) :
 *   1. SNOOPY_SAVE 1                    (marque + version du format)
 *   2. numero_du_niveau
 *   3. vies score temps_restant
 *   4. snoopy : ligne colonne oiseaux_recuperes invincible
 *   5. balle  : ligne colonne dir_ligne dir_colonne gelee
 *   6. grille        (NB_LIGNES lignes de NB_COLONNES entiers)
 *   7. deja_pousse   (idem)
 *   8. etat_blocs    (idem)
 * Si on modifie ce format, modifier l'ecriture ET la lecture.
 * ===================================================================== */

#include <stdio.h>
#include <string.h>
#include "sauvegarde.h"
#include "temps.h"
#include "motdepasse.h"

#define MARQUE_SAUVEGARDE "SNOOPY_SAVE"
#define VERSION_SAUVEGARDE 1

/* Ecrit un tableau d'entiers NB_LIGNES x NB_COLONNES. */
static void ecrire_matrice(FILE *f, const int m[NB_LIGNES][NB_COLONNES])
{
    int l, c;

    for (l = 0; l < NB_LIGNES; l++)
    {
        for (c = 0; c < NB_COLONNES; c++)
        {
            fprintf(f, "%d ", m[l][c]);
        }
        fprintf(f, "\n");
    }
}

/* Lit un tableau d'entiers NB_LIGNES x NB_COLONNES.
 * @return 1 si tout est lu, 0 sinon */
static int lire_matrice(FILE *f, int m[NB_LIGNES][NB_COLONNES])
{
    int l, c;

    for (l = 0; l < NB_LIGNES; l++)
    {
        for (c = 0; c < NB_COLONNES; c++)
        {
            if (fscanf(f, "%d", &m[l][c]) != 1)
            {
                return 0;
            }
        }
    }
    return 1;
}

/* Position dans le plateau ? (1 = oui) */
static int position_ok(int ligne, int colonne)
{
    return (ligne >= 0 && ligne < NB_LIGNES && colonne >= 0 && colonne < NB_COLONNES);
}

void demander_nom_fichier(char *nom, int taille)
{
    int c;
    int len;

    printf("Nom du fichier de sauvegarde : ");
    fflush(stdout);

    if (fgets(nom, taille, stdin) == NULL)
    {
        nom[0] = '\0';
        return;
    }

    len = (int)strlen(nom);
    if (len > 0 && nom[len - 1] == '\n')
    {
        nom[len - 1] = '\0'; /* on enleve le retour a la ligne */
    }
    else
    {
        /* Saisie trop longue : on vide le reste de la ligne. */
        while ((c = getchar()) != '\n' && c != EOF)
        {
        }
    }
}

int sauvegarder_partie(const char *nom_fichier, const Partie *partie)
{
    FILE *f;
    int l, c;
    int ok;

    f = fopen(nom_fichier, "w");
    if (f == NULL)
    {
        return 0;
    }

    fprintf(f, "%s %d\n", MARQUE_SAUVEGARDE, VERSION_SAUVEGARDE);
    fprintf(f, "%d\n", partie->niveau.numero);
    fprintf(f, "%d %d %d\n", partie->vies, partie->score, partie->timer.temps_restant);
    fprintf(f, "%d %d %d %d\n", partie->snoopy.position.ligne, partie->snoopy.position.colonne,
            partie->snoopy.oiseaux_recuperes, partie->snoopy.invincible);
    fprintf(f, "%d %d %d %d %d\n", partie->balle.position.ligne, partie->balle.position.colonne,
            partie->balle.dir_ligne, partie->balle.dir_colonne, partie->balle.gelee);

    /* La grille est un enum : on l'ecrit comme des entiers. */
    for (l = 0; l < NB_LIGNES; l++)
    {
        for (c = 0; c < NB_COLONNES; c++)
        {
            fprintf(f, "%d ", (int)partie->niveau.grille[l][c]);
        }
        fprintf(f, "\n");
    }
    ecrire_matrice(f, partie->niveau.deja_pousse);
    ecrire_matrice(f, partie->niveau.etat_blocs);

    ok = (ferror(f) == 0);
    if (fclose(f) != 0)
    {
        ok = 0;
    }
    return ok;
}

int charger_partie(const char *nom_fichier, Partie *partie)
{
    FILE *f;
    Partie p; /* partie temporaire : on ne modifie la vraie qu'en cas de succes */
    char marque[32];
    int version, temps, l, c, v;
    const char *mdp;

    f = fopen(nom_fichier, "r");
    if (f == NULL)
    {
        return 0;
    }

    memset(&p, 0, sizeof(p));

    /* 1. marque et version */
    if (fscanf(f, "%31s %d", marque, &version) != 2 ||
        strcmp(marque, MARQUE_SAUVEGARDE) != 0 || version != VERSION_SAUVEGARDE)
    {
        fclose(f);
        return 0;
    }
    /* 2. niveau */
    if (fscanf(f, "%d", &p.niveau.numero) != 1 ||
        p.niveau.numero < 1 || p.niveau.numero > NB_NIVEAUX)
    {
        fclose(f);
        return 0;
    }
    /* 3. vies, score, temps */
    if (fscanf(f, "%d %d %d", &p.vies, &p.score, &temps) != 3 || p.vies < 1)
    {
        fclose(f);
        return 0;
    }
    /* 4. Snoopy */
    if (fscanf(f, "%d %d %d %d", &p.snoopy.position.ligne, &p.snoopy.position.colonne,
               &p.snoopy.oiseaux_recuperes, &p.snoopy.invincible) != 4 ||
        !position_ok(p.snoopy.position.ligne, p.snoopy.position.colonne))
    {
        fclose(f);
        return 0;
    }
    /* 5. balle (position -1,-1 = niveau sans balle, convention de jeu.c) */
    if (fscanf(f, "%d %d %d %d %d", &p.balle.position.ligne, &p.balle.position.colonne,
               &p.balle.dir_ligne, &p.balle.dir_colonne, &p.balle.gelee) != 5 ||
        !(position_ok(p.balle.position.ligne, p.balle.position.colonne) ||
          (p.balle.position.ligne == -1 && p.balle.position.colonne == -1)) ||
        (p.balle.dir_ligne != -1 && p.balle.dir_ligne != 1) ||
        (p.balle.dir_colonne != -1 && p.balle.dir_colonne != 1))
    {
        fclose(f);
        return 0;
    }
    /* 6. grille (valeurs 0 a 9 seulement) */
    for (l = 0; l < NB_LIGNES; l++)
    {
        for (c = 0; c < NB_COLONNES; c++)
        {
            if (fscanf(f, "%d", &v) != 1 || v < CASE_VIDE || v > CASE_OISEAU)
            {
                fclose(f);
                return 0;
            }
            p.niveau.grille[l][c] = (TypeCase)v;
        }
    }
    /* 7 et 8. tableaux annexes */
    if (!lire_matrice(f, p.niveau.deja_pousse) || !lire_matrice(f, p.niveau.etat_blocs))
    {
        fclose(f);
        return 0;
    }
    fclose(f);

    /* Tout est valide : on complete la partie puis on la copie. */
    mdp = mdp_du_niveau(p.niveau.numero);
    if (mdp != NULL)
    {
        strncpy(p.niveau.mot_de_passe, mdp, sizeof(p.niveau.mot_de_passe) - 1);
        p.niveau.mot_de_passe[sizeof(p.niveau.mot_de_passe) - 1] = '\0';
    }
    p.snoopy.vivant = 1;
    p.balle.gelee = (p.balle.gelee != 0) ? 1 : 0;
    p.etat = ETAT_JEU;
    reprendre_timer(&p.timer, temps); /* relance le chrono avec le temps sauvegarde */

    *partie = p;
    return 1;
}

int verifier_sauvegarde(const char *nom_fichier)
{
    FILE *f;
    char marque[32];
    int version;
    int ok;

    f = fopen(nom_fichier, "r");
    if (f == NULL)
    {
        return 0;
    }
    ok = (fscanf(f, "%31s %d", marque, &version) == 2 &&
          strcmp(marque, MARQUE_SAUVEGARDE) == 0 && version == VERSION_SAUVEGARDE);
    fclose(f);
    return ok ? 1 : 0;
}
