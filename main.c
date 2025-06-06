#include "equipement.h"
#include "reseau.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

int main()
{
    /*
    reseau_t *reseau = charger_reseau("mylan.lan");
    if (reseau == NULL)
    {
        fprintf(stderr, "Erreur lors du chargement du réseau\n");
        return EXIT_FAILURE;
    }

    afficher_reseau(reseau);

    deinit_reseau(reseau);

    printf("\n");

    return EXIT_SUCCESS;
    */
    trameEthernet_t trame;
    init_trame(&trame);

    mac_addr_t mac_src, mac_dest;

    // Création des MAC à partir de chaînes
    if (set_mac(&mac_src, "00:1A:2B:3C:4D:5E") != 0) {
        fprintf(stderr, "Adresse MAC source invalide\n");
        return EXIT_FAILURE;
    }

    if (set_mac(&mac_dest, "FF:EE:DD:CC:BB:AA") != 0) {
        fprintf(stderr, "Adresse MAC destination invalide\n");
        return EXIT_FAILURE;
    }

    const char* message = "Hello, Ethernet!";
    creer_trame(&trame, mac_src, mac_dest, 0x0800, (const uint8_t*)message, strlen(message));

    afficher_trame(&trame);
    deinit_trame(&trame);

    return 0;
    
}
