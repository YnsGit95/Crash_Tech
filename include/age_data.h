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

Age* trouver_ou_creer(Age** tete, int age);//cherche le chainon de cet age sil existe sinon il le cree
long charger_ages(const char* chemin, Age** tete);//lit tout le csv et rempli la liste et renvoie le nombre de victime compté 
long compter(Age* a, int genre, int type);//additionne les victimes d'un chaînon selon les filtres genre et type
void afficher_pyramide(Age* tete, Vue vue, int filtre_genre, int filtre_type);//on va afficher notre pyramide selon les filtres quon a mis dans notre fonction
void liberer_ages(Age* tete);//liberer toute la memoire de la liste
void lancer_age_data(const char* chemin);//la fonction avec laquelle on fait marcher ce mode

#endif
