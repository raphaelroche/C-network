#include "types.h" // pour station_t, switch_t, ip_addr_t

reseau_t *charger_reseau(const char *file_name);
void init_reseau(reseau_t *r);
void deinit_reseau(reseau_t *r);
bool existe_station(reseau_t *r, station_t *s);
bool existe_switch(reseau_t *r, switch_t *sw);
bool existe_lien(reseau_t *r, lien_t *l);
bool ajouter_equipement_reseau(reseau_t *r, equipement_t *e);
void afficher_reseau(reseau_t *r);
lien_t creer_lien(equipement_t *equipement1, equipement_t *equipement2, int poids);
void afficher_lien(const lien_t *l);
bool ajouter_liens_reseau(reseau_t *r, lien_t *l);
void deinit_equipement(equipement_t *e);
void afficher_equipement_concis(const equipement_t *e);