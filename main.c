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

    // 2. Initialisation mémoire
    init_trame(&trame);

    // 3. Données factices pour test
    uint8_t adresse_src[6]  = {0x00, 0x1A, 0x2B, 0x3C, 0x4D, 0x5E};
    uint8_t adresse_dest[6] = {0xFF, 0xEE, 0xDD, 0xCC, 0xBB, 0xAA};
    uint16_t type = 0x0800; // IPv4
    uint8_t donnees[] = {0xDE, 0xAD, 0xBE, 0xEF}; // 4 octets
    size_t donnees_len = sizeof(donnees);

    // 4. Création de la trame
    creer_trame(&trame, adresse_src, adresse_dest, type, donnees, donnees_len);

    // 5. Affichage utilisateur
    afficher_trame_utilisateur(&trame);

    // 6. Affichage hexadécimal brut
    afficher_trame_hex(&trame);

    // 7. Libération mémoire
    deinit_trame(&trame);

    return 0;
    
}
