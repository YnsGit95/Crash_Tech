#ifndef AVL_H
#define AVL_H

#include "biblio.h"
#include "csv.h"

pAccident creer_Arbre(const char *cle);
pAccident ajouter_Fils_Gauche(Accident *a, const char *cle);
pAccident ajouter_Fils_Droit(Accident *a, const char *cle);

pAccident Rotation_Gauche(Accident *A);
pAccident Rotation_Droite(Accident *A);
pAccident Double_Rotation_Gauche(Accident *A);
pAccident Double_Rotation_Droite(Accident *A);
pAccident equilibrer_AVL(Accident *A);

pAccident insertion_AVL(Accident *A, const char *cle, int *h);
pAccident supp_Min_AVL(Accident *A, Accident **min, int *h);
pAccident supp_AVL(Accident *A, const char *cle, int *h);

pAccident rechercher_AVL(Accident *A, const char *cle);
void liberer_AVL(Accident *A);

#endif
