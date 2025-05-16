#include "graphe.h"
#include "algos.h"
#include "equipement.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

int main()
{
    ip_addr_t ip_1;
    mac_addr_t mac_1;

    set_ip(&ip_1, "192.168.1.1");
    afficher_ip(&ip_1);

    printf("\n");

    set_mac(&mac_1, "4A:7F:23:9B:D2:6E");
    afficher_mac(&mac_1);

    printf("\n");

    table_commutation_t t;
    init_table_commutation(&t);

    ajouter_entree_commutation(&t, &mac_1, 255);

    mac_addr_t mac_2;
    set_mac(&mac_2, "00:1B:44:11:3A:B7");
    ajouter_entree_commutation(&t, &mac_2, 2);

    mac_addr_t mac_3;
    set_mac(&mac_3, "E8:2A:EA:FF:51:44");
    ajouter_entree_commutation(&t, &mac_3, 3);

    afficher_table_commutation(&t);

    init_table_commutation(&t);
    printf("\n");

    return EXIT_SUCCESS;
}
