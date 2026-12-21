#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <ncurses.h>
#include <gsl/gsl_rng.h>
#include <time.h>
#include "coord.h"
#include "file.h"
#include "requete.h"
pthread_mutex_t mutex_ecran = PTHREAD_MUTEX_INITIALIZER;

int nanosleep(const struct timespec *duration, struct timespec * rem);

#define NB_LIGNES_SIM			22			/* Dimensions des fenetres du programme */
#define NB_COL_SIM				62
#define NB_LIGNES_MSG			16
#define NB_COL_MSG				50
#define NB_LIGNES_OUTILS		6
#define NB_COL_OUTILS			50

#define VIDE					0				/* Identifiants des elements pouvant etre */
#define OBSTACLE				1				/* places sur la grille de simulation */
#define FOURMI					2
#define DEPLACEMENT				3
#define DESTRUCTION             4
#define DIED  				    5
#define END                     6
#define MAX_FILE_DEFAUT 		1000		

file *f = NULL;
size_t taille = (size_t)MAX_FILE_DEFAUT;
bool add_fourmi = false;
typedef struct {								/* Description d'une case sur la grille de simulation */
	int element;								/* Ce qui est present sur la case : VIDE/OBSTACLE/FOURMI */
	pthread_t *fourmi;							/* Identifiant du thread de la fourmi presente sur la case */
	pthread_mutex_t mutex;						/* Protection de la case */
} case_grille;

// typedef struct {								/* Coordonnees d'une case sur la grille de simulation*/
// 	int y;
// 	int x;
// } coord;

WINDOW *fen_sim;
WINDOW *fen_box_msg;
WINDOW *fen_msg;
WINDOW *fen_outils;

case_grille grille[NB_LIGNES_SIM][NB_COL_SIM];	/* Grille de simulation */
int nb_fourmis = 0;								/* Nombre de fourmis de la simulation*/

void ncurses_init() {
	initscr();									/* Demarre le mode ncurses */
	cbreak();									/* Pour les saisies clavier (desac. mise en buffer) */
	noecho();									/* Desactive l'affichage des caracteres saisis */
	keypad(stdscr, TRUE);						/* Active les touches specifiques */
	refresh();									/* Met a jour l'affichage */
	curs_set(FALSE);							/* Masque le curseur */
	mousemask(BUTTON1_CLICKED, NULL);			/* Active le clic gauche de la souris*/
}

void ncurses_stop() {
	endwin();
}


void creer_fenetres() {	
	fen_sim = newwin(NB_LIGNES_SIM, NB_COL_SIM, 0, 0);
	box(fen_sim, 0, 0);
	mvwprintw(fen_sim, 0, NB_COL_SIM / 2 - 5, "SIMULATION");	
	wrefresh(fen_sim);

	fen_box_msg = newwin(NB_LIGNES_MSG, NB_COL_MSG, 0, NB_COL_SIM);
	box(fen_box_msg, 0, 0);
	mvwprintw(fen_box_msg, 0, NB_COL_MSG / 2 - 4, "MESSAGES");

	fen_msg = newwin(NB_LIGNES_MSG - 2, NB_COL_MSG - 2, 1, NB_COL_SIM + 1);
	scrollok(fen_msg, TRUE);

	wrefresh(fen_box_msg);
	wrefresh(fen_msg);

	fen_outils = newwin(NB_LIGNES_OUTILS, NB_COL_OUTILS, NB_LIGNES_MSG, NB_COL_SIM);
	box(fen_outils, 0, 0);
	mvwprintw(fen_outils, 0, NB_COL_OUTILS / 2 - 3, "OUTILS");
	mvwprintw(fen_outils, 1, 3, "# Ajout obstacle");
	mvwprintw(fen_outils, 2, 3, "@ Ajout fourmi");
	mvwprintw(fen_outils, 3, 3, "  Destruction");
	mvwprintw(fen_outils, 1, 1, "X");
	wrefresh(fen_outils);
}

void detruire_fenetres() {
	delwin(fen_sim);
	delwin(fen_msg);
	delwin(fen_box_msg);
	delwin(fen_outils);
}

void simulation_init() {	
	// Initialise les cases de la grille de simulation
	// Les premieres/dernieres lignes/colonnes de la grille ne sont pas utilises
	// de sorte a faire correspondre les coordonnees (y, x) des evenements souris
	// avec les cases grille[y][x]

	for (size_t i = 1; i < NB_LIGNES_SIM - 1; ++i) {
		for (size_t j = 1; j < NB_COL_SIM - 1; ++j) {
			grille[i][j].element = VIDE;
			grille[i][j].fourmi = NULL;
			pthread_mutex_init(&grille[i][j].mutex, NULL);
		}
	}
}

void* routine_affichage(void* arg) {
	(void)arg;  // Supprimer l'avertissement de variable non utilisée
	
	while(true) {
		pthread_mutex_lock(&f->mutex);
		while (file_vide(*f)) {
			pthread_cond_wait(&f->cond, &f->mutex);
		}
		requete req = defiler(f);   /* bloquant s'il n'y a rien */
		pthread_mutex_unlock(&f->mutex);
        if (req.type_req == DEPLACEMENT) {
            pthread_mutex_lock(&mutex_ecran);
            mvwaddch(fen_sim, req.c1.y, req.c1.x, ' ');
            mvwaddch(fen_sim, req.c2.y, req.c2.x, '@');
            wrefresh(fen_sim);
            pthread_mutex_unlock(&mutex_ecran);
        }else if( req.type_req == OBSTACLE) {
			pthread_mutex_lock(&mutex_ecran);
			mvwprintw(fen_sim, req.c1.y, req.c1.x, "#");
			wprintw(fen_msg, "Ajout d'un obstacle a la position %d %d\n", req.c1.y, req.c1.x);
			wrefresh(fen_sim);
			wrefresh(fen_msg);
			pthread_mutex_unlock(&mutex_ecran);
		}else if ( req.type_req == DESTRUCTION) {
			pthread_mutex_lock(&mutex_ecran);
			mvwprintw(fen_sim, req.c1.y, req.c1.x, " ");
			wprintw(fen_msg, "Destruction d'un element a la position %d %d\n", req.c1.y, req.c1.x);
			wrefresh(fen_sim);
			wrefresh(fen_msg);
			pthread_mutex_unlock(&mutex_ecran);
		} else if (req.type_req == FOURMI) {
			pthread_mutex_lock(&mutex_ecran);
			mvwprintw(fen_sim, req.c1.y, req.c1.x, "@");
			wprintw(fen_msg, "Ajout d'une fourmi a la position %d %d\n", req.c1.y, req.c1.x);
			//affichage du nombre de fourmis
			wprintw(fen_msg, "Nombre de fourmis : %d\n", nb_fourmis);
			wrefresh(fen_sim);
			wrefresh(fen_msg);
			pthread_mutex_unlock(&mutex_ecran);
		} else if (req.type_req == DIED) {
			pthread_mutex_lock(&mutex_ecran);
			wprintw(fen_msg, "AAAAAAHHHH JE MEURS (%d %d)\n", req.c1.y, req.c1.x);
			wrefresh(fen_msg);
			pthread_mutex_unlock(&mutex_ecran);
		} else if (req.type_req == END) {
			pthread_mutex_lock(&mutex_ecran);
			//netoyyer tout dans sim et afficher un gros the end 
			char the_end[255] = [
				"##     ##    ##   #  #  #  #  ####  #  #  ####\n"
				"##     ##   #  #  #  #  #  #  #     #  #  #   \n"
				"#########  #    # #  #  #  #  ####  ####  ####\n"
				"##     ##  ###### #  #  #  #  #	 #  #  #   \n"
				"##     ##  #    #  ##    ##   ####  #  #  ####\n"
				
			]
			pthread_mutex_unlock(&mutex_ecran);
			break;
		}
	}

	return NULL;
}

void *routine_fourmi(void *arg) {
	coord c = *(coord *) arg;
	free(arg);

	struct timespec temps_sleep = { .tv_sec = 0, .tv_nsec = 500000000 };

	gsl_rng *r = gsl_rng_alloc(gsl_rng_default);
	gsl_rng_set(r, time(NULL) ^ (unsigned long) pthread_self());

	while (1) {
		int y = c.y, x = c.x;

		switch (gsl_rng_uniform_int(r, 4)) {
			case 0: x--; break;
			case 1: x++; break;
			case 2: y--; break;
			case 3: y++; break;
		}

		/* On reste dans la zone utile de la grille */
		if (y > 0 && y < NB_LIGNES_SIM - 1 && x > 0 && x < NB_COL_SIM - 1) {
			int deplace = 0;

			pthread_mutex_lock(&grille[c.y][c.x].mutex);

			/* Ma case a ete detruite (ou une autre fourmi l'occupe) : je m'arrete */
			if (grille[c.y][c.x].fourmi == NULL ||
				!pthread_equal(*grille[c.y][c.x].fourmi, pthread_self())) {
				pthread_mutex_unlock(&grille[c.y][c.x].mutex);
				break;
			}

			/* trylock : evite l'interblocage entre deux fourmis voisines */
			if (pthread_mutex_trylock(&grille[y][x].mutex) == 0) {
				if (grille[y][x].element == VIDE) {
					/* Mise a jour de la grille */
					grille[y][x].element = FOURMI;
					grille[y][x].fourmi = grille[c.y][c.x].fourmi;
					grille[c.y][c.x].element = VIDE;
					grille[c.y][c.x].fourmi = NULL;

					requete req;
					req.type_req = DEPLACEMENT;
					req.c1 = c;
					req.c2 = (coord){.y = y, .x = x};
					pthread_mutex_lock(&f->mutex);
					enfiler(f, req); 
					pthread_cond_signal(&f->cond);
					pthread_mutex_unlock(&f->mutex);

					deplace = 1;
				} else if (grille[y][x].element == FOURMI) {
					/* la victime s'arretera d'elle-meme : son pthread_t n'est plus compare a rien */
					free(grille[y][x].fourmi);
					grille[y][x].fourmi = grille[c.y][c.x].fourmi;   /* element reste FOURMI */
					grille[c.y][c.x].fourmi = NULL;
					grille[c.y][c.x].element = VIDE;
					nb_fourmis--;                                    /* atomic_int */

					requete req;
					pthread_mutex_lock(&f->mutex);
					req.type_req = DESTRUCTION;
					req.c1 = (coord){.y = y, .x = x};
					enfiler(f, req);
					req.type_req = DEPLACEMENT;
					req.c1 = c;
					req.c2 = (coord){.y = y, .x = x};
					enfiler(f, req);
					pthread_cond_signal(&f->cond);
					pthread_mutex_unlock(&f->mutex);
					pthread_cancel(*grille[y][x].fourmi);  /* la victime s'arretera d'elle-meme */
					req.type_req = DIED;
					req.c1 = (coord){.y = y, .x = x};
					pthread_mutex_lock(&f->mutex);
					enfiler(f, req);
					pthread_cond_signal(&f->cond);
					pthread_mutex_unlock(&f->mutex);

					deplace = 1;
				}
				pthread_mutex_unlock(&grille[y][x].mutex);
			}
			pthread_mutex_unlock(&grille[c.y][c.x].mutex);

			/* On change de position seulement apres avoir libere l'ancienne case */
			if (deplace) {
				c.y = y;
				c.x = x;
			}
		}

		nanosleep(&temps_sleep, NULL);
	}

	gsl_rng_free(r);
	return NULL;
}
int main() {
	f = malloc(sizeof(file));
	initialiser_file(f, taille);

	MEVENT event;
	int ch, item_actif = OBSTACLE;
	coord *c;
	
	ncurses_init();
	simulation_init();
	creer_fenetres();
	pthread_t th_affichage;
	pthread_create(&th_affichage, NULL, routine_affichage, NULL);
	pthread_detach(th_affichage);
	pthread_mutex_lock(&mutex_ecran);
	mvprintw(LINES - 1, 0, "Tapez F2 pour quitter");
	wrefresh(stdscr);
	pthread_mutex_unlock(&mutex_ecran);
	while((ch = getch()) != KEY_F(2)) {
		switch(ch) {
			case KEY_MOUSE :
				if (getmouse(&event) == OK) {
					pthread_mutex_lock(&mutex_ecran);
					wprintw(fen_msg, "Clic a la position %d %d de l'ecran\n", event.y, event.x);
					wrefresh(fen_msg);
					pthread_mutex_unlock(&mutex_ecran);
					if (event.y == 17 && event.x >= 63 && event.x <= 80) {
						item_actif = OBSTACLE;
						pthread_mutex_lock(&mutex_ecran);
						mvwprintw(fen_outils, 1, 1, "X");
						mvwprintw(fen_outils, 2, 1, " ");
						mvwprintw(fen_outils, 3, 1, " ");
						wrefresh(fen_outils);
						wprintw(fen_msg, "Outil obstacle active\n");
						wrefresh(fen_msg);
						pthread_mutex_unlock(&mutex_ecran);
					}
					else if (event.y == 18 && event.x >=63 && event.x <= 78) {
						item_actif = FOURMI;
						pthread_mutex_lock(&mutex_ecran);
						mvwprintw(fen_outils, 1, 1, " ");
						mvwprintw(fen_outils, 2, 1, "X");
						mvwprintw(fen_outils, 3, 1, " ");
						wrefresh(fen_outils);
						wprintw(fen_msg, "Outil fourmi active\n");
						wrefresh(fen_msg);
						pthread_mutex_unlock(&mutex_ecran);
					}
					else if (event.y == 19 && event.x >=63 && event.x <= 77) {
						item_actif = VIDE;
						pthread_mutex_lock(&mutex_ecran);
						mvwprintw(fen_outils, 1, 1, " ");
						mvwprintw(fen_outils, 2, 1, " ");
						mvwprintw(fen_outils, 3, 1, "X");
						wrefresh(fen_outils);
						wprintw(fen_msg, "Outil destruction active\n");

						wrefresh(fen_msg);
						pthread_mutex_unlock(&mutex_ecran);
					}
					else if (event.y > 0 && event.y < NB_LIGNES_SIM - 1 && event.x > 0 && event.x < NB_COL_SIM - 1) {
						switch (item_actif) {
							case OBSTACLE :
								pthread_mutex_lock(&grille[event.y][event.x].mutex);
								if (grille[event.y][event.x].element == VIDE) {
									grille[event.y][event.x].element = OBSTACLE;
									requete req;
									req.type_req = OBSTACLE;
									req.c1 = (coord){.y = event.y, .x = event.x};
									pthread_mutex_lock(&f->mutex);
									enfiler(f, req);
									pthread_cond_signal(&f->cond);
									pthread_mutex_unlock(&f->mutex);
								}
								pthread_mutex_unlock(&grille[event.y][event.x].mutex);
								break;
							case FOURMI :
								pthread_mutex_lock(&grille[event.y][event.x].mutex);
								if (grille[event.y][event.x].element == VIDE) {									
									grille[event.y][event.x].element = FOURMI;
									grille[event.y][event.x].fourmi = malloc(sizeof(pthread_t));
									c = malloc(sizeof(coord));
									c->y = event.y;
									c->x = event.x;
									pthread_create(grille[event.y][event.x].fourmi, NULL, routine_fourmi, c);
									pthread_detach(*grille[event.y][event.x].fourmi);
									nb_fourmis++;
									pthread_mutex_lock(&f->mutex);
									requete req;
									req.type_req = FOURMI;
									req.c1 = (coord){.y = event.y, .x = event.x};
									enfiler(f, req);
									pthread_cond_signal(&f->cond);
									pthread_mutex_unlock(&f->mutex);
									add_fourmi = true;
								}
								pthread_mutex_unlock(&grille[event.y][event.x].mutex);
								break;
							case VIDE :
								pthread_mutex_lock(&grille[event.y][event.x].mutex);

								if (grille[event.y][event.x].element == FOURMI) {
									free(grille[event.y][event.x].fourmi);
									grille[event.y][event.x].fourmi = NULL;   /* la fourmi s'arretera d'elle-meme */
									nb_fourmis--;
								}

								if (grille[event.y][event.x].element != VIDE) {
									grille[event.y][event.x].element = VIDE;

									requete req;
									req.type_req = DESTRUCTION;
									req.c1 = (coord){.y = event.y, .x = event.x};
									pthread_mutex_lock(&f->mutex);
									enfiler(f, req);
									pthread_cond_signal(&f->cond);
									pthread_mutex_unlock(&f->mutex);
								}
								
								pthread_mutex_unlock(&grille[event.y][event.x].mutex);
								break;
						}
					}
				}
			break;
		}
	}

	detruire_fenetres();
	ncurses_stop();
	free(f);
	return EXIT_SUCCESS;
}
