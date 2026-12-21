#ifndef LISTE_H
#define LISTE_H
#include "cellule.h"



typedef struct {
    Cellule *tete;
} Liste;

void initialiserCellule(Cellule* cellule, int id_sommet);
void initialiserListe(Liste *liste);

void ajouterCellule(Liste *liste, int id_sommet);

void supprimerCellule(Liste *liste, Cellule *cellule);

void detruireListe(Liste *liste);

#endif

