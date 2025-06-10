#include "types.h"
#include <stdio.h>
#include <string.h>
#include "reseau.h"
#include <stdlib.h>
#include <stdint.h>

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

// fonctions station
void init_station(station_t *station, const mac_addr_t mac, const ip_addr_t ip);
void afficher_station(station_t *s);

// fonctions switch
void init_switch(switch_t *sw, mac_addr_t mac, unsigned int nb_ports, unsigned int priorite);
void deinit_switch(switch_t *s);
void afficher_switch(switch_t *s);

// fonctions reseau
void init_reseau(reseau_t *r);
void deinit_reseau(reseau_t *r);
bool existe_station(reseau_t *r, station_t *s);
bool existe_switch(reseau_t *r, switch_t *sw);
bool existe_lien(reseau_t *r, lien_t *l);
bool ajouter_equipement_reseau(reseau_t *r, equipement_t *e);
void afficher_reseau(reseau_t *r);
lien_t creer_lien(equipement_t *equipement1, equipement_t *equipement2, int poids);
void afficher_lien(const lien_t *l);
bool ajouter_liens_reseau(reseau_t *r, lien_t *l);
void deinit_equipement(equipement_t *e);
void afficher_equipement_concis(const equipement_t *e);

//fonctions trame ethernet
void init_trame(trameEthernet_t *t);
void deinit_trame(trameEthernet_t *t);
void creer_trame(trameEthernet_t* t,const mac_addr_t adresse_src,const mac_addr_t adresse_dst,uint16_t type,const uint8_t* donnees,size_t data_len);
void afficher_trame(const trameEthernet_t *t);
