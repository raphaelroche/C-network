#include "equipement.h"
#include <stdint.h>

// fonctions IP
bool set_ip(ip_addr_t *ip, const char *input) // lis l'input (qui est une ip) et le met dans l'ip qu'on donne
{
    int result = sscanf(input, "%hhu.%hhu.%hhu.%hhu", &(*ip)[0], &(*ip)[1], &(*ip)[2], &(*ip)[3]); // hhu signifie que c'est un unsigned char
    return (result == 4) ? 0 : 1;
}

void afficher_ip(const ip_addr_t *ip)
{
    printf("%u.%u.%u.%u", (*ip)[0], (*ip)[1], (*ip)[2], (*ip)[3]);
}

// fonctions MAC
bool set_mac(mac_addr_t *mac, const char *input)
{
    int result = sscanf(input, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx", &(*mac)[0], &(*mac)[1], &(*mac)[2], &(*mac)[3], &(*mac)[4], &(*mac)[5]);
    return (result == 6) ? 0 : 1;
}

void afficher_mac(const mac_addr_t *mac)
{
    printf("%02X:%02X:%02X:%02X:%02X:%02X", (*mac)[0], (*mac)[1], (*mac)[2], (*mac)[3], (*mac)[4], (*mac)[5]);
}

int compare_mac(mac_addr_t mac1, mac_addr_t mac2)
{
    return memcmp(mac1, mac2, 6);
}

// fonctions table commutation
//  pour init et deinit je m'inspire de m23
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
        return 1; // retourne 1 s'il existe déjà
    }

    if (t->nb_entrees == t->capacite) // je m'inspire de graphe pour vérifier s'il reste de la place dans la table, sinon je double
    {
        t->capacite *= 2;
        t->entrees = realloc(t->entrees, t->capacite * sizeof(entree_commutation_t));
    }

    t->entrees[t->nb_entrees] = e;
    t->nb_entrees++;
    return 0;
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

// fonctions station
void init_station(station_t *station, const mac_addr_t mac, const ip_addr_t ip)
{
    memcpy(station->mac, mac, sizeof(mac_addr_t));
    memcpy(station->ip, ip, sizeof(ip_addr_t));
}

void afficher_station(station_t *s)
{
    printf("MAC : ");
    afficher_mac(&s->mac);
    printf("\nIP : ");
    afficher_ip(&s->ip);
    printf("\n");
}

// fonctions switch
void init_switch(switch_t *sw, mac_addr_t mac, unsigned int nb_ports, unsigned int priorite)
{
    memcpy(sw->mac, mac, sizeof(mac_addr_t));
    sw->nb_ports = nb_ports;
    sw->priorite = priorite;

    sw->id.prioriete = priorite;
    memcpy(sw->id.mac_racine, mac, sizeof(mac_addr_t));

    // table de commutation
    sw->table.nb_entrees = 0;
    sw->table.capacite = 8;
    sw->table.entrees = malloc(sw->table.capacite * sizeof(entree_commutation_t));

    // ALLOCATION des ports
    sw->ports = malloc(sizeof(Port) * nb_ports);
    for (unsigned int i = 0; i < nb_ports; i++)
    {
        sw->ports[i].etat = INCONNU;
        sw->ports[i].id_equipement_connecte = -1;
        sw->ports[i].cout = 100; // par défaut
        // BPDU vide, on le remplira dans initialisation
    }
    initialiser_bpdu_racine(sw);
}

/// Initialise le BPDU initial d'un switch (il se proclame racine)
void initialiser_bpdu_racine(switch_t *sw)
{
    // Le switch s’identifie comme racine
    sw->id.prioriete = sw->priorite;
    memcpy(sw->id.mac_racine, sw->mac, sizeof(mac_addr_t));

    BPDU bpdu;
    bpdu.root_id = sw->id;
    bpdu.sender_id = sw->id;
    bpdu.cout_vers_racine = 0;

    // Appliquer la BPDU à tous les ports
    for (unsigned int i = 0; i < sw->nb_ports; i++)
    {
        sw->ports[i].bpdu_recu = bpdu;
        sw->ports[i].etat = INCONNU;
    }
}

void deinit_switch(switch_t *sw)
{
    if (sw->table.entrees != NULL)
    {
        free(sw->table.entrees);
        sw->table.entrees = NULL;
    }
    sw->table.nb_entrees = 0;
    sw->table.capacite = 0;
}

void afficher_switch(switch_t *sw)
{
    printf("=== SWITCH ===\n");

    printf("MAC : ");
    afficher_mac(&(sw->mac));
    printf("\n");

    printf("Nombre de ports : %u\n", sw->nb_ports);
    printf("Priorité : %u\n", sw->priorite);

    afficher_table_commutation(&sw->table);
    printf("================\n");
}
