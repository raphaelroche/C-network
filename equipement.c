#include "equipement.h"

void set_ip(ip_addr_t *ip, const char *input) // lis l'input (qui est une ip) et le met dans l'ip qu'on donne
{
    sscanf(input, "%hhu.%hhu.%hhu.%hhu", &(*ip)[0], &(*ip)[1], &(*ip)[2], &(*ip)[3]); // hhu signifie que c'est un unsigned char
}

void afficher_ip(ip_addr_t *ip)
{
    printf("%u.%u.%u.%u", (*ip)[0], (*ip)[1], (*ip)[2], (*ip)[3]);
}
