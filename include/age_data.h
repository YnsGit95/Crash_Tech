#ifndef AGE_DATA_H
#define AGE_DATA_H

#include "biblio.h"
#include "csv.h"

#define AGE_MAX 120
#define LARGEUR_BARRE 25

// Indices de genre:les trois genres
#define G_HOMME 0
#define G_FEMME 1
#define G_AUTRE 2

typedef struct age {
  int age;
  unsigned int compte[3][3]; //premier crochet c'est le genre et le deuxieme c'est le type de conducteur
  struct age* suivant;
} Age;

void lancer_age_data(const char* chemin);
Age* trouver_ou_creer(Age** tete, int age);
void afficher_pyramide(const Age* tete, Vue vue, int filtre);
void liberer_ages(Age* tete);
void lancer_age_data(const char* chemin);

#endif
