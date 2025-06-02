#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "reseau.h"
#include "equipement.h"

reseau_t *charger_reseau(const char *file_name)
{
    reseau_t *mon_reseau = malloc(sizeof(reseau_t));
    init_reseau(mon_reseau);
    if (mon_reseau == NULL)
    {
        perror("malloc");
        return NULL;
    }
    FILE *file = NULL;
    char buffer[1024];

    file = fopen(file_name, "r");
    if (file == NULL)
    {
        perror("fopen dans grep");
        free(mon_reseau);
        return NULL;
    }

    int nb_eq = 0, nb_liens = 0;
    if (fgets(buffer, sizeof(buffer), file)) // lire la 1ere ligne
    {
        if (sscanf(buffer, "%d %d", &nb_eq, &nb_liens) == 2)
        {
            mon_reseau->nb_equipements = nb_eq; // on récupère le nombre d'equipements
            mon_reseau->nb_liens = nb_liens;    // puis de liens
        }
        else
        {
            fprintf(stderr, "Format de ligne invalide\n");
            fclose(file);
            free(mon_reseau);
            return NULL;
        }
    }

    for (int i = 0; i < nb_eq; i++)
    {
        if (fgets(buffer, sizeof(buffer), file))
        {
            int type = -1;
            sscanf(buffer, "%d", &type);
            if (type == 1)
            {
            
                char temp_mac[32] = {0};
                char temp_ip[32] = {0};
                sscanf(buffer, "%d;%31[^;];%31[^;]", &type, temp_mac, temp_ip);
                mac_addr_t mac;
                set_mac(&mac, temp_mac);
                station_t *ma_station = malloc(sizeof(station_t));
                if (ma_station == NULL) {
                    perror("malloc station");
                    fclose(file);
                    free(mon_reseau);
                    return NULL;
                }
                init_station(ma_station, mac, (const unsigned char *)temp_ip);
                ajouter_station_reseau(mon_reseau, ma_station);
            }
            if (type == 2)
            {
                switch_t *mon_switch = NULL;
                int priorite = 0, nb_ports = 0;
                char temp[32] = {0};
                sscanf(buffer, "%d;%31[^;];%d;%d", &type, temp, &nb_ports, &priorite);
                mac_addr_t mac;
                set_mac(&mac, temp);
                init_switch(mon_switch, mac, nb_ports, priorite);
                ajouter_switch_reseau(mon_reseau, mon_switch);
                // ajouter switch
            }
        }
        else
        {
            fprintf(stderr, "Erreur lors de la lecture de l'équipement %u\n", i);
            fclose(file);
            free(mon_reseau);
            return NULL;
        }
    }

    for (int i = 0; i < nb_liens; i++)
    {
        if (fgets(buffer, sizeof(buffer), file))
        {
            int eq1 = 0, eq2 = 0, poids = 0;
            if (sscanf(buffer, "%d %d %d", &eq1, &eq2, &poids) == 3)
            {
                equipement_t *equip1 = &mon_reseau->equipements[eq1];
                equipement_t *equip2 = &mon_reseau->equipements[eq2];
                lien_t lien = creer_lien(equip1, equip2, poids);
                ajouter_liens_reseau(mon_reseau, &lien);
            }
            else
            {
                fprintf(stderr, "Format de lien invalide à la ligne %d\n", i + 1);
                fclose(file);
                free(mon_reseau);
                return NULL;
            }
        }
        else
        {
            fprintf(stderr, "Erreur lors de la lecture du lien %u\n", i);
            fclose(file);
            free(mon_reseau);
            return NULL;
        }
    }

    fclose(file);
    return mon_reseau;
}