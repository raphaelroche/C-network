#include "equipement.h"
#include "reseau.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

int main()
{

    reseau_t *reseau = charger_reseau("mylan.lan");
    if (reseau == NULL)
    {
        fprintf(stderr, "Erreur lors du chargement du réseau\n");
        return EXIT_FAILURE;
    }

    afficher_reseau(reseau);

    deinit_reseau(reseau);

    printf("\n");

    return EXIT_SUCCESS;
}
