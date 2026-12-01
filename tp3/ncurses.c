/*
 * Produit matrice-vecteur multithread avec affichage ncurses.
 *
 * Compilation :
 *   gcc -Wall -Wextra -o matvec matvec_ncurses.c -lgsl -lgslcblas -lncurses -lpthread -lm
 *
 * Utilisation :
 *   ./matvec [M N p x delai_ms]
 *     M, N      : dimensions de la matrice (M lignes, N colonnes), vec a N elements
 *     p         : nombre de threads de calcul (1 <= p <= M)
 *     x         : l'affichage est mis a jour tous les x elements calcules
 *     delai_ms  : delai artificiel par element (pour voir l'evolution a l'ecran)
 *
 * Architecture :
 *   - p threads de calcul : chacun traite un bloc de lignes. Une ligne est
 *     calculee dans une variable LOCALE, puis publiee en une seule fois sous
 *     verrou : on ne peut donc jamais afficher de valeur partielle.
 *   - 1 thread d'affichage : seul thread qui appelle ncurses (ncurses n'est pas
 *     thread-safe). Il dort sur une variable de condition. Le thread qui calcule
 *     le x-ieme element depuis la derniere mise a jour le reveille.
 *   - Le thread d'affichage copie le vecteur sous verrou (copie rapide), puis
 *     dessine HORS verrou : les calculs continuent pendant l'affichage.
 */

#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <gsl/gsl_rng.h>
#include <ncurses.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

/* Valeurs par defaut (modifiables en ligne de commande) */
#define M_DEFAUT      20
#define N_DEFAUT      20
#define P_DEFAUT      7
#define X_DEFAUT      2
#define DELAI_DEFAUT  1000   /* ms par element calcule */

#define ECART         5     /* colonnes entre deux fenetres (" x ", " = ") */
#define NON_CALCULE   (-1)

static int M = M_DEFAUT, N = N_DEFAUT, P = P_DEFAUT, X = X_DEFAUT;
static int DELAI_MS = DELAI_DEFAUT;

static int **mat;
static int *mat_stockage;
static int *vec;
static int *vec_resultat;

/* ---- Etat partage, protege par `verrou` ---- */
static pthread_mutex_t verrou = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cond_maj = PTHREAD_COND_INITIALIZER;
static int nb_calcules = 0;     /* elements calcules au total */
static int nb_depuis_maj = 0;   /* elements calcules depuis la derniere mise a jour */
static int maj_demandee = 0;    /* un thread de calcul demande un rafraichissement */
static int arret = 0;           /* arret anticipe (erreur de creation de thread) */

typedef struct {
    int debut;   /* premiere ligne (incluse) */
    int fin;     /* derniere ligne (exclue)  */
} ThreadData;

/* ------------------------------------------------------------------ */
/*                           Thread de calcul                          */
/* ------------------------------------------------------------------ */

static void *calcul_bloc(void *args) {
    ThreadData *data = (ThreadData *)args;

    for (int i = data->debut; i < data->fin; ++i) {
        /* Calcul dans une variable locale : jamais de valeur partielle visible. */
        int somme = 0;
        for (int j = 0; j < N; ++j)
            somme += mat[i][j] * vec[j];

        struct timespec delai = { DELAI_MS / 1000, (long)(DELAI_MS % 1000) * 1000000L };
        nanosleep(&delai, NULL);               /* simule un calcul couteux */

        /* Publication atomique de l'element termine. */
        pthread_mutex_lock(&verrou);
        vec_resultat[i] = somme;
        ++nb_calcules;
        ++nb_depuis_maj;
        /* Le thread qui termine le x-ieme element demande la mise a jour.
         * (Si M n'est pas multiple de x, le tout dernier element la declenche
         * aussi : l'affichage final est ainsi toujours complet.) */
        if (nb_depuis_maj >= X || nb_calcules == M) {
            maj_demandee = 1;
            pthread_cond_signal(&cond_maj);
        }
        pthread_mutex_unlock(&verrou);
    }
    return NULL;
}

/* ------------------------------------------------------------------ */
/*                         Affichage (ncurses)                         */
/* ------------------------------------------------------------------ */

static int nb_chiffres(int v) {
    int n = 1;
    while (v >= 10) { v /= 10; ++n; }
    return n;
}

/*
 * Redessine toute l'interface a partir d'une copie `snap` du vecteur resultat.
 * Les fenetres sont recreees a chaque appel avec des dimensions calculees a
 * partir de M, N et de la taille courante du terminal : elles s'ajustent donc
 * automatiquement a M, N et au redimensionnement du terminal.
 */
static void dessiner(const int *snap) {
    int nb_affiches = 0;
    for (int i = 0; i < M; ++i)
        if (snap[i] != NON_CALCULE) ++nb_affiches;

    /* Largeur d'une cellule du resultat : valeur max = 25*N, ou "-1" */
    int rw = nb_chiffres(25 * N);
    if (rw < 2) rw = 2;

    int wm = 2 * N + 3;     /* fenetre matrice  : bordure + marge + N * (valeur + espace) */
    int wv = 5;             /* fenetre vecteur  : bordure + " v " + bordure */
    int wr = rw + 4;        /* fenetre resultat : bordure + marge + valeur + marge */
    int hm = M + 2, hv = N + 2, hr = M + 2;
    int hmax = hm > hv ? hm : hv;
    int largeur = wm + ECART + wv + ECART + wr;
    int hauteur = hmax + 4; /* titres au-dessus, statut en dessous */

    erase();

    if (COLS < largeur || LINES < hauteur) {
        mvprintw(0, 0, "Terminal trop petit (%dx%d requis, %dx%d actuel)",
                 largeur, hauteur, COLS, LINES);
        wnoutrefresh(stdscr);
        doupdate();
        return;
    }

    int x0 = (COLS - largeur) / 2;
    int y0 = (LINES - hauteur) / 2 + 1;   /* ligne de la bordure haute des fenetres */
    int xm = x0;
    int xv = xm + wm + ECART;
    int xr = xv + wv + ECART;

    /* Titres, operateurs et statut : ecrits sur stdscr */
    mvprintw(y0 - 1, xm, "mat");
    mvprintw(y0 - 1, xv, "vec");
    mvprintw(y0 - 1, xr, "res");
    mvprintw(y0 + hm / 2, xm + wm + 1, "x");
    mvprintw(y0 + hm / 2, xv + wv + 1, "=");
    mvprintw(y0 + hmax + 1, x0,
             "Calcules : %d/%d | p = %d | x = %d | matrice %dx%d",
             nb_affiches, M, P, X, M, N);
    if (nb_affiches == M)
        mvprintw(y0 + hmax + 2, x0, "Calcul termine - appuyez sur une touche pour quitter.");
    wnoutrefresh(stdscr);

    WINDOW *wmat = newwin(hm, wm, y0, xm);
    WINDOW *wvec = newwin(hv, wv, y0, xv);
    WINDOW *wres = newwin(hr, wr, y0, xr);
    if (wmat == NULL || wvec == NULL || wres == NULL) {
        if (wmat) delwin(wmat);
        if (wvec) delwin(wvec);
        if (wres) delwin(wres);
        doupdate();
        return;
    }

    box(wmat, 0, 0);
    box(wvec, 0, 0);
    box(wres, 0, 0);

    for (int i = 0; i < M; ++i)
        for (int j = 0; j < N; ++j)
            mvwprintw(wmat, 1 + i, 1 + 2 * j, " %d", mat[i][j]);

    for (int j = 0; j < N; ++j)
        mvwprintw(wvec, 1 + j, 1, " %d ", vec[j]);

    for (int i = 0; i < M; ++i) {
        int calcule = snap[i] != NON_CALCULE;
        if (has_colors()) wattron(wres, COLOR_PAIR(calcule ? 1 : 2));
        mvwprintw(wres, 1 + i, 1, " %*d ", rw, snap[i]);
        if (has_colors()) wattroff(wres, COLOR_PAIR(calcule ? 1 : 2));
    }

    wnoutrefresh(wmat);
    wnoutrefresh(wvec);
    wnoutrefresh(wres);
    doupdate();

    delwin(wmat);
    delwin(wvec);
    delwin(wres);
}

static int tout_calcule(const int *snap) {
    for (int i = 0; i < M; ++i)
        if (snap[i] == NON_CALCULE) return 0;
    return 1;
}

static void *thread_affichage(void *arg) {
    (void)arg;
    int *snap = malloc((size_t)M * sizeof(*snap));
    if (snap == NULL) return NULL;
    for (int i = 0; i < M; ++i) snap[i] = NON_CALCULE;

    dessiner(snap);   /* etat initial : tout a -1 */

    for (;;) {
        struct timespec echeance;
        clock_gettime(CLOCK_REALTIME, &echeance);
        echeance.tv_nsec += 100 * 1000 * 1000;   /* reveil periodique : 100 ms */
        if (echeance.tv_nsec >= 1000000000L) {
            echeance.tv_nsec -= 1000000000L;
            echeance.tv_sec += 1;
        }

        pthread_mutex_lock(&verrou);
        while (!maj_demandee && !arret) {
            if (pthread_cond_timedwait(&cond_maj, &verrou, &echeance) == ETIMEDOUT)
                break;
        }
        int maj = maj_demandee;
        int stop = arret;
        if (maj) {
            /* Copie rapide sous verrou, dessin hors verrou. */
            memcpy(snap, vec_resultat, (size_t)M * sizeof(*snap));
            nb_depuis_maj = 0;
            maj_demandee = 0;
        }
        pthread_mutex_unlock(&verrou);

        if (stop) break;

        int redessiner = maj;
        int ch;
        while ((ch = getch()) != ERR)          /* non bloquant (nodelay) */
            if (ch == KEY_RESIZE) redessiner = 1;

        if (redessiner) dessiner(snap);
        if (tout_calcule(snap)) break;
    }

    /* Fin : on attend une touche, en gerant le redimensionnement. */
    if (tout_calcule(snap)) {
        nodelay(stdscr, FALSE);
        int ch;
        while ((ch = getch()) == KEY_RESIZE)
            dessiner(snap);
    }

    free(snap);
    return NULL;
}

/* ------------------------------------------------------------------ */
/*                                main                                 */
/* ------------------------------------------------------------------ */

static void liberer(void) {
    free(vec);
    free(vec_resultat);
    free(mat_stockage);
    free(mat);
}

int main(int argc, char *argv[]) {
    if (argc != 1 && argc != 6) {
        fprintf(stderr, "Usage : %s [M N p x delai_ms]\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (argc == 6) {
        M = atoi(argv[1]);
        N = atoi(argv[2]);
        P = atoi(argv[3]);
        X = atoi(argv[4]);
        DELAI_MS = atoi(argv[5]);
    }
    if (M <= 0 || N <= 0 || P <= 0 || P > M || X <= 0 || DELAI_MS < 0) {
        fprintf(stderr, "Parametres invalides : M, N, x > 0 ; 1 <= p <= M ; delai >= 0.\n");
        return EXIT_FAILURE;
    }

    /* ---- Initialisation des donnees ---- */
    gsl_rng_env_setup();
    gsl_rng *r = gsl_rng_alloc(gsl_rng_default);
    if (r == NULL) {
        fprintf(stderr, "Impossible d'allouer le generateur aleatoire.\n");
        return EXIT_FAILURE;
    }
    gsl_rng_set(r, (unsigned long)time(NULL));

    mat_stockage = malloc((size_t)M * N * sizeof(int));
    mat = malloc((size_t)M * sizeof(int *));
    vec = malloc((size_t)N * sizeof(int));
    vec_resultat = malloc((size_t)M * sizeof(int));
    pthread_t *threads = malloc((size_t)P * sizeof(*threads));
    ThreadData *data = malloc((size_t)P * sizeof(*data));
    if (!mat_stockage || !mat || !vec || !vec_resultat || !threads || !data) {
        fprintf(stderr, "Allocation memoire impossible.\n");
        free(threads);
        free(data);
        liberer();
        gsl_rng_free(r);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < M; ++i)
        mat[i] = mat_stockage + (size_t)N * i;
    for (int i = 0; i < M; ++i)
        for (int j = 0; j < N; ++j)
            mat[i][j] = (int)(gsl_rng_get(r) % 5) + 1;
    for (int j = 0; j < N; ++j)
        vec[j] = (int)(gsl_rng_get(r) % 5) + 1;
    for (int i = 0; i < M; ++i)
        vec_resultat[i] = NON_CALCULE;
    gsl_rng_free(r);

    /* ---- Initialisation de ncurses (thread principal, avant tout thread) ---- */
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    if (has_colors()) {
        start_color();
        use_default_colors();
        init_pair(1, COLOR_GREEN, -1);   /* element calcule */
        init_pair(2, COLOR_RED, -1);     /* -1 : pas encore calcule */
    }

    /* ---- Lancement des threads ---- */
    pthread_t th_affichage;
    int erreur = pthread_create(&th_affichage, NULL, thread_affichage, NULL);
    if (erreur != 0) {
        endwin();
        fprintf(stderr, "Impossible de creer le thread d'affichage (erreur %d).\n", erreur);
        free(threads);
        free(data);
        liberer();
        return EXIT_FAILURE;
    }

    int threads_crees = 0;
    for (int i = 0; i < P; ++i) {
        data[i].debut = (int)((long)i * M / P);
        data[i].fin = (int)((long)(i + 1) * M / P);
        erreur = pthread_create(&threads[i], NULL, calcul_bloc, &data[i]);
        if (erreur != 0) {
            pthread_mutex_lock(&verrou);
            arret = 1;
            pthread_cond_signal(&cond_maj);
            pthread_mutex_unlock(&verrou);
            break;
        }
        ++threads_crees;
    }

    for (int i = 0; i < threads_crees; ++i)
        pthread_join(threads[i], NULL);
    pthread_join(th_affichage, NULL);

    endwin();

    if (threads_crees != P) {
        fprintf(stderr, "Impossible de creer le thread de calcul %d (erreur %d).\n",
                threads_crees, erreur);
        free(threads);
        free(data);
        liberer();
        return EXIT_FAILURE;
    }

    /* ---- Verification sequentielle (apres fermeture de ncurses) ---- */
    int resultat_verifie = 1;
    for (int i = 0; i < M && resultat_verifie; ++i) {
        int attendu = 0;
        for (int j = 0; j < N; ++j)
            attendu += mat[i][j] * vec[j];
        if (vec_resultat[i] != attendu)
            resultat_verifie = 0;
    }
    printf("Verification du resultat : %s\n", resultat_verifie ? "reussie" : "echouee");

    free(threads);
    free(data);
    liberer();
    return resultat_verifie ? EXIT_SUCCESS : EXIT_FAILURE;
}