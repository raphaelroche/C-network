#pragma once

#include <stdbool.h> // si tu utilises bool dans tes structures
#include <stddef.h>  // pour size_t
#include <stdint.h>

typedef unsigned char mac_addr_t[6];
typedef unsigned char ip_addr_t[4];
typedef unsigned int port_t;

typedef struct
{
    mac_addr_t mac;
    port_t port;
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

typedef enum
{
    INCONNU,
    DESIGNE,
    PORT_RACINE,
    BLOQUE
} EtatDuPort;

typedef struct transmitting_id
{
    unsigned int prioriete;
    mac_addr_t mac_racine;
} transmitting_id;

typedef struct BPDU
{
    unsigned int cout_vers_racine;
    transmitting_id root_id;
    transmitting_id sender_id;
} BPDU;

typedef struct
{
    int id_equipement_connecte;
    int cout;
    BPDU bpdu_recu;
    EtatDuPort etat;
} Port;

typedef struct
{
    mac_addr_t mac;
    unsigned int nb_ports;
    transmitting_id id;
    unsigned int priorite;
    table_commutation_t table;
    Port *ports; // tableau de ports dynamiques (table d'association)
} switch_t;

typedef enum
{
    STATION,
    SWITCH
} type_equipement_t;

typedef union
{
    station_t station;
    switch_t sw;
} donnes_equipement_t;

typedef struct
{
    type_equipement_t type;
    donnes_equipement_t donnees;
} equipement_t;

typedef struct
{
    equipement_t *eq1;
    equipement_t *eq2;
    unsigned int poids;
} lien_t;

typedef struct
{

    lien_t *liens;
    unsigned int nb_liens;
    unsigned int capacite_liens;

    equipement_t **equipements;
    unsigned int nb_equipements;
    unsigned int capacite_equipements;

} reseau_t;

typedef struct
{
    uint8_t *preambule;
    uint8_t sfd;
    mac_addr_t adresse_dest;
    mac_addr_t adresse_source;
    uint8_t *type;
    uint8_t *data;
    size_t data_len;
    uint8_t *fcs;
} trameEthernet_t;