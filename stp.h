#include <types.h>

// Déclaration des fonctions

// Compare deux transmitting_id (priorité puis MAC)
int compare_transmitting_id(transmitting_id t1, transmitting_id t2);

// Compare deux BPDU selon les règles STP
int compare_bpdu(BPDU b1, BPDU b2);

// Fonction qui propage les BPDU dans le réseau, retourne vrai s'il y a eu un changement
bool propagation_bpdu(reseau_t *reseau);

// Calcule les états des ports dans tout le réseau
void calculer_etats_ports(reseau_t *reseau);

// Fonction principale STP à appeler sur le réseau
void run_stp(reseau_t *reseau);

// Initialise la BPDU racine pour un switch (à définir dans stp.c)
void initialiser_bpdu_racine(switch_t *sw);

void afficher_etat_stp(const reseau_t *reseau);

void initialiser_bpdu_port(Port *port, mac_addr_t mac, unsigned int priorite);