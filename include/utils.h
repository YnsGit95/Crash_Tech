#ifndef UTILS_H
#define UTILS_H

#include "biblio.h"

// Gestion des erreurs
void erreur_fatale(char* message);

// Conversion et libellés
Mode texte_vers_mode(char* texte);
char* nom_mode(Mode mode);
char* texte_type(int type);

#endif
