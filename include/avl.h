#ifndef AVL_H
#define AVL_H

#include "biblio.h"
#include "csv.h"

//min et max(renvoient le plus grand(max) ou le plus petit(min) de 2 ou 3 entiers utilisées pour recalculer les facteurs d'équilibre lors des rotations)
int max2(int a, int b);
int min2(int a, int b);
int max3(int a, int b, int c);
int min3(int a, int b, int c);

// Libération mémoire
void liberer_victimes(Victime *v);//libere une liste de victimes.
void liberer_vehicules(Vehicule *v);//libere une liste de vehicules ainsi que les victimes de chacun
void liberer_noeud(pAccident a);//libere un nœud accident avec ses véhicules et ses victimes(sans toucher à ses fils)
void liberer_AVL(pAccident a);//libere tout larbre

// Création et rotations AVL
pAccident creer_Arbre(char* cle);//crée un nœud isole avec la clé donnée(sans véhicule avec équilibre 0 et sans fils).
pAccident ajouter_Fils_Gauche(pAccident a, char* cle);//cree un nœud avec la clé donnee et l'attache comme fils gauche de a et renvoie le nouveau fils.
pAccident ajouter_Fils_Droit(pAccident a, char* cle);//la meme chose que la precedente mais juste il lattache comme fils doit.
pAccident Rotation_Gauche(pAccident a);//rotations simples et renvoient la nouvelle racine du sous-arbre.
pAccident Rotation_Droite(pAccident a);//rotations simples et renvoient la nouvelle racine du sous-arbre.
pAccident Double_Rotation_Gauche(pAccident a);//le cas dune rotation double(zig-zag)
pAccident Double_Rotation_Droite(pAccident a);
pAccident equilibrer_AVL(pAccident a);//rééquilibre le nœud si son facteur d'équilibre est hors de[-1, 1] et renvoie la nouvelle racine du sous-arbre.

// Opérations sur l'AVL
pAccident insertion_AVL(pAccident a, char* cle, int *h);//insere la cle dans l'arbre(sans doublon) et renvoie la nouvelle racine avec(*h) vaut 1 si la hauteur du sous-arbre a augmente.
pAccident supp_Min_AVL(pAccident a, pAccident *min, int *h);//detache le plus petit nœud du sous-arbre qui est rangé dans *min et renvoie la nouvelle racine et (*h) vaut 1 si la hauteur du sous-arbre a diminue.
pAccident supp_AVL(pAccident a, char* cle, int *h);//supprime le nœud portant la clé donnée et renvoie la nouvelle racine avec(*h) vaut 1 si la hauteur du sous-arbre a diminue.
pAccident rechercher_AVL(pAccident a, char* cle);//cherche la clé dans l'arbre et renvoie le nœud trouvé ou NULL s'il n'existe pas.

#endif
