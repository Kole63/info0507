#include "liste_t.h"
#include <stdio.h>
#include <stdlib.h>
void initialiserCellule(Cellule *cellule, int alarme, int echeance) {
    cellule->alarme = alarme;
    cellule->echeance = echeance;
    cellule->suivant = NULL;
    cellule->precedent = NULL;
}

void initialiserListe(Liste *liste) {
    liste->tete = NULL;
}

void ajouterCellule(Liste *liste, Cellule *cellule) {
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

void sonnerAlarmes(Liste *liste, Cellule *cellule) {
    supprimerCellule(liste, cellule);
    if (cellule->alarme) {
        // Code pour sonner l'alarme
        printf("Alarme %d sonne!\n", cellule->alarme);
    }
}
