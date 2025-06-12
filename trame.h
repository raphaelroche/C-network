#include "reseau.h"
#include <stdlib.h>
#include "reseau.h"
#include <string.h>
#include <stdio.h>

// fonctions trame ethernet
void init_trame(trameEthernet_t *t);
void deinit_trame(trameEthernet_t *t);
void creer_trame(trameEthernet_t *t, const mac_addr_t adresse_src, const mac_addr_t adresse_dst, uint16_t type, const uint8_t *donnees, size_t data_len);
void afficher_trame(const trameEthernet_t *t);