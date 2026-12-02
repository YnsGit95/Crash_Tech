#include "biblio.h"
#include "age_data.h"
#include "csv.h"

#define AGE_MAX 120
#define LARGEUR_BARRE 25

// Indices de genre:les trois genres
#define G_HOMME 0
#define G_FEMME 1
#define G_AUTRE 2




Age* trouver_ou_creer(Age** tete, int age) {
    Age** courant = tete;

    while (*courant != NULL && (*courant)->age < age)
        courant = &(*courant)->suivant;

    if (*courant != NULL && (*courant)->age == age)
        return *courant;

    Age* nouveau = calloc(1, sizeof(Age));  //memoire allouee  avec des  zeros partout(on a un seul element0) 
    if (nouveau == NULL)
        erreur_fatale("Allocation mémoire impossible");
    nouveau->age = age;
    nouveau->suivant = *courant;
    *courant = nouveau;
    return nouveau;
}
  
  
  

  
void afficher_pyramide(const Age* tete, Vue vue, int filtre){

}

void liberer_ages(Age* tete){

}

void lancer_age_data(const char* chemin)[

}
