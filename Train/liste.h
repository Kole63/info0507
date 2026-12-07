#ifndef LISTE_H
#define LISTE_H


typedef struct cellule {
    int alarme;
    struct cellule *suivant;
    struct cellule *precedent;
    int echeance;

} Cellule;

typedef struct {
    Cellule *tete;
} Liste;

void initialiserCellule(Cellule *cellule, int alarme, int echeance);
void initialiserListe(Liste *liste);

void ajouterCellule(Liste *liste, Cellule *cellule);

void supprimerCellule(Liste *liste, Cellule *cellule);

void sonnerAlarmes(Liste *liste, Cellule *cellule);

#endif

