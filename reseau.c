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

    init_reseau(mon_reseau);

    char buffer[1024];
    int nb_eq = 0, nb_liens = 0;

    if (fgets(buffer, sizeof(buffer), file))
    {
        if (sscanf(buffer, "%d %d", &nb_eq, &nb_liens) != 2)
        {
            fprintf(stderr, "Format de la première ligne invalide\n");
            fclose(file);
            free(mon_reseau);
            return NULL;
        }
        mon_reseau->nb_equipements = nb_eq;
        mon_reseau->nb_liens = nb_liens;
    }

    for (int i = 0; i < nb_eq; i++)
    {
        if (!fgets(buffer, sizeof(buffer), file))
        {
            fprintf(stderr, "Erreur de lecture de l’équipement %d\n", i);
            fclose(file);
            deinit_reseau(mon_reseau);
            return NULL;
        }

        int type = 0;
        sscanf(buffer, "%d", &type);

        if (type == 1) // station
        {
            char temp_mac[32], temp_ip[32];
            if (sscanf(buffer, "%d;%31[^;];%31[^;]", &type, temp_mac, temp_ip) != 3)
            {
                fprintf(stderr, "Format de station invalide à la ligne %d\n", i + 2);
                fclose(file);
                deinit_reseau(mon_reseau);
                return NULL;
            }
            temp_ip[strcspn(temp_ip, "\r\n")] = '\0';

            station_t *ma_station = malloc(sizeof(station_t));
            if (!ma_station)
            {
                perror("malloc station");
                fclose(file);
                deinit_reseau(mon_reseau);
                return NULL;
            }

            mac_addr_t mac;
            
            set_mac(&mac, temp_mac);
            init_station(ma_station, mac, (const unsigned char *)temp_ip);
            ajouter_station_reseau(mon_reseau, ma_station);
        }
        else if (type == 2) // switch
        {
            char temp_mac[32];
            int nb_ports = 0, priorite = 0;
            if (sscanf(buffer, "%d;%31[^;];%d;%d", &type, temp_mac, &nb_ports, &priorite) != 4)
            {
                fprintf(stderr, "Format de switch invalide à la ligne %d\n", i + 2);
                fclose(file);
                deinit_reseau(mon_reseau);
                return NULL;
            }

            switch_t *mon_switch = malloc(sizeof(switch_t));
            if (!mon_switch)
            {
                perror("malloc switch");
                fclose(file);
                deinit_reseau(mon_reseau);
                return NULL;
            }

            mac_addr_t mac;
            set_mac(&mac, temp_mac);
            init_switch(mon_switch, mac, nb_ports, priorite);
            ajouter_switch_reseau(mon_reseau, mon_switch);
        }
        else
        {
            fprintf(stderr, "Type d'équipement inconnu à la ligne %d\n", i + 2);
            fclose(file);
            deinit_reseau(mon_reseau);
            return NULL;
        }
    }

    for (int i = 0; i < nb_liens; i++)
    {
        if (!fgets(buffer, sizeof(buffer), file))
        {
            fprintf(stderr, "Erreur de lecture du lien %d\n", i);
            fclose(file);
            deinit_reseau(mon_reseau);
            return NULL;
        }

        int eq1 = 0, eq2 = 0, poids = 0;
        if (sscanf(buffer, "%d;%d;%d", &eq1, &eq2, &poids) != 3)
        {
            fprintf(stderr, "Format de lien invalide à la ligne %d\n", i + nb_eq + 2);
            fclose(file);
            deinit_reseau(mon_reseau);
            return NULL;
        }

        equipement_t *equip1 = &mon_reseau->equipements[eq1];
        equipement_t *equip2 = &mon_reseau->equipements[eq2];
        lien_t lien = creer_lien(equip1, equip2, poids);
        ajouter_liens_reseau(mon_reseau, &lien);
    }

    fclose(file);
    return mon_reseau;
}