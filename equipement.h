#include "types.h"
#include <stdio.h>
#include <string.h>

// fonctions ip
bool set_ip(ip_addr_t *ip, const char *input);
void afficher_ip(const ip_addr_t *ip);

// fonctions mac
bool set_mac(mac_addr_t *mac, const char *input);
void afficher_mac(const mac_addr_t *mac);

// fonction table commutation
void init_table_commutation(table_commutation_t *t);
void deinit_table_commutation(table_commutation_t *t);
bool existe_entree_commutation(const table_commutation_t *t, const entree_commutation_t *entree);
bool ajouter_entree_commutation(table_commutation_t *t, mac_addr_t *mac, port_t port);
void afficher_table_commutation(table_commutation_t *t);
