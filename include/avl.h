#ifndef AVL_H
#define AVL_H

#include "biblio.h"
#include "csv.h"

pAccident creer_Arbre(const char *cle);
pAccident ajouter_Fils_Gauche(pAccident a, const char *cle);
pAccident ajouter_Fils_Droit(pAccident a, const char *cle);

pAccident Rotation_Gauche(pAccident A);
pAccident Rotation_Droite(pAccident A);
pAccident Double_Rotation_Gauche(pAccident A);
pAccident Double_Rotation_Droite(pAccident A);
pAccident equilibrer_AVL(pAccident A);

pAccident insertion_AVL(pAccident A, const char *cle, int *h);
pAccident supp_Min_AVL(pAccident A, pAccident *min, int *h);
pAccident supp_AVL(pAccident A, const char *cle, int *h);

pAccident rechercher_AVL(pAccident A, const char *cle);
void liberer_AVL(pAccident A);

#endif
