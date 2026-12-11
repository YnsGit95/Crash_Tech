#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include "biblio.h"
#include <ctype.h>
#include "avl.h"
#include "menu.h"
#include "utils.h"
#include "csv.h"
//taille de la clé d'un accident:4 chiffres d'année +8 chiffres d'identifiant + '\0'
#define TAILLE_CLE_CRASH 13
#define LONGUEUR_ID_COLLISION 8

void normaliser_id_collision(const char* src, char* dest, size_t taille);
int id_saisie_valide(const char* s);

//fabrique la cle a partir de l'annee et du collision_id
void fabriquer_cle_crash(char* dest, int taille_dest, int annee, char* id_collision);

// creation et ajout des maillons vehicule et victime
Victime* creer_victime_crash(int place, int genre, int age, int gravite, int type);//Crée une victime avec les informations données.
void ajouter_victime_crash(Victime** tete, Victime* nouvelle);//ajoute un victime a la liste *tete
Vehicule* trouver_ou_creer_vehicule_crash(Vehicule** tete, char* vehicule_id, int purpose);//renvoie le véhicule portant cet identifiant dans la liste *tete et le cree s'il n'existe pas encore.

// chargement, recherche, affichage et boucle du mode CRASH_DATA
unsigned long charger_crashs(char* chemin, pAccident* racine);//lit le fichier CSV et remplit l'AVL *racine et renvoie le nombre de lignes chargees.
pAccident rechercher_accident_crash(pAccident racine, int annee, char* id_collision);//cherche l'accident correspondant à l'année et au collision_id et renvoie NULL s'il n'existe pas.
void afficher_crash(pAccident crash);//affiche un accident:ses vehicules(avec le motif du trajet)puis les victimes de chacun.
void lancer_crash_data(char* chemin);//elle charge le fichier puis boucle sur les recherches de lutilisateur
unsigned long charger_crashs(char* chemin, pAccident* racine);

#endif
