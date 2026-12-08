/* =====================================================================
 * motdepasse.c : Mots de passe des niveaux
 * Proprietaire : M4
 * Les prototypes (avec parametres IN/OUT) sont commentes dans motdepasse.h.
 *
 * Pour changer un mot de passe, il suffit de modifier le tableau ci-dessous
 * (un mot par niveau, dans l'ordre ; max LONGUEUR_MDP - 1 caracteres).
 * Si NB_NIVEAUX augmente dans config.h, ajouter un mot de passe ici.
 * ===================================================================== */

#include <stdio.h>
#include <ctype.h>
#include "motdepasse.h"

static const char *const MOTS_DE_PASSE[NB_NIVEAUX] = {
    "SNOOPY1",
    "SNOOPY2",
    "SNOOPY3",
    "SNOOPY4"};

/* Compare deux chaines sans tenir compte des majuscules/minuscules.
 * @return 1 si identiques, 0 sinon */
static int memes_mots(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0')
    {
        if (toupper((unsigned char)*a) != toupper((unsigned char)*b))
        {
            return 0;
        }
        a++;
        b++;
    }
    return (*a == '\0' && *b == '\0') ? 1 : 0;
}

const char *mdp_du_niveau(int numero)
{
    if (numero < 1 || numero > NB_NIVEAUX)
    {
        return NULL;
    }
    return MOTS_DE_PASSE[numero - 1];
}

int niveau_depuis_mdp(const char *mdp)
{
    int i;

    if (mdp == NULL)
    {
        return 0;
    }
    for (i = 0; i < NB_NIVEAUX; i++)
    {
        if (memes_mots(mdp, MOTS_DE_PASSE[i]))
        {
            return i + 1;
        }
    }
    return 0;
}

int verifier_mdp(const char *mdp)
{
    return (niveau_depuis_mdp(mdp) != 0) ? 1 : 0;
}

void afficher_mdp_suivant(int numero_suivant)
{
    const char *mdp = mdp_du_niveau(numero_suivant);

    if (mdp == NULL)
    {
        return;
    }
    printf("\nNiveau %d - code d'acces : %s\n", numero_suivant, mdp);
}
