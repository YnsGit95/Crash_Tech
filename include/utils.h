#ifndef UTILS_H
#define UTILS_H

#include "biblio.h"

void erreur_fatale(const char* message);//affiche "erreur" puis le programme s'arrete immédiatement grace a (exit) 
Mode texte_vers_mode(const char* texte);//elle recoit le mode (en texte)tapé et le rend en le mode qui le correspond
const char* nom_mode(Mode mode);//cest linverse de la fonction precedente et sert en affichage dans le main par exemple pour dire on est en train dexecuter quel mode
const char* texte_genre(int genre);//pour convertir(exp:1 cest a dire masculin)
const char* text_type(int type);//pour convertir(exp:1->conducteur)

#endif
