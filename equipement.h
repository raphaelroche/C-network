#include "types.h"
#include <stdio.h>

int set_ip(ip_addr_t *ip, const char *input);
void afficher_ip(ip_addr_t *ip);

int set_mac(mac_addr_t *mac, const char *input);
void afficher_mac(mac_addr_t *mac);

void init_table_commutation(table_commutation_t *t);

bool existe_entree_commutation(table_commutation_t *t, entree_commutation_t *entree);
int ajouter_entree_commutation(table_commutation_t *t, mac_addr_t *mac, const port_t port);