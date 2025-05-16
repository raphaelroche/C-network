#include "graphe.h"
#include "algos.h"
#include "equipement.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

int main()
{
    ip_addr_t *ip_1 = malloc(sizeof(ip_addr_t));
    set_ip(ip_1, "192.168.1.1");
    afficher_ip(ip_1);
    printf("\n");
    free(ip_1);
    ip_1 = NULL;
    return EXIT_SUCCESS;
}
