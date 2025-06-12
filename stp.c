#include <stdio.h>
#include <string.h>
#include "stp.h"
#include "equipement.h"

/// Compare deux transmitting_id (priorité puis MAC)
int compare_transmitting_id(transmitting_id t1, transmitting_id t2)
{
    if (t1.prioriete < t2.prioriete)
        return -1;
    if (t1.prioriete > t2.prioriete)
        return 1;
    return compare_mac(t1.mac_racine, t2.mac_racine);
}

/// Compare deux BPDU selon la règle :
/// 1. Root ID plus petit
/// 2. À égalité : coût plus faible
/// 3. À égalité : sender ID plus petit
int compare_bpdu(BPDU b1, BPDU b2)
{
    int cmp = compare_transmitting_id(b1.root_id, b2.root_id);
    if (cmp != 0)
        return cmp;

    if (b1.cout_vers_racine < b2.cout_vers_racine)
        return -1;
    if (b1.cout_vers_racine > b2.cout_vers_racine)
        return 1;

    return compare_transmitting_id(b1.sender_id, b2.sender_id);
}

#include "reseau.h" // pour acceder au type reseau_t
#include <stdbool.h>

bool propagation_bpdu(reseau_t *reseau)
{
    bool changement = false;

    for (unsigned int i = 0; i < reseau->nb_equipements; i++)
    {
        equipement_t *eq = reseau->equipements[i];
        if (eq->type != SWITCH)
            continue;

        switch_t *sw = &eq->donnees.sw;

        for (unsigned int p = 0; p < sw->nb_ports; p++)
        {
            int id_voisin = sw->ports[p].id_equipement_connecte;
            if (id_voisin == -1)
                continue;

            equipement_t *voisin = reseau->equipements[id_voisin];
            if (voisin->type != SWITCH)
                continue;

            switch_t *sw_voisin = &voisin->donnees.sw;

            // Quel port du voisin est connecté à moi ?
            for (unsigned int q = 0; q < sw_voisin->nb_ports; q++)
            {
                if (sw_voisin->ports[q].id_equipement_connecte == (int)i)
                {
                    // Construire BPDU émise
                    BPDU bpdu_emise = sw->ports[p].bpdu_recu;
                    bpdu_emise.cout_vers_racine += sw->ports[p].cout;

                    // Comparer avec la BPDU reçue actuelle du voisin
                    if (compare_bpdu(bpdu_emise, sw_voisin->ports[q].bpdu_recu) < 0)
                    {
                        sw_voisin->ports[q].bpdu_recu = bpdu_emise;
                        sw_voisin->ports[q].etat = INCONNU;
                        changement = true;
                    }
                    break;
                }
            }
        }
    }

    return changement;
}

void calculer_etats_ports(reseau_t *reseau)
{
    for (unsigned int i = 0; i < reseau->nb_equipements; i++)
    {
        equipement_t *eq = reseau->equipements[i];
        if (eq->type != SWITCH)
            continue;

        switch_t *sw = &eq->donnees.sw;

        // Trouver le port racine (celui avec la meilleure BPDU)
        int port_racine = -1;
        BPDU meilleur = sw->ports[0].bpdu_recu;
        port_racine = 0;

        for (unsigned int p = 1; p < sw->nb_ports; p++)
        {
            if (compare_bpdu(sw->ports[p].bpdu_recu, meilleur) < 0)
            {
                meilleur = sw->ports[p].bpdu_recu;
                port_racine = p;
            }
        }

        // Marquer le port racine
        for (unsigned int p = 0; p < sw->nb_ports; p++)
        {
            if ((int)p == port_racine)
            {
                sw->ports[p].etat = PORT_RACINE;
                continue;
            }

            int id_voisin = sw->ports[p].id_equipement_connecte;
            if (id_voisin == -1)
            {
                sw->ports[p].etat = BLOQUE;
                continue;
            }

            equipement_t *voisin = reseau->equipements[id_voisin];
            if (voisin->type != SWITCH)
            {
                sw->ports[p].etat = BLOQUE;
                continue;
            }

            switch_t *sw_voisin = &voisin->donnees.sw;

            // Retrouver port du voisin vers ce switch
            for (unsigned int q = 0; q < sw_voisin->nb_ports; q++)
            {
                if (sw_voisin->ports[q].id_equipement_connecte == (int)i)
                {
                    // Si je propose un meilleur BPDU que celui du voisin → je suis désigné
                    if (compare_bpdu(sw->ports[p].bpdu_recu, sw_voisin->ports[q].bpdu_recu) < 0)
                        sw->ports[p].etat = DESIGNE;
                    else
                        sw->ports[p].etat = BLOQUE;
                    break;
                }
            }
        }
    }
}

void initialiser_bpdu_port(Port *port, mac_addr_t mac, unsigned int priorite)
{
    // Le switch se considère comme racine au départ
    port->bpdu_recu.root_id.prioriete = priorite;
    memcpy(port->bpdu_recu.root_id.mac_racine, mac, sizeof(mac_addr_t));

    port->bpdu_recu.cout_vers_racine = 0;

    port->bpdu_recu.sender_id.prioriete = priorite;
    memcpy(port->bpdu_recu.sender_id.mac_racine, mac, sizeof(mac_addr_t));

    port->etat = INCONNU;
}

void run_stp(reseau_t *reseau)
{
    for (unsigned int i = 0; i < reseau->nb_equipements; i++)
    {
        equipement_t *eq = reseau->equipements[i];
        if (eq->type == SWITCH)
        {
            switch_t *sw = &eq->donnees.sw;
            initialiser_bpdu_racine(sw);
        }
    }

    bool converge;
    do
    {
        converge = propagation_bpdu(reseau);
    } while (converge);

    calculer_etats_ports(reseau);
}

void afficher_etat_stp(const reseau_t *reseau)
{
    printf("\n====== ÉTAT SPANNING TREE ======\n");

    for (unsigned int i = 0; i < reseau->nb_equipements; i++)
    {
        const equipement_t *eq = reseau->equipements[i];
        if (eq->type != SWITCH)
            continue;

        const switch_t *sw = &eq->donnees.sw;

        printf("\nSwitch %d\n", i);
        printf("Adresse MAC : ");
        afficher_mac(&sw->mac);
        printf("\n");

        printf("Racine élue : ");
        afficher_mac(&sw->id.mac_racine);
        printf(" (priorité %u)\n", sw->id.prioriete);

        for (unsigned int p = 0; p < sw->nb_ports; p++)
        {
            const Port *port = &sw->ports[p];
            printf("  Port %u → équipement %d | coût %d | état : ", p, port->id_equipement_connecte, port->cout);

            switch (port->etat)
            {
            case PORT_RACINE:
                printf("PORT_RACINE");
                break;
            case DESIGNE:
                printf("DESIGNE");
                break;
            case BLOQUE:
                printf("BLOQUE");
                break;
            case INCONNU:
                printf("INCONNU");
                break;
            }

            printf(" | BPDU racine : ");
            afficher_mac(&port->bpdu_recu.root_id.mac_racine);
            printf(", coût = %d\n", port->bpdu_recu.cout_vers_racine);
        }
    }

    printf("\n====== FIN ÉTAT STP ======\n");
}
