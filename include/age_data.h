#ifndef AGE_DATA_H
#define AGE_DATA_H

#include "biblio.h"
#include "csv.h"

// un chainon par age
typedef struct age {
    int age;
    int compte[3][3];        // nombre de victimes : [genre][type]
    struct age* suivant;
} Age;

// ce qu'on met en colonnes dans le tableau
typedef enum {
    VUE_GENRE,   // hommes, femmes, autre
    VUE_TYPE     // conducteurs, passagers, pietons
} Vue;

Age* trouver_ou_creer(Age** tete, int age);
long charger_ages(const char* chemin, Age** tete);
long compter(Age* a, int genre, int type);
void afficher_pyramide(Age* tete, Vue vue, int filtre_genre, int filtre_type);
void liberer_ages(Age* tete);
void lancer_age_data(const char* chemin);

#endif