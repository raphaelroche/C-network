#include "graphe.h"
#include "algos.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

int main()
{
    srand(time(NULL));

    graphe g;
    init_graphe(&g);
    for (size_t i = 0; i < 5; i++)
    {
        ajouter_sommet(&g);
    }

    arete a1 = {0, 1};
    arete a2 = {1, 2};
    arete a3 = {2, 3};
    arete a4 = {3, 4};

    ajouter_arete(&g, a1);
    ajouter_arete(&g, a2);
    ajouter_arete(&g, a3);
    ajouter_arete(&g, a4);

    printf("AFFICHER GRAPHE\n");
    printf("===============\n");
    afficher(&g);

    printf("ordre = %zu\n", ordre(&g));

    deinit_graphe(&g);

    return EXIT_SUCCESS;
}
