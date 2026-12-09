/* =====================================================================
 * niveau.c : Chargement du niveau et acces a la grille
 * Proprietaire : M2
 * Les prototypes (avec parametres IN/OUT) sont commentes dans niveau.h.
 * ===================================================================== */

#include <stdio.h>
#include <string.h>
#include "niveau.h"
#include "snoopy.h"
#include "balle.h"
#include "temps.h"
#include "motdepasse.h"

//
int case_valide(Position p)
{
    return p.ligne >= 0 && p.ligne < NB_LIGNES && p.colonne >= 0 && p.colonne < NB_COLONNES;
}

//
TypeCase lire_case(const Niveau *niveau, Position p)
{
    if (!case_valide(p))
    {
        return CASE_INVINCIBLE; /* hors plateau = mur */
    }
    return niveau->grille[p.ligne][p.colonne];
}

void modifier_case(Niveau *niveau, Position p, TypeCase valeur)
{
    if (case_valide(p))
    {
        niveau->grille[p.ligne][p.colonne] = valeur;
    }
}
//
int charger_niveau(Niveau *niveau, int numero)
{
    char chemin[100];
    char ligne[64];
    const char *mdp;
    FILE *f;
    int i, j;

    if (numero < 1 || numero > NB_NIVEAUX)
    {
        return 0;
    }

    /* chemin du fichier : niveaux/niveau2.txt */
    snprintf(chemin, sizeof(chemin), "%sniveau%d.txt", DOSSIER_NIVEAUX, numero);
    f = fopen(chemin, "r");
    if (f == NULL)
    {
        return 0; /* fichier absent */
    }

    memset(niveau->deja_pousse, 0, sizeof(niveau->deja_pousse));
    memset(niveau->etat_blocs, 0, sizeof(niveau->etat_blocs));

    for (i = 0; i < NB_LIGNES; i++)
    {
        if (fgets(ligne, sizeof(ligne), f) == NULL)
        {
            fclose(f);
            return 0; /* il manque des lignes */
        }
        for (j = 0; j < NB_COLONNES; j++)
        {
            if (ligne[j] < '0' || ligne[j] > '9')
            {
                fclose(f);
                return 0; /* ligne trop courte ou caractere invalide */
            }
            /* '7' - '0' = 7 : le caractere devient le chiffre */
            niveau->grille[i][j] = (TypeCase)(ligne[j] - '0');

            /* convention : etat_blocs = 1 pour un bloc 5 visible au depart */
            if (niveau->grille[i][j] == CASE_DISPARAIT)
            {
                niveau->etat_blocs[i][j] = 1;
            }
        }
    }
    fclose(f);

    niveau->numero = numero;
    mdp = mdp_du_niveau(numero);
    if (mdp != NULL)
    {
        snprintf(niveau->mot_de_passe, LONGUEUR_MDP, "%s", mdp);
    }
    else
    {
        niveau->mot_de_passe[0] = '\0';
    }
    return 1;
}

//
void trouver_positions(Partie *partie)
{
    int i, j;
    Position p;

    for (i = 0; i < NB_LIGNES; i++)
    {
        for (j = 0; j < NB_COLONNES; j++)
        {
            p.ligne = i;
            p.colonne = j;
            if (partie->niveau.grille[i][j] == CASE_SNOOPY)
            {
                init_snoopy(&partie->snoopy, p);
                partie->niveau.grille[i][j] = CASE_VIDE; /* Snoopy n'est plus dans la grille */
            }
            else if (partie->niveau.grille[i][j] == CASE_BALLE)
            {
                init_balle(&partie->balle, p);
                partie->niveau.grille[i][j] = CASE_VIDE;
            }
        }
    }
}

//
int niveau_resolu(const Partie *partie)
{
    return partie->snoopy.oiseaux_recuperes >= NB_OISEAUX;
}
//
int compter_oiseaux(const Niveau *niveau)
{
    int i, j, n = 0;
    for (i = 0; i < NB_LIGNES; i++)
    {
        for (j = 0; j < NB_COLONNES; j++)
        {
            if (niveau->grille[i][j] == CASE_OISEAU)
            {
                n++;
            }
        }
    }
    return n;
}
//
void reinitialiser_niveau(Partie *partie)
{
    /* recharge le niveau courant : vies et score ne changent pas */
    if (!charger_niveau(&partie->niveau, partie->niveau.numero))
    {
        return;
    }
    trouver_positions(partie);
    init_timer(&partie->timer);
    partie->etat = ETAT_JEU;
}
