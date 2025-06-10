#include "equipement.h"
#include <stdint.h>

// fonctions IP
bool set_ip(ip_addr_t *ip, const char *input) // lis l'input (qui est une ip) et le met dans l'ip qu'on donne
{
    int result = sscanf(input, "%hhu.%hhu.%hhu.%hhu", &(*ip)[0], &(*ip)[1], &(*ip)[2], &(*ip)[3]); // hhu signifie que c'est un unsigned char
    return (result == 4) ? 0 : 1;
}

void afficher_ip(const ip_addr_t *ip)
{
    printf("%u.%u.%u.%u", (*ip)[0], (*ip)[1], (*ip)[2], (*ip)[3]);
}

// fonctions MAC
bool set_mac(mac_addr_t *mac, const char *input)
{
    int result = sscanf(input, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx", &(*mac)[0], &(*mac)[1], &(*mac)[2], &(*mac)[3], &(*mac)[4], &(*mac)[5]);
    return (result == 6) ? 0 : 1;
}

void afficher_mac(const mac_addr_t *mac)
{
    printf("%02X:%02X:%02X:%02X:%02X:%02X", (*mac)[0], (*mac)[1], (*mac)[2], (*mac)[3], (*mac)[4], (*mac)[5]);
}

// fonctions table commutation
//  pour init et deinit je m'inspire de m23
void init_table_commutation(table_commutation_t *t)
{
    t->nb_entrees = 0;
    t->capacite = 8;
    t->entrees = malloc(t->capacite * sizeof(entree_commutation_t));
}

void deinit_table_commutation(table_commutation_t *t)
{
    free(t->entrees);
    t->entrees = NULL;
    t->nb_entrees = 0;
    t->capacite = 0;
}

bool existe_entree_commutation(const table_commutation_t *t, const entree_commutation_t *e)
{
    for (size_t i = 0; i < t->nb_entrees; i++)
    {
        if (strncmp((const char *)&e->mac, (const char *)&t->entrees[i].mac, sizeof(mac_addr_t)) == 0 ||
            e->port == t->entrees[i].port)
        {
            return true;
        }
    }
    return false;
}

bool ajouter_entree_commutation(table_commutation_t *t, mac_addr_t *mac, port_t port)
{
    // l'entree n'est ajoutée que si les conditions suivantes sont remplies :
    //  - l'entree n'est pas déjà dans la table (port ou @mac)

    entree_commutation_t e;
    memcpy(&e.mac, mac, sizeof(mac_addr_t));
    e.port = port;
    if (existe_entree_commutation(t, &e))
    {
        return 1; // retourne 1 s'il existe déjà
    }

    if (t->nb_entrees == t->capacite) // je m'inspire de graphe pour vérifier s'il reste de la place dans la table, sinon je double
    {
        t->capacite *= 2;
        t->entrees = realloc(t->entrees, t->capacite * sizeof(entree_commutation_t));
    }

    t->entrees[t->nb_entrees] = e;
    t->nb_entrees++;
    return 0;
}

void afficher_table_commutation(table_commutation_t *t)
{
    printf("/-----------------Table de commutation-----------------/\n");
    for (size_t i = 0; i < t->nb_entrees; i++)
    {
        printf("Adresse MAC : ");
        afficher_mac(&t->entrees[i].mac);
        printf("\nPort : %d\n\n", t->entrees[i].port);
    }
    printf("/-----------------Table de commutation-----------------/\n");
}

// fonctions station
void init_station(station_t *station, const mac_addr_t mac, const ip_addr_t ip)
{
    memcpy(station->mac, mac, sizeof(mac_addr_t));
    memcpy(station->ip, ip, sizeof(ip_addr_t));
}

void afficher_station(station_t *s)
{
    printf("Station :\n");
    printf("MAC : ");
    afficher_mac(&s->mac);
    printf("\nIP : ");
    afficher_ip(&s->ip);
}

// fonctions switch
void init_switch(switch_t *sw, mac_addr_t mac, unsigned int nb_ports, unsigned int priorite)
{
    memcpy(sw->mac, mac, sizeof(mac_addr_t));
    sw->nb_ports = nb_ports;
    sw->priorite = priorite;

    sw->table.nb_entrees = 0;
    sw->table.capacite = 8;
    sw->table.entrees = malloc(sw->table.capacite * sizeof(entree_commutation_t));
    if (sw->table.entrees == NULL)
    {
        sw->table.capacite = 0;
    }
}

void deinit_switch(switch_t *sw)
{
    if (sw->table.entrees != NULL)
    {
        free(sw->table.entrees);
        sw->table.entrees = NULL;
    }
    sw->table.nb_entrees = 0;
    sw->table.capacite = 0;
}

void afficher_switch(switch_t *sw)
{
    printf("=== SWITCH ===\n");

    printf("MAC : ");
    afficher_mac(&(sw->mac));
    printf("\n");

    printf("Nombre de ports : %u\n", sw->nb_ports);
    printf("Priorité : %u\n", sw->priorite);

    afficher_table_commutation(&(sw->table));

    printf("================\n");
}

// fonctions réseau
void init_reseau(reseau_t *r)
{
    // Assurez-vous que r n'est pas NULL
    if (r == NULL) {
        // Gérer l'erreur, par exemple : fprintf(stderr, "Erreur : reseau_t* NULL dans init_reseau\n");
        return;
    }

    /* Equipements */
    r->capacite_equipements = 8;
    // IMPORTANT : allouer un tableau de POINTEURS
    r->equipements = malloc(r->capacite_equipements * sizeof(equipement_t *));
    if (r->equipements == NULL)
    {
        // Gérer l'erreur d'allocation (optionnel, la valeur par défaut à 0 est déjà une gestion minimale)
        perror("malloc equipements dans init_reseau");
        r->capacite_equipements = 0;
    }
    r->nb_equipements = 0;

    /* Liens */
    r->capacite_liens = 8;
    r->liens = malloc(r->capacite_liens * sizeof(lien_t));
    if (r->liens == NULL)
    {
        // Gérer l'erreur d'allocation
        perror("malloc liens dans init_reseau");
        r->capacite_liens = 0;
    }
    r->nb_liens = 0;

    // Les champs relatifs aux stations et switchs spécifiques (capacite_stations, nb_stations, etc.)
    // n'existent plus dans la structure reseau_t et doivent être retirés.
    // Si vous les avez toujours, votre definition de reseau_t n'est pas à jour.
}

void deinit_equipement(equipement_t *e) {
    if (e == NULL) return;

    // Si vos stations/switchs contiennent des pointeurs dynamiques (par exemple, dans la table de commutation)
    // vous devrez les libérer ici selon le type de l'équipement.
    if (e->type == SWITCH) {
        // Appel de deinit_switch_table_commutation(e->donnees.sw.table); par exemple
        // Si table_commutation_t contient des pointeurs dynamiques (entrees),
        // il faut libérer e->donnees.sw.table.entrees
        if (e->donnees.sw.table.entrees != NULL) {
            free(e->donnees.sw.table.entrees);
            e->donnees.sw.table.entrees = NULL;
        }
    }
    // Si station_t avait des pointeurs internes, les libérer ici aussi.

    free(e); // Libère la structure equipement_t elle-même
}


void deinit_reseau(reseau_t *r)
{
    if (r == NULL) return;

    // Libérer chaque équipement individuellement
    if (r->equipements != NULL)
    {
        for (unsigned int i = 0; i < r->nb_equipements; i++)
        {
            if (r->equipements[i] != NULL)
            {
                // Appeler une fonction pour désinitialiser l'équipement et libérer sa mémoire
                deinit_equipement(r->equipements[i]); // Nouvelle fonction à implémenter
                r->equipements[i] = NULL; // Éviter les doubles libérations
            }
        }
        free(r->equipements); // Libérer le tableau de pointeurs
        r->equipements = NULL;
    }

    // Libérer les liens
    if (r->liens != NULL)
    {
        free(r->liens);
        r->liens = NULL;
    }

    // Réinitialiser les compteurs et capacités à zéro
    r->nb_equipements = 0;
    r->capacite_equipements = 0;
    r->nb_liens = 0;
    r->capacite_liens = 0;

    // Les champs r->stations, r->switchs, nb_stations, etc. n'existent plus.
    // Supprimez toutes les lignes les concernant.
}


bool existe_station(reseau_t *r, station_t *s)
{
    if (r == NULL || s == NULL) return false;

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
    if (r == NULL || sw == NULL) return false;

    for (unsigned int i = 0; i < r->nb_equipements; i++)
    {
        if (r->equipements[i] != NULL && r->equipements[i]->type == SWITCH)
        {
            // Accéder aux données du switch via l'union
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
    if (r == NULL || e == NULL) return false;

    // Vérifie la capacité et réalloue si nécessaire
    if (r->nb_equipements == r->capacite_equipements)
    {
        size_t nouvelle_capacite = (r->capacite_equipements == 0) ? 8 : r->capacite_equipements * 2;
        // IMPORTANT : realloc doit être pour un tableau de POINTEURS
        equipement_t **nouveaux_equipements = realloc(r->equipements, nouvelle_capacite * sizeof(equipement_t *));
        if (nouveaux_equipements == NULL)
        {
            perror("realloc equipements dans ajouter_equipement_reseau");
            return false;
        }
        r->equipements = nouveaux_equipements;
        r->capacite_equipements = nouvelle_capacite;
    }

    // Stocke le POINTEUR vers l'équipement, pas la structure elle-même
    r->equipements[r->nb_equipements] = e;
    r->nb_equipements++;
    // r->nb_equipements est déjà mis à jour ici. Ne pas l'incrémenter ailleurs.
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
void afficher_equipement_concis(const equipement_t *e) {
    if (e == NULL) {
        printf("Equipement Inconnu");
        return;
    }

    if (e->type == STATION) {
        printf("Station (MAC: ");
        afficher_mac(&(e->donnees.station.mac));
        printf(", IP: ");
        afficher_ip(&(e->donnees.station.ip));
        printf(")");
    } else if (e->type == SWITCH) {
        printf("Switch (MAC: ");
        afficher_mac(&(e->donnees.sw.mac));
        printf(", Ports: %u)", e->donnees.sw.nb_ports);
    } else {
        printf("Type d'equipement inconnu");
    }
}


void afficher_lien(const lien_t *l)
{
    if (l == NULL) {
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


void afficher_reseau(reseau_t *r)
{
    if (r == NULL) {
        printf("Le réseau est NULL et ne peut être affiché.\n");
        return;
    }

    printf("=== RESEAU ===\n");
    printf("\n");

    // Compter les stations et switches pour l'affichage des totaux
    unsigned int total_stations = 0;
    unsigned int total_switchs = 0;
    for (unsigned int i = 0; i < r->nb_equipements; i++) {
        if (r->equipements[i] != NULL) {
            if (r->equipements[i]->type == STATION) {
                total_stations++;
            } else if (r->equipements[i]->type == SWITCH) {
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
            printf("Station n°%u (ID: %u)\n", station_idx, i); // ID: l'index dans le tableau equipements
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
            printf("Switch n°%u (ID: %u)\n", switch_idx, i); // ID: l'index dans le tableau equipements
            // Appeler la fonction d'affichage spécifique au switch
            afficher_switch(&(r->equipements[i]->donnees.sw));
            printf("\n");
        }
    }

    printf("Liens (%u):\n", r->nb_liens);
    for(unsigned int i = 0; i < r->nb_liens; i++){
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

void init_trame(trameEthernet_t *t) {
    t->preambule  = malloc(7);
    t->sfd = 0;
    t->type  = malloc(2);
    t->data = malloc(200); // entre 46 et 1500 mais 46 est trop petit, 1500 est trop gros pour ce que nous avons besoin de faire, 200 suffit
    t->fcs = malloc(4);
    t->data_len = 0;
}


void deinit_trame(trameEthernet_t* t) {
    if (t->preambule)       free(t->preambule);
    if (t->type)            free(t->type);
    if (t->data)            free(t->data);
    if (t->fcs)             free(t->fcs);

    t->preambule = NULL;
    t->type = NULL;
    t->data = NULL;
    t->fcs = NULL;
    t->data_len = 0;
}

void creer_trame(
    trameEthernet_t* t,
    const mac_addr_t adresse_src,
    const mac_addr_t adresse_dst,
    uint16_t type,
    const uint8_t* donnees,
    size_t data_len
) {
    // 1. Préambule : 7 x 0xAA
    for (int i = 0; i < 7; i++) t->preambule[i] = 0xAA;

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



void afficher_trame(const trameEthernet_t* t) {
    printf("===== Trame Ethernet =====\n");

    // Adresse source
    printf("Adresse source      : ");
    for (int i = 0; i < 6; i++) {
        printf("%02X", t->adresse_source[i]);
        if (i < 5) printf(":");
    }
    printf("\n");

    // Adresse destination
    printf("Adresse destination : ");
    for (int i = 0; i < 6; i++) {
        printf("%02X", t->adresse_dest[i]);
        if (i < 5) printf(":");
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
    for (int i = 0; i < 4; i++) {
        printf("%02X ", t->fcs[i]);
    }
    printf("\n");

    printf("\n--- Vue hexadécimale complète ---\n");

    printf("Préambule : ");
    for (int i = 0; i < 7; i++) printf("%02X ", t->preambule[i]);

    printf("\nSFD       : %02X\n", t->sfd);

    printf("Adresse dest : ");
    for (int i = 0; i < 6; i++) printf("%02X ", t->adresse_dest[i]);

    printf("\nAdresse src  : ");
    for (int i = 0; i < 6; i++) printf("%02X ", t->adresse_source[i]);

    printf("\nType         : ");
    for (int i = 0; i < 2; i++) printf("%02X ", t->type[i]);

    printf("\nData         : ");
    for (size_t i = 0; i < t->data_len; i++) {
        if (i % 16 == 0) printf("\n  ");
        printf("%02X ", t->data[i]);
    }

    printf("\nFCS          : ");
    for (int i = 0; i < 4; i++) printf("%02X ", t->fcs[i]);

    printf("\n============================\n");
}


