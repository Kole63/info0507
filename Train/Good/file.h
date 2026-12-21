#ifndef FILE_H
#define FILE_H
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

typedef struct {
    int *tab_sommets;
    int tete;
    int queue;
    int longueur;

    pthread_mutex_t mutex;
    pthread_cond_t cond_non_vide;
    pthread_cond_t cond_non_pleine;

	int fermee;
} file;

void initialiser_file(file* f, size_t l);
bool file_vide(file f);
bool file_pleine(file f);
void enfiler(file* f, int sommet);
int defiler(file *f);
void detruire_file(file *f);
void fermer_file(file *f);
#endif 