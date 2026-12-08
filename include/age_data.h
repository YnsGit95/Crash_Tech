#ifndef AGE_DATA_H
#define AGE_DATA_H

#include "biblio.h"
#include "csv.h"

#define AGE_MAX 120
#define LARGEUR_BARRE 20

// lignes du tableau compte
#define G_HOMME 0
#define G_FEMME 1
#define G_AUTRE 2

// colonnes du tableau compte
#define T_CONDUCTEUR 0
#define T_PASSAGER   1
#define T_PIETON     2

// filtre desactive
#define TOUS -1

// tableau char
extern char* NOMS_GENRE[3];
extern char* NOMS_TYPE[3];

// un chainon par age
typedef struct age {
    int age;
    int compte[3][3];        // nombre de victimes : [genre][type]
    struct age* suivant;
} Age;

// ce qu'on met en colonnes dans le tableau
typedef enum {
    VUE_GENRE,   // hommes, femmes, autre
    VUE_TYPE     // conducteurs, passagers, pietons
} Vue;

// Liste chaînée
Age* creer_age(int age);
Age* trouver_ou_creer(Age** tete, int age);
void liberer_ages(Age* tete);

// Lecture du fichier
long charger_ages(char* chemin, Age** tete);

// Calculs
long compter(Age* a, int genre, int type);
int colonne_active(Vue vue, int c, int filtre_genre, int filtre_type);
long valeur_colonne(Age* a, Vue vue, int c, int filtre_genre, int filtre_type);

// Affichage
void repeter(char c, int n);
int longueur_barre(long valeur, long maxi);
void barre_vers_gauche(int n);
void barre_vers_droite(int n);
void texte_a_gauche(char* texte, int largeur);
void texte_a_droite(char* texte, int largeur);
void afficher_filtres(int filtre_genre, int filtre_type);
void afficher_pyramide(Age* tete, Vue vue, int filtre_genre, int filtre_type);

// Menu
void lancer_age_data(char* chemin);
#endif
