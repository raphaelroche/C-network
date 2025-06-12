#include <types.h>

typedef struct
{
    unsigned int prioriete;
    mac_addr_t mac_racine;
} transmitting_id;

typedef struct
{
    unsigned int cout_vers_racine;
    transmitting_id root_id;
    transmitting_id sender_id;
} BPDU;

typedef enum
{
    INCONNU,
    DESIGNE,
    PORT_RACINE,
    BLOQUE
} EtatDuPort;

typedef struct
{
    int id_equipement_connecte;
    int cout;
    BPDU bpdu_recu;
    EtatDuPort etat;
} Port;

int compare_bpdu(BPDU b1, BPDU b2);