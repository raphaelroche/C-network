#include "algos.h"
#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include <string.h>

size_t degre(graphe const *g, sommet s)
{
    sommet *sa = malloc(ordre(g) * sizeof(sommet));
    size_t deg = sommets_adjacents(g, s, sa);
    free(sa);
    return deg;
}

bool est_regulier(graphe const *g)
{
    if (ordre(g) == 0)
    {
        return true; // si graphe contient pas d'aretes, je dis qu'il est régulier
    }

    size_t deg_ref = degre(g, 0); // degré de réference
    for (sommet s = 0; s < ordre(g); s++)
    {
        if (degre(g, s) != deg_ref) // si différent du degré de ref
        {
            return false; // faux
        }
    }
    return true;
}

void afficher(graphe const *g)
{
    int sommets = ordre(g);
    int aretes = nb_aretes(g);

    sommet *sa = malloc(ordre(g) * sizeof(sommet));

    printf("# sommets = %d\n# arêtes  = %d\n", sommets, aretes);
    printf("--SOMMETS--\n");
    for (sommet s = 0; s < ordre(g); s++) // pour chaque sommet
    {
        sommets_adjacents(g, s, sa);
        printf("%lu (degré : %lu) <-> ", s, degre(g, s)); // on print son degre
        for (size_t i = 0; i < degre(g, s); i++)          // pour chaque sommet on ecrit ses sommets adjecents
        {
            printf("%lu ", sa[i]);
        }
        printf("\n");
    }
    free(sa);
}

void generer_complet(graphe *g, size_t ordre)
{
    for (size_t i = 0; i < ordre - 1; i++)
    {
        g->ordre++;
        for (size_t j = i + 1; j < ordre; i++)
        {
            arete a = {i, j};
            ajouter_arete(g, a);
        }
    }
}

void visite_composante_connexe(graphe const *g, sommet s, bool *visite)
{
}

uint32_t nb_composantes_connexes(graphe const *g)
{
    return 0;
}

bool sont_connectes(graphe const *g, sommet s1, sommet s2)
{
    return false;
}

void coloriage_glouton(graphe const *g, uint8_t *couleur_sommet)
{
}

void appliquer_permutation(graphe const *src, graphe *dst, size_t const *permutation)
{
}

uint32_t estimation_nb_chromatique(graphe const *g, uint32_t n)
{
    return 0;
}

void generer_aleatoire(graphe *g, size_t ordre, uint32_t k)
{
}

void dijkstra(graphe const *g, sommet s, double const *poids_arete, double *distance_sommet)
{
}

void trier_aretes(arete *aretes_triees, graphe const *g, double const *poids_arete)
{
}

void kruskal(graphe const *g, double const *poids_arete, graphe *acm)
{
}
