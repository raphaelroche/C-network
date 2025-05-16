#include <stdlib.h>
#include <stdbool.h>

typedef unsigned char mac_addr_t[6];
typedef unsigned char ip_addr_t[4];
typedef unsigned int port_t;

typedef struct
{
    mac_addr_t mac;
    unsigned int port;
} entree_commutation_t;

typedef struct
{
    entree_commutation_t *entrees; // tableau dynamique
    unsigned int nb_entrees;
    unsigned int capacite; // capacité actuelle du tableau
} table_commutation_t;

typedef struct
{
    mac_addr_t mac;
    ip_addr_t ip;
} station_t;

typedef struct
{
    mac_addr_t mac;
    unsigned int nb_ports;
    unsigned int priorite;
    table_commutation_t table;
} switch_t;

typedef struct
{
    ip_addr_t ip_reseau;

    station_t *stations;
    unsigned int nb_stations;

    switch_t *switchs;
    unsigned int nb_switchs;
} reseau_t;