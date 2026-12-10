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

// Initialisation
void initialiser_stats(StatAnnee tab[]);//met tous les compteurs du tableau a 0.

// Lecture du fichier
unsigned long charger_annees(char* chemin, StatAnnee tab[]);//lit le fichier CSV et remplit le tableau.renvoie le nombre de lignes lues.

// Affichage
void afficher_annee(StatAnnee* s, int annee);//affiche les statistiques d'une année(s:compteurs de cette année).

// Menu
void lancer_year_data(char* chemin);///cette fonction charge le fichier chemin et laisse lutilisateur consulter les states par année

#endif
