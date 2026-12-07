#include "utils.h"
//cette fonction affiche un message derreur et apres on arrete le programe et arrete tout le programe si on peut pas continuer
void erreur_fatale(const char* message) {//message il va expliquer lerreur
    fflush(stdout);  //permet de vider le tampon pour afficher tous les printf précedents avant que le programme s'arrète.
    fprintf(stderr, "\nERREUR : %s\n", message);
    exit(EXIT_FAILURE);
}
//cette fonction Convertit le texte tapé dans le terminal en valeur de l'enum Mode
Mode texte_vers_mode(const char* texte) {
    if (strcmp(texte, "YEAR_DATA") == 0){
      return MODE_YEAR;
    }
    if (strcmp(texte, "AGE_DATA") == 0){
      return MODE_AGE;
    }
    if (strcmp(texte, "CRASH_DATA") == 0){
      return MODE_CRASH;
    }
    return MODE_INVALIDE;
}

const char* nom_mode(Mode mode) {
    switch (mode) {
        case MODE_YEAR:  return "YEAR_DATA";
        case MODE_AGE:   return "AGE_DATA";
        case MODE_CRASH: return "CRASH_DATA";
        default:         return "?";//tous les autres cas avec "?" cest juste pour dire quonn connait pas ce mode
    }
}


const char* texte_type(int type){
    switch(type){
        case 1 : return "conducteurs";
        case 2 : return "passagers";
        case 3 : return "piétons";
        default : return "inconnu";
    }
}

