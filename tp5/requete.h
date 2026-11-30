#ifndef REQUETE_H
#define REQUETE_H
#include "coord.h"
typedef struct {
	int type_req;  // pour ce cas, type_req == DEPLACEMENT
	coord c1;      // les coordonnees (x, y) d'origine
	coord c2;      // les coordonnees (x, y) de destination
} requete;

#endif 