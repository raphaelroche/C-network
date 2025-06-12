#include "types.h"
#include <stdio.h>
#include <string.h>
#include "reseau.h"
#include <stdlib.h>
#include <stdint.h>
#include "stp.h"

// fonctions ip
bool set_ip(ip_addr_t *ip, const char *input);
void afficher_ip(const ip_addr_t *ip);

// fonctions mac
bool set_mac(mac_addr_t *mac, const char *input);
void afficher_mac(const mac_addr_t *mac);
int compare_mac(mac_addr_t mac1, mac_addr_t mac2);

// fonction table commutation
void init_table_commutation(table_commutation_t *t);
void deinit_table_commutation(table_commutation_t *t);
bool existe_entree_commutation(const table_commutation_t *t, const entree_commutation_t *entree);
bool ajouter_entree_commutation(table_commutation_t *t, mac_addr_t *mac, port_t port);
void afficher_table_commutation(table_commutation_t *t);

// fonctions station
void init_station(station_t *station, const mac_addr_t mac, const ip_addr_t ip);
void afficher_station(station_t *s);

// fonctions switch
void init_switch(switch_t *sw, mac_addr_t mac, unsigned int nb_ports, unsigned int priorite);
void deinit_switch(switch_t *s);
void afficher_switch(switch_t *s);
void initialiser_bpdu_racine(switch_t *sw);
