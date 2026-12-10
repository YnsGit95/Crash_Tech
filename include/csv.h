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
//letat de lecture de fichier csv:
typedef struct{
    FILE* fichier;
    char* buffer;//la memoire qui contient la ligne qu'on est entrain de lire
    size_t capacite;//taille de la memoire gerer automatiquement grace a getline
    unsigned long num_ligne;//numero de ligne en cours
    unsigned long nb_ignorees;//numero des lignes invalide
}LecteurCsv;

  //conversion des champs:
int champ_entier(char* champ, int* resultat);//Convertit un champ en entier et Renvoie 1 si la conversion réussit ou 0 sinon.
int champ_entier_optionnel(char* champ, int* resultat);//Comme champ_entier mais un champ vide est accepté et vaut -1
int champ_texte(char* champ, char* destination, size_t taille);//Copie un champ texte dans destination (de taille 'taille'avec'\0' compris renvoie 1 si le champ est non vide et tient dans destination ou 0 sinon.
int lire_ligne(char *texte, LigneCsv *res);//découpe une ligne du fichier en 9 colonnes et remplit res (la ligne est modifiée) renvoie 1 si la ligne est valide ou 0 sinon.

//Gestion du fichier CSV
void csv_ouvrir(LecteurCsv* lecteur, char* chemin);//ouvre le fichier et initialise le lecteur ou arrête le programme si l'ouverture échoue.
void retirer_fin_ligne(char* ligne);//supprime les caractères '\n' en fin de ligne.
int csv_suivante(LecteurCsv* lecteur, LigneCsv* res);//lit la prochaine ligne valide du fichier et la range dans res renvoie 1 si une ligne a été lue ou 0 à la fin du fichier.
void csv_fermer(LecteurCsv* lecteur);//libère le buffer et ferme le fichier.

#endif             
