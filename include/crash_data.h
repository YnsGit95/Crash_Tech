#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include "avl.h"
#include "csv.h"

#define TAILLE_CLE_CRASH 13

// fabrique la cle a partir de l'annee et du collision_id
void fabriquer_cle_crash(char* dest, int taille_dest, int annee, char* id_collision);

// creation et ajout des maillons vehicule et victime
Victime* creer_victime_crash(int place, int genre, int age, int gravite, int type);
void ajouter_victime_crash(Victime** tete, Victime* nouvelle);
Vehicule* trouver_ou_creer_vehicule_crash(Vehicule** tete, char* vehicule_id, int purpose);

// chargement, recherche, affichage et boucle du mode CRASH_DATA
unsigned long charger_crashs(char* chemin, pAccident* racine);
pAccident rechercher_accident_crash(pAccident racine, int annee, char* id_collision);
void afficher_crash(pAccident crash);
void lancer_crash_data(char* chemin);

#endif
