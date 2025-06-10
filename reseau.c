#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "reseau.h"
#include "equipement.h"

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
    mon_reseau->equipements = NULL;
    mon_reseau->nb_equipements = 0;
    mon_reseau->capacite_equipements = 0;

    mon_reseau->liens = NULL;
    mon_reseau->nb_liens = 0;
    mon_reseau->capacite_liens = 0;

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
    } else {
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
        if (mon_reseau->equipements != NULL) free(mon_reseau->equipements);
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
            free(mon_reseau); // Libère la structure reseau_t elle-même
            return NULL;
        }

        int type = 0;
        // Utilisez sscanf pour lire le type initialement
        if (sscanf(buffer, "%d", &type) != 1) {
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
        if (mon_reseau->nb_equipements >= mon_reseau->capacite_equipements) {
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

        int eq1_idx = 0, eq2_idx = 0, poids = 0; // Renommés pour clarté
        if (sscanf(buffer, "%d;%d;%d", &eq1_idx, &eq2_idx, &poids) != 3)
        {
            fprintf(stderr, "Format de lien invalide à la ligne %d\n", i + nb_eq_from_file + 2);
            fclose(file);
            deinit_reseau(mon_reseau);
            free(mon_reseau);
            return NULL;
        }

        // Vérifier si les indices d'équipement sont valides
        if (eq1_idx < 0 || eq1_idx >= mon_reseau->nb_equipements ||
            eq2_idx < 0 || eq2_idx >= mon_reseau->nb_equipements ||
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
        if (!ajouter_liens_reseau(mon_reseau, &lien)) {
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