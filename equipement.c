#include "equipement.h"

bool set_ip(ip_addr_t *ip, const char *input) // lis l'input (qui est une ip) et le met dans l'ip qu'on donne
{
    int result = sscanf(input, "%hhu.%hhu.%hhu.%hhu", &(*ip)[0], &(*ip)[1], &(*ip)[2], &(*ip)[3]); // hhu signifie que c'est un unsigned char
    return (result == 4) ? EXIT_SUCCESS : EXIT_FAILURE;
}

void afficher_ip(const ip_addr_t *ip)
{
    printf("%u.%u.%u.%u", (*ip)[0], (*ip)[1], (*ip)[2], (*ip)[3]);
}

bool set_mac(mac_addr_t *mac, const char *input)
{
    int result = sscanf(input, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx", &(*mac)[0], &(*mac)[1], &(*mac)[2], &(*mac)[3], &(*mac)[4], &(*mac)[5]);
    return (result == 6) ? EXIT_SUCCESS : EXIT_FAILURE;
}

void afficher_mac(const mac_addr_t *mac)
{
    printf("%02X:%02X:%02X:%02X:%02X:%02X", (*mac)[0], (*mac)[1], (*mac)[2], (*mac)[3], (*mac)[4], (*mac)[5]);
}

// pour init et deinit je m'inspire de m23
void init_table_commutation(table_commutation_t *t)
{
    t->nb_entrees = 0;
    t->capacite = 8;
    t->entrees = malloc(t->capacite * sizeof(entree_commutation_t));
}

void deinit_table_commutation(table_commutation_t *t)
{
    free(t->entrees);
    t->entrees = NULL;
    t->nb_entrees = 0;
    t->capacite = 0;
}

bool existe_entree_commutation(const table_commutation_t *t, const entree_commutation_t *e)
{
    for (size_t i = 0; i < t->nb_entrees; i++)
    {
        if (strncmp((const char *)&e->mac, (const char *)&t->entrees[i].mac, sizeof(mac_addr_t)) == 0 ||
            e->port == t->entrees[i].port)
        {
            return true;
        }
    }
    return false;
}

bool ajouter_entree_commutation(table_commutation_t *t, mac_addr_t *mac, port_t port)
{
    // l'entree n'est ajoutée que si les conditions suivantes sont remplies :
    //  - l'entree n'est pas déjà dans la table (port ou @mac)

    entree_commutation_t e;
    memcpy(&e.mac, mac, sizeof(mac_addr_t));
    e.port = port;
    if (existe_entree_commutation(t, &e))
    {
        return EXIT_FAILURE; // retourne 1 s'il existe déjà
    }

    if (t->nb_entrees == t->capacite) // je m'inspire de graphe pour vérifier s'il reste de la place dans la table, sinon je double
    {
        t->capacite *= 2;
        t->entrees = realloc(t->entrees, t->capacite * sizeof(entree_commutation_t));
    }

    t->entrees[t->nb_entrees] = e;
    t->nb_entrees++;
    return EXIT_SUCCESS;
}

void afficher_table_commutation(table_commutation_t *t)
{
    printf("/-----------------Table de commutation-----------------/\n");
    for (size_t i = 0; i < t->nb_entrees; i++)
    {
        printf("Adresse MAC : ");
        afficher_mac(&t->entrees[i].mac);
        printf("\nPort : %d\n\n", t->entrees[i].port);
    }
    printf("/-----------------Table de commutation-----------------/\n");
}