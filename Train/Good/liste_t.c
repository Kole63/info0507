#include "liste_t.h"
#include <stdio.h>
#include <stdlib.h>
void initialiserCellule(Cellule* cellule, int id_sommet) {
    cellule->id_sommet = id_sommet;
    cellule->suivant = NULL;
    cellule->precedent = NULL;
}

void initialiserListe(Liste *liste) {
    liste->tete = NULL;
}

void ajouterCellule(Liste *liste, int id_sommet) {
    Cellule *cellule = malloc(sizeof(Cellule));
    initialiserCellule(cellule, id_sommet);
    if (liste->tete == NULL) {
        liste->tete = cellule;
    } else {
        liste->tete->precedent = cellule;
        cellule->suivant = liste->tete;
        liste->tete = cellule;
    }
}


void supprimerCellule(Liste *liste, Cellule *cellule) {
    if (cellule->precedent != NULL) {
        cellule->precedent->suivant = cellule->suivant;
    } else {
        liste->tete = cellule->suivant;
    }
    if (cellule->suivant != NULL) {
        cellule->suivant->precedent = cellule->precedent;
    }
}

void detruireListe(Liste *liste) {
    Cellule *cellule = liste->tete;
    while (cellule != NULL) {
        Cellule *suivant = cellule->suivant;
        free(cellule);
        cellule = suivant;
    }
    liste->tete = NULL;

    free(liste);
}
