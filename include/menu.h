#ifndef MENU_H
#define MENU_H

#include "biblio.h"

//ou on va chercher notre data
#define DOSSIER_DONNEES "data"

// Affichage et saisie
void afficher_titre(char* titre);
int lire_entier(char* invite, int min, int max);

// Navigation du menu
Mode menu_choisir_mode(void);
int menu_choisir_fichier(char* chemin, size_t taille);

#endif
