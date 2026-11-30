#ifndef FILE_H
#define FILE_H
#include "requete.h"
#include "coord.h"
#include <stdbool.h>

typedef struct {
	size_t longueur;   // capacite maximum de la file
	size_t tete;
	size_t queue;
	requete *req;        // tableau de requetes
} file;

void initialiser_file(file* f, size_t l);
bool file_vide(file f);
bool file_pleine(file f);
void enfiler(file* f, requete req);
requete defiler(file *f);
#endif 