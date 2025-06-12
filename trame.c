#include "reseau.h"
#include "trame.h"

void init_trame(trameEthernet_t *t)
{
    t->preambule = malloc(7);
    t->sfd = 0;
    t->type = malloc(2);
    t->data = malloc(200); // entre 46 et 1500 mais 46 est trop petit, 1500 est trop gros pour ce que nous avons besoin de faire, 200 suffit
    t->fcs = malloc(4);
    t->data_len = 0;
}

void deinit_trame(trameEthernet_t *t)
{
    if (t->preambule)
        free(t->preambule);
    if (t->type)
        free(t->type);
    if (t->data)
        free(t->data);
    if (t->fcs)
        free(t->fcs);

    t->preambule = NULL;
    t->type = NULL;
    t->data = NULL;
    t->fcs = NULL;
    t->data_len = 0;
}

void creer_trame(
    trameEthernet_t *t,
    const mac_addr_t adresse_src,
    const mac_addr_t adresse_dst,
    uint16_t type,
    const uint8_t *donnees,
    size_t data_len)
{
    // 1. Préambule : 7 x 0xAA
    for (int i = 0; i < 7; i++)
        t->preambule[i] = 0xAA;

    // 2. SFD : 0xAB
    t->sfd = 0xAB;

    // 3. Adresse source et destination
    memcpy(t->adresse_source, adresse_src, 6);
    memcpy(t->adresse_dest, adresse_dst, 6);

    // 4. Type : 2 octets big endian
    t->type[0] = (type >> 8) & 0xFF;
    t->type[1] = type & 0xFF;

    // 5. Données
    size_t len = (data_len < 46) ? 46 : data_len;
    t->data_len = len;
    memset(t->data, 0, len); // padding
    memcpy(t->data, donnees, data_len);

    // 6. FCS : fictif (0x00)
    memset(t->fcs, 0, 4);
}

void afficher_trame(const trameEthernet_t *t)
{
    printf("===== Trame Ethernet =====\n");

    // Adresse source
    printf("Adresse source      : ");
    for (int i = 0; i < 6; i++)
    {
        printf("%02X", t->adresse_source[i]);
        if (i < 5)
            printf(":");
    }
    printf("\n");

    // Adresse destination
    printf("Adresse destination : ");
    for (int i = 0; i < 6; i++)
    {
        printf("%02X", t->adresse_dest[i]);
        if (i < 5)
            printf(":");
    }
    printf("\n");

    // Type
    uint16_t type = (t->type[0] << 8) | t->type[1];
    printf("Type                : 0x%04X\n", type);

    // Données (affichage simple en hexa)
    printf("Données             : %s", t->data);
    printf("\n");

    // FCS
    printf("FCS                 : ");
    for (int i = 0; i < 4; i++)
    {
        printf("%02X ", t->fcs[i]);
    }
    printf("\n");

    printf("\n--- Vue hexadécimale complète ---\n");

    printf("Préambule : ");
    for (int i = 0; i < 7; i++)
        printf("%02X ", t->preambule[i]);

    printf("\nSFD       : %02X\n", t->sfd);

    printf("Adresse dest : ");
    for (int i = 0; i < 6; i++)
        printf("%02X ", t->adresse_dest[i]);

    printf("\nAdresse src  : ");
    for (int i = 0; i < 6; i++)
        printf("%02X ", t->adresse_source[i]);

    printf("\nType         : ");
    for (int i = 0; i < 2; i++)
        printf("%02X ", t->type[i]);

    printf("\nData         : ");
    for (size_t i = 0; i < t->data_len; i++)
    {
        if (i % 16 == 0)
            printf("\n  ");
        printf("%02X ", t->data[i]);
    }

    printf("\nFCS          : ");
    for (int i = 0; i < 4; i++)
        printf("%02X ", t->fcs[i]);

    printf("\n============================\n");
}
