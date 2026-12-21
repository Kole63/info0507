#ifndef FILE_H
#define FILE_H
#include "requete.h"
#include "coord.h"
#include <stdbool.h>
#include <pthread.h>

typedef struct {
	size_t longueur;   // capacite maximum de la file
	size_t tete;
	size_t queue;
	requete *req;        // tableau de requetes
	pthread_mutex_t mutex; // mutex pour proteger l'acces a la file
	pthread_cond_t cond;   // condition pour signaler l'ajout d'une requete
	pthread_cond_t cond_vide; // condition pour signaler que la file est vide
} file;

void initialiser_file(file* f, size_t l);
bool file_vide(file f);
bool file_pleine(file f);
void enfiler(file* f, requete req);
requete defiler(file *f);
#endif 