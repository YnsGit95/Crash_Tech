
#ifndef CSV_H   // Si CSV_H n'est pas encore défini on le defini juste apres:
#define CSV_H   //cest la ou on la defini sinon

#include "biblio.h"

typedef struct{
    int annee;              // Colonne 1:     année de l'accident(dee 2005 a 2024)
    char collision_id[TAILLE_ID_COLLISION];   // Colonne 2 : id de l'accident(on va lire dans chaque ligne)
    char vehicule_id[TAILLE_ID_VEHICULE];    // Colonne 3 :  id du véhicule(selon ce qui est marque sur le fichier)
    int place;              // Colonne 4 : place dans le véhicule(location)
    int type;               // Colonne 5 :  1 conducteur,2 passager,3 piéton(user_type)
    int gravite;            // Colonne 6 :1 indemne,2 tué,3 blessé grave,4 blessé léger
    int genre;              // Colonne 7 :1 masculin, 2 féminin,autre si non relevé
    int annee_naissance;    // Colonne 8 :année de naissance (0 si vide)
    int trajet;             // Colonne 9 :type de trajet (la raison de ce trajet)
}LigneCsv;//ce qui contient une ligne de notre fichier .csv

typedef struct{
    FILE* fichier;
    char* buffer;//la memoire qui contient la ligne qu'on est entrain de lire
    size_t capacite;//taille de la memoire gerer automatiquement grace a getline
    unsigned long num_ligne;//numero de ligne en cours
    unsigned long nb_ignorees;//numero des lignes invalide
}LecteurCsv;

int lire_ligne(char *texte,LigneCsv *res);//la fonction:renvoie 1 si la ligne est bonne sinon elle renvoie 0
void csv_ouvrir(LecteurCsv* lecteur,char* chemin);//pour ouvrir le fichier et met le lecteur a 0(le programme sarrete si le fichier est introuvable)
int csv_suivante(LecteurCsv* lecteur,LigneCsv* res);//lit la prochaine ligne et la stock dans res si elle est valide(renvoie 1 si une ligne ete  lue 0 si on est a la fin du fichier
void csv_fermer(LecteurCsv* lecteur);//ferme le fichier et libére la memoire du buffer

#endif             
