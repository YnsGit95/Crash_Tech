#ifndef MENU_H
#define MENU_H

#include "biblio.h"

//dossier dans lequel on cherche les fichiers .csv
#define DOSSIER_DONNEES "data"

//affichage et saisie
void afficher_titre(char* titre);////affiche un titre encadré par deux lignes de séparation.
int lire_entier(char* invite, int min, int max);//demande un entier compris entre min et max(inclus) et redemande tant que la saisie est invalide et invite:cest un texte affiché avant la saisie.

// Navigation du menu
Mode menu_choisir_mode(void);//affiche le menu principal et renvoie le mode choisi(MODE_QUITTER si l'utilisateur quitte).et void pour dire que yen a rien dedans rien que ca.
int menu_choisir_fichier(char* chemin, size_t taille);//liste les fichiers .csv du dossier de données(ou propose de saisir un autre chemin)et recopie le chemin du fichier choisi dans chemin(taille : nombre de cases de chemin). Renvoie 1 si un fichier lisible a été choisi ou 0 si l'utilisateur revient en arrière ou si le fichier est illisible.

#endif
