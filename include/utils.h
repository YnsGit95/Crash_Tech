#ifndef UTILS_H
#define UTILS_H

#include "biblio.h"

// Gestion des erreurs
void erreur_fatale(char* message);////affiche un message d'erreur sur stderr puis arrête le programme(code d'échec) avec stderr affiche les erreurs rencontres

// Conversion et libellés
Mode texte_vers_mode(char* texte);//Convertit l'argument tapé("YEAR_DATA", "AGE_DATA", "CRASH_DATA") en son Mode sinon MODE_INVALIDE.
char* nom_mode(Mode mode);//convertit un Mode en texte ("?"si inconnu).
char* texte_type(int type);//Convertit un type d'usager (1, 2, 3)en libellé pluriel :"conducteurs", "passagers", "piétons".

#endif
