#include "equipement.h"
#include "reseau.h"
#include "trame.h"
#include "reseau.h"
#include "stp.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

int main()
{
    // --- Partie Gestion du Réseau ---
    reseau_t *reseau = charger_reseau("mylan.lan");
    if (reseau == NULL)
    {
        fprintf(stderr, "Erreur lors du chargement du réseau. Exiting...\n");
        return EXIT_FAILURE;
    }

    printf("--- Affichage du Réseau chargé ---\n");
    afficher_reseau(reseau);
    printf("--- Fin de l'affichage du Réseau ---\n\n");

    // Exécuter le protocole STP
    run_stp(reseau);

    // Afficher l’état final des ports STP
    afficher_etat_stp(reseau);

    // Libération de la mémoire du réseau
    deinit_reseau(reseau); // Libère les équipements et liens internes
    free(reseau);          // Libère la structure reseau_t elle-même
    reseau = NULL;         // Éviter les pointeurs invalides (bonne pratique)

    // // --- Partie Gestion de la Trame Ethernet ---
    // trameEthernet_t trame;
    // init_trame(&trame); // Alloue la mémoire interne de la trame

    // mac_addr_t mac_src, mac_dest;

    // // Création des MAC à partir de chaînes
    // // CORRECTION : set_mac retourne 0 pour succès, donc on vérifie == 0 pour l'échec
    // if (set_mac(&mac_src, "00:1A:2B:3C:4D:5E") == 1)
    // { // 1 = échec selon votre implémentation
    //     fprintf(stderr, "Adresse MAC source invalide.\n");
    //     deinit_trame(&trame); // Libérer la trame avant de quitter
    //     return EXIT_FAILURE;
    // }

    // if (set_mac(&mac_dest, "FF:EE:DD:CC:BB:AA") == 1)
    // { // 1 = échec
    //     fprintf(stderr, "Adresse MAC destination invalide.\n");
    //     deinit_trame(&trame); // Libérer la trame avant de quitter
    //     return EXIT_FAILURE;
    // }

    // const char *message = "Hello, Ethernet!";
    // // Le type 0x0800 est pour IPv4, c'est un bon exemple.
    // creer_trame(&trame, mac_src, mac_dest, 0x0800, (const uint8_t *)message, strlen(message));

    // printf("--- Affichage de la Trame Ethernet ---\n");
    // afficher_trame(&trame);
    // printf("--- Fin de l'affichage de la Trame ---\n\n");

    // deinit_trame(&trame); // Libère la mémoire interne de la trame

    return EXIT_SUCCESS;
}