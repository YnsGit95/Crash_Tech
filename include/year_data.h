#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#include "biblio.h"
//Les compteurs d'une seule année. Chaque case est un compteur qui démarre a 0 et qu'on augmente de 1 a chaque victime ou accident lu.
typedef struct{
    unsigned int nb_accidents;
    unsigned int nb_indemnes;
    unsigned int nb_tues;
    unsigned int nb_graves;
    unsigned int nb_legers;
} StatAnnee;
//cette fonction charge le fichier chemin et laisse lutilisateur consulter les states par année
void lancer_year_data(const char* chemin);

#endif
