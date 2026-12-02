#ifndef AGE_DATA_H
#define AGE_DATA_H

#include "biblio.h"

typedef struct age {
  int age;
  unsigned int compte[3][3]; //premier crochet c'est le genre et le deuxieme c'est le type de conducteur
  struct age* suivant;
} Age;

void lancer_age_data(const char* chemin);

#endif
