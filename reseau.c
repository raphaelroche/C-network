#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "reseau.h"
#include "equipement.h"

void afficher_reseau(reseau_t *r)
{
    if (r == NULL)
    {
        printf("Le réseau est NULL et ne peut être affiché.\n");
        return;
    }

    printf("=== RESEAU ===\n");
    printf("\n");

    // Compter les stations et switches pour l'affichage des totaux
    unsigned int total_stations = 0;
    unsigned int total_switchs = 0;
    for (unsigned int i = 0; i < r->nb_equipements; i++)
    {
        if (r->equipements[i] != NULL)
        {
            if (r->equipements[i]->type == STATION)
            {
                total_stations++;
            }
            else if (r->equipements[i]->type == SWITCH)
            {
                total_switchs++;
            }
        }
    }

    printf("Stations (%u):\n", total_stations);
    // Parcourir le tableau générique d'équipements pour trouver et afficher les stations
    unsigned int station_idx = 0;
    for (unsigned int i = 0; i < r->nb_equipements; i++)
    {
        if (r->equipements[i] != NULL && r->equipements[i]->type == STATION)
        {
            station_idx++;
            printf("Station n°%u \n", station_idx); // ID: l'index dans le tableau equipements
            // Appeler la fonction d'affichage spécifique à la station
            afficher_station(&(r->equipements[i]->donnees.station));
            printf("\n");
        }
    }

    printf("Switchs (%u):\n", total_switchs);
    // Parcourir le tableau générique d'équipements pour trouver et afficher les switchs
    unsigned int switch_idx = 0;
    for (unsigned int i = 0; i < r->nb_equipements; i++)
    {
        if (r->equipements[i] != NULL && r->equipements[i]->type == SWITCH)
        {
            switch_idx++;
            printf("Switch n°%u \n", switch_idx); // ID: l'index dans le tableau equipements
            // Appeler la fonction d'affichage spécifique au switch
            afficher_switch(&(r->equipements[i]->donnees.sw));
            printf("\n");
        }
    }

    printf("Liens (%u):\n", r->nb_liens);
    for (unsigned int i = 0; i < r->nb_liens; i++)
    {
        printf("Lien n°%u (Poids: %u)\n", (i + 1), r->liens[i].poids);
        // Ici, vous pouvez afficher les détails des équipements connectés au lien
        // en utilisant leurs pointeurs r->liens[i].eq1 et r->liens[i].eq2.
        // Par exemple, en appelant une fonction qui affiche le nom ou l'ID de l'équipement.
        // afficher_equipement_simplifie(r->liens[i].eq1);
        // afficher_equipement_simplifie(r->liens[i].eq2);
        afficher_lien(&r->liens[i]); // Votre fonction afficher_lien est toujours valide si elle gère les pointeurs
        printf("\n");
    }
    printf("================\n");
}

reseau_t *charger_reseau(const char *file_name)
{
    FILE *file = fopen(file_name, "r");
    if (file == NULL)
    {
        perror("fopen");
        return NULL;
    }

    reseau_t *mon_reseau = malloc(sizeof(reseau_t));
    if (mon_reseau == NULL)
    {
        perror("malloc reseau");
        fclose(file);
        return NULL;
    }

    // Initialisation minimaliste. Les capacités seront ajustées ensuite.
    init_reseau(mon_reseau);

    char buffer[1024];
    int nb_eq_from_file = 0, nb_liens_from_file = 0; // Renommés pour éviter la confusion

    // Lire le nombre d'équipements et de liens du fichier
    if (fgets(buffer, sizeof(buffer), file))
    {
        if (sscanf(buffer, "%d %d", &nb_eq_from_file, &nb_liens_from_file) != 2)
        {
            fprintf(stderr, "Format de la première ligne invalide (attendu: nb_equipements nb_liens)\n");
            fclose(file);
            free(mon_reseau);
            return NULL;
        }
    }
    else
    {
        fprintf(stderr, "Fichier vide ou erreur de lecture de la première ligne.\n");
        fclose(file);
        free(mon_reseau);
        return NULL;
    }

    // *** Pré-allouer la mémoire pour les équipements et les liens ***
    // Cela est plus efficace que de faire des réallocations multiples si les nombres sont connus.
    mon_reseau->capacite_equipements = nb_eq_from_file;
    mon_reseau->equipements = malloc(mon_reseau->capacite_equipements * sizeof(equipement_t *)); // Tableau de POINTEURS
    if (mon_reseau->equipements == NULL)
    {
        perror("malloc equipements (pre-allocation)");
        fclose(file);
        free(mon_reseau);
        return NULL;
    }
    // nb_equipements reste à 0, il sera incrémenté lors de l'ajout réel.

    mon_reseau->capacite_liens = nb_liens_from_file;
    mon_reseau->liens = malloc(mon_reseau->capacite_liens * sizeof(lien_t));
    if (mon_reseau->liens == NULL)
    {
        perror("malloc liens (pre-allocation)");
        fclose(file);
        // N'oubliez pas de libérer les équipements déjà alloués s'il y a une erreur ici
        // (même si dans ce cas, le tableau equipements est vide, il a été alloué).
        if (mon_reseau->equipements != NULL)
            free(mon_reseau->equipements);
        free(mon_reseau);
        return NULL;
    }
    // nb_liens reste à 0, il sera incrémenté lors de l'ajout réel.

    // --- Lecture et ajout des Équipements ---
    for (int i = 0; i < nb_eq_from_file; i++) // Utilisez nb_eq_from_file pour la boucle
    {
        if (!fgets(buffer, sizeof(buffer), file))
        {
            fprintf(stderr, "Erreur de lecture de l’équipement %d. Fichier tronqué?\n", i);
            fclose(file);
            deinit_reseau(mon_reseau); // Libère tout ce qui a été alloué jusqu'ici
            free(mon_reseau);          // Libère la structure reseau_t elle-même
            return NULL;
        }

        int type = 0;
        // Utilisez sscanf pour lire le type initialement
        if (sscanf(buffer, "%d", &type) != 1)
        {
            fprintf(stderr, "Format de ligne invalide pour l'équipement %d (impossible de lire le type).\n", i);
            fclose(file);
            deinit_reseau(mon_reseau);
            free(mon_reseau);
            return NULL;
        }

        // Allouer une nouvelle structure equipement_t pour chaque équipement
        equipement_t *nouvel_equipement = malloc(sizeof(equipement_t));
        if (nouvel_equipement == NULL)
        {
            perror("malloc nouvel_equipement");
            fclose(file);
            deinit_reseau(mon_reseau);
            free(mon_reseau);
            return NULL;
        }

        if (type == 1) // station
        {
            nouvel_equipement->type = STATION;
            char temp_mac[32], temp_ip[32];
            if (sscanf(buffer, "%d;%31[^;];%31[^;]", &type, temp_mac, temp_ip) != 3)
            {
                fprintf(stderr, "Format de station invalide à la ligne %d\n", i + 2);
                free(nouvel_equipement); // Libérer l'équipement mal formé
                fclose(file);
                deinit_reseau(mon_reseau);
                free(mon_reseau);
                return NULL;
            }

            // Remplir la partie station de l'union
            set_mac(&(nouvel_equipement->donnees.station.mac), temp_mac);
            set_ip(&(nouvel_equipement->donnees.station.ip), temp_ip);
            // Assurez-vous que init_station est appelée sur le membre de l'union si elle fait plus
            // Par exemple, si init_station initialise d'autres champs non liés à mac/ip
            // init_station(&(nouvel_equipement->donnees.station), mac, ip);
            // mais mac et ip sont déjà copiés avec set_mac/set_ip donc c'est redondant ici
        }
        else if (type == 2) // switch
        {
            nouvel_equipement->type = SWITCH;
            char temp_mac[32];
            int nb_ports = 0, priorite = 0;
            if (sscanf(buffer, "%d;%31[^;];%d;%d", &type, temp_mac, &nb_ports, &priorite) != 4)
            {
                fprintf(stderr, "Format de switch invalide à la ligne %d\n", i + 2);
                free(nouvel_equipement);
                fclose(file);
                deinit_reseau(mon_reseau);
                free(mon_reseau);
                return NULL;
            }

            // Remplir la partie switch de l'union
            set_mac(&(nouvel_equipement->donnees.sw.mac), temp_mac);
            nouvel_equipement->donnees.sw.nb_ports = nb_ports;
            nouvel_equipement->donnees.sw.priorite = priorite;
            // Initialisation de la table de commutation du switch si nécessaire
            // init_table_commutation(&(nouvel_equipement->donnees.sw.table));
        }
        else
        {
            fprintf(stderr, "Type d'équipement inconnu '%d' à la ligne %d\n", type, i + 2);
            free(nouvel_equipement);
            fclose(file);
            deinit_reseau(mon_reseau);
            free(mon_reseau);
            return NULL;
        }

        // Ajouter le POINTEUR vers l'équipement à notre tableau générique
        // Note: puisque nous avons pré-alloué, cette fonction d'ajout simplifiée est suffisante
        // Si vous utilisez une fonction `ajouter_equipement_reseau` qui gère le realloc,
        // assurez-vous qu'elle est adaptée comme je l'ai montré précédemment.
        if (mon_reseau->nb_equipements >= mon_reseau->capacite_equipements)
        {
            // Cela ne devrait pas arriver avec la pré-allocation si nb_eq_from_file est correct.
            // Mais c'est une bonne vérification.
            fprintf(stderr, "Erreur interne: capacité équipements dépassée lors de l'ajout.\n");
            free(nouvel_equipement);
            fclose(file);
            deinit_reseau(mon_reseau);
            free(mon_reseau);
            return NULL;
        }
        mon_reseau->equipements[mon_reseau->nb_equipements] = nouvel_equipement;
        mon_reseau->nb_equipements++; // Incrémenter le compteur d'éléments réels

        // Les appels à ajouter_station_reseau ou ajouter_switch_reseau sont obsolètes ici.
        // Ils devraient seulement servir si vous voulez encapsuler la création de l'équipement_t
        // pour une station/switch depuis une source autre que le fichier.
    }

    // --- Lecture et ajout des Liens ---
    for (int i = 0; i < nb_liens_from_file; i++) // Utilisez nb_liens_from_file
    {
        if (!fgets(buffer, sizeof(buffer), file))
        {
            fprintf(stderr, "Erreur de lecture du lien %d. Fichier tronqué?\n", i);
            fclose(file);
            deinit_reseau(mon_reseau);
            free(mon_reseau);
            return NULL;
        }

        unsigned int eq1_idx = 0, eq2_idx = 0, poids = 0; // Renommés pour clarté
        if (sscanf(buffer, "%d;%d;%d", &eq1_idx, &eq2_idx, &poids) != 3)
        {
            fprintf(stderr, "Format de lien invalide à la ligne %d\n", i + nb_eq_from_file + 2);
            fclose(file);
            deinit_reseau(mon_reseau);
            free(mon_reseau);
            return NULL;
        }

        // Vérifier si les indices d'équipement sont valides
        if (eq1_idx >= mon_reseau->nb_equipements ||
            eq2_idx >= mon_reseau->nb_equipements ||
            mon_reseau->equipements[eq1_idx] == NULL ||
            mon_reseau->equipements[eq2_idx] == NULL)
        {
            fprintf(stderr, "Indice d'équipement invalide pour le lien %d (eq1: %d, eq2: %d). Assurez-vous que les équipements sont numérotés de 0 à %d.\n",
                    i, eq1_idx, eq2_idx, mon_reseau->nb_equipements - 1);
            fclose(file);
            deinit_reseau(mon_reseau);
            free(mon_reseau);
            return NULL;
        }

        // Récupérer les pointeurs des équipements (CORRIGÉ : pas de & ici)
        equipement_t *equip1 = mon_reseau->equipements[eq1_idx];
        equipement_t *equip2 = mon_reseau->equipements[eq2_idx];

        // Créer et ajouter le lien
        lien_t lien = creer_lien(equip1, equip2, poids);
        // Note: ajouter_liens_reseau peut gérer la réallocation si capacite_liens a été dépassée.
        // Si vous avez pré-alloué exactement 'nb_liens_from_file', vous pouvez juste faire:
        // mon_reseau->liens[mon_reseau->nb_liens] = lien;
        // mon_reseau->nb_liens++;
        // Sinon, utilisez votre fonction ajouter_liens_reseau modifiée qui gère la réallocation.
        if (!ajouter_liens_reseau(mon_reseau, &lien))
        {
            fprintf(stderr, "Échec de l'ajout du lien %d.\n", i);
            fclose(file);
            deinit_reseau(mon_reseau);
            free(mon_reseau);
            return NULL;
        }
    }

    fclose(file);
    return mon_reseau;
}

// fonctions réseau
void init_reseau(reseau_t *r)
{

    if (r == NULL)
    {
        fprintf(stderr, "Erreur : reseau_t* NULL dans init_reseau\n");
        return;
    }

    /* Equipements */
    r->capacite_equipements = 8;

    r->equipements = malloc(r->capacite_equipements * sizeof(equipement_t *));
    if (r->equipements == NULL)
    {
        perror("malloc equipements dans init_reseau");
        r->capacite_equipements = 0;
    }
    r->nb_equipements = 0;

    /* Liens */
    r->capacite_liens = 8;
    r->liens = malloc(r->capacite_liens * sizeof(lien_t));
    if (r->liens == NULL)
    {
        perror("malloc liens dans init_reseau");
        r->capacite_liens = 0;
    }
    r->nb_liens = 0;
}

void deinit_equipement(equipement_t *e)
{
    if (e == NULL)
        return;

    if (e->type == SWITCH)
    {

        if (e->donnees.sw.table.entrees != NULL)
        {
            free(e->donnees.sw.table.entrees);
            e->donnees.sw.table.entrees = NULL;
        }
    }

    free(e);
}

void deinit_reseau(reseau_t *r)
{
    if (r == NULL)
        return;

    // Libérer chaque équipement individuellement
    if (r->equipements != NULL)
    {
        for (unsigned int i = 0; i < r->nb_equipements; i++)
        {
            if (r->equipements[i] != NULL)
            {
                deinit_equipement(r->equipements[i]);
                r->equipements[i] = NULL;
            }
        }
        free(r->equipements);
        r->equipements = NULL;
    }

    if (r->liens != NULL)
    {
        free(r->liens);
        r->liens = NULL;
    }

    r->nb_equipements = 0;
    r->capacite_equipements = 0;
    r->nb_liens = 0;
    r->capacite_liens = 0;
}

bool existe_station(reseau_t *r, station_t *s)
{
    if (r == NULL || s == NULL)
        return false;

    for (unsigned int i = 0; i < r->nb_equipements; i++)
    {
        if (r->equipements[i] != NULL && r->equipements[i]->type == STATION)
        {
            // Accéder aux données de la station via l'union
            station_t *current_s = &(r->equipements[i]->donnees.station);
            if (memcmp(s->ip, current_s->ip, sizeof(ip_addr_t)) == 0 ||
                memcmp(s->mac, current_s->mac, sizeof(mac_addr_t)) == 0)
            {
                return true;
            }
        }
    }
    return false;
}

bool existe_switch(reseau_t *r, switch_t *sw)
{
    if (r == NULL || sw == NULL)
        return false;

    for (unsigned int i = 0; i < r->nb_equipements; i++)
    {
        if (r->equipements[i] != NULL && r->equipements[i]->type == SWITCH)
        {
            switch_t *current_sw = &(r->equipements[i]->donnees.sw);
            if (memcmp(sw->mac, current_sw->mac, sizeof(mac_addr_t)) == 0)
            {
                return true;
            }
        }
    }
    return false;
}

bool existe_lien(reseau_t *r, lien_t *l)
{
    for (size_t i = 0; i < r->nb_liens; i++)
    {
        if ((memcmp(&r->liens[i], l, sizeof(lien_t)) == 0))
        {
            return true;
        }
    }
    return false;
}

bool ajouter_equipement_reseau(reseau_t *r, equipement_t *e)
{
    if (r == NULL || e == NULL)
        return false;

    if (r->nb_equipements == r->capacite_equipements)
    {
        size_t nouvelle_capacite = (r->capacite_equipements == 0) ? 8 : r->capacite_equipements * 2;

        equipement_t **nouveaux_equipements = realloc(r->equipements, nouvelle_capacite * sizeof(equipement_t *));
        if (nouveaux_equipements == NULL)
        {
            perror("realloc equipements dans ajouter_equipement_reseau");
            return false;
        }
        r->equipements = nouveaux_equipements;
        r->capacite_equipements = nouvelle_capacite;
    }

    r->equipements[r->nb_equipements] = e;
    r->nb_equipements++;

    return true;
}

lien_t creer_lien(equipement_t *equipement1, equipement_t *equipement2, int poids)
{
    lien_t l;
    l.eq1 = equipement1;
    l.eq2 = equipement2;
    l.poids = poids;
    return l;
}

bool ajouter_liens_reseau(reseau_t *r, lien_t *l)
{
    // Vérifie si le lien existe déjà ou si les indices d'équipements sont invalides
    if (existe_lien(r, l))
    {
        return false;
    }

    // Réallocation si la capacité est atteinte
    if (r->nb_liens == r->capacite_liens)
    {
        size_t nouvelle_capacite = (r->capacite_liens == 0) ? 8 : r->capacite_liens * 2;
        lien_t *nouveaux_liens = realloc(r->liens, nouvelle_capacite * sizeof(lien_t));
        if (nouveaux_liens == NULL)
        {
            return false;
        }
        r->liens = nouveaux_liens;
        r->capacite_liens = nouvelle_capacite;
    }

    r->liens[r->nb_liens] = *l;
    r->nb_liens++;
    return true;
}
void afficher_equipement_concis(const equipement_t *e)
{
    if (e == NULL)
    {
        printf("Equipement Inconnu");
        return;
    }

    if (e->type == STATION)
    {
        printf("Station (MAC: ");
        afficher_mac(&(e->donnees.station.mac));
        printf(", IP: ");
        afficher_ip(&(e->donnees.station.ip));
        printf(")");
    }
    else if (e->type == SWITCH)
    {
        printf("Switch (MAC: ");
        afficher_mac(&(e->donnees.sw.mac));
        printf(", Ports: %u)", e->donnees.sw.nb_ports);
    }
    else
    {
        printf("Type d'equipement inconnu");
    }
}

void afficher_lien(const lien_t *l)
{
    if (l == NULL)
    {
        printf("Lien NULL\n");
        return;
    }

    printf("Lien :\n");
    printf("  Entre : ");
    afficher_equipement_concis(l->eq1);
    printf("\n  Et    : ");
    afficher_equipement_concis(l->eq2);
    printf("\n  Poids : %d\n", l->poids);
}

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
