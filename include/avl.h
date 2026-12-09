#ifndef AVL_H
#define AVL_H

#include "biblio.h"
#include "csv.h"

// Min / Max
int max2(int a, int b);
int min2(int a, int b);
int max3(int a, int b, int c);
int min3(int a, int b, int c);

// Libération mémoire
void liberer_victimes(Victime *v);
void liberer_vehicules(Vehicule *v);
void liberer_noeud(pAccident a);
void liberer_AVL(pAccident a);

// Création et rotations AVL
pAccident creer_Arbre(char* cle);
pAccident ajouter_Fils_Gauche(pAccident a, char* cle);
pAccident ajouter_Fils_Droit(pAccident a, char* cle);
pAccident Rotation_Gauche(pAccident a);
pAccident Rotation_Droite(pAccident a);
pAccident Double_Rotation_Gauche(pAccident a);
pAccident Double_Rotation_Droite(pAccident a);
pAccident equilibrer_AVL(pAccident a);

// Opérations sur l'AVL
pAccident insertion_AVL(pAccident a, char* cle, int *h);
pAccident supp_Min_AVL(pAccident a, pAccident *min, int *h);
pAccident supp_AVL(pAccident a, char* cle, int *h);
pAccident rechercher_AVL(pAccident a, char* cle);

#endif#ifndef AVL_H
#define AVL_H

#include "biblio.h"
#include "csv.h"

// Min / Max
int max2(int a, int b);
int min2(int a, int b);
int max3(int a, int b, int c);
int min3(int a, int b, int c);

// Libération mémoire
void liberer_victimes(Victime *v);
void liberer_vehicules(Vehicule *v);
void liberer_noeud(pAccident a);
void liberer_AVL(pAccident a);

// Création et rotations AVL
pAccident creer_Arbre(char* cle);
pAccident ajouter_Fils_Gauche(pAccident a, char* cle);
pAccident ajouter_Fils_Droit(pAccident a, char* cle);
pAccident Rotation_Gauche(pAccident a);
pAccident Rotation_Droite(pAccident a);
pAccident Double_Rotation_Gauche(pAccident a);
pAccident Double_Rotation_Droite(pAccident a);
pAccident equilibrer_AVL(pAccident a);

// Opérations sur l'AVL
pAccident insertion_AVL(pAccident a, char* cle, int *h);
pAccident supp_Min_AVL(pAccident a, pAccident *min, int *h);
pAccident supp_AVL(pAccident a, char* cle, int *h);
pAccident rechercher_AVL(pAccident a, char* cle);

#endif
