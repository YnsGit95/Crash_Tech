#ifndef AGE_DATA_H
#define AGE_DATA_H

#include "biblio.h"
#include "csv.h"

#define AGE_MAX 120
#define LARGEUR_BARRE 20

//lignes du tableau compte
#define G_HOMME 0
#define G_FEMME 1
#define G_AUTRE 2

//colonnes du tableau compte
#define T_CONDUCTEUR 0
#define T_PASSAGER   1
#define T_PIETON     2

//filtre desactive
#define TOUS -1

//un chainon par age
typedef struct age{
    int age;
    int compte[3][3];//nombre de victimes : [genre][type]
    struct age* suivant;
}Age;

//ce qu'on met en colonnes dans le tableau
typedef enum{
    VUE_GENRE,//hommes,femmes,autre
    VUE_TYPE //conducteurs,passagers,pietons
} Vue;

// Liste chaînée
Age* creer_age(int age);//cree un chaînon pour cet age avec tous les compteurs à 0.
Age* trouver_ou_creer(Age** tete, int age);//cherche le chainon de cet age sil existe sinon il le cree
void liberer_ages(Age* tete);//liberer toute la memoire de la liste

// Lecture du fichier
long charger_ages(char* chemin, Age** tete);//lit tout le csv et rempli la liste et renvoie le nombre de victime compté 

// Calculs
long compter(Age* a, int genre, int type);//additionne les victimes d'un chaînon selon les filtres genre et type
int colonne_active(Vue vue, int c, int filtre_genre, int filtre_type);//indique si la colonne c de la pyramide est affichee(1) ou masquee par un filtre(0).
long valeur_colonne(Age* a, Vue vue, int c, int filtre_genre, int filtre_type);//nombre de victimes de la colonne c pour ce chaînon en tenant compte des filtres.

// Affichage
void repeter(char c, int n);//affiche n fois le caractère c(le hashttag pour notre cas par exemple)
int longueur_barre(long valeur, long maxi);//Convertit une valeur en longueur de barre(de 0 à LARGEUR_BARRE) proportionnellement à la valeur maximale(maxi).
void barre_vers_gauche(int n);//on va faire des espaces et apres'#'
void barre_vers_droite(int n);//linverse  de la precedente dabord les hashtags et apres les espaces(les espaces cest juste pour arriver a 20 caractere)
void texte_a_gauche(char* texte, int largeur);//cest la meme chose que ces deux precedents ce qui change juste dans les precedentes on affiche des hashtags ùais la on doit afficher le 'texte'(espace apres texte)
void texte_a_droite(char* texte, int largeur);//(texte apres espace)
void afficher_filtres(int filtre_genre, int filtre_type);//affiche les filtres actuellement appliqués(le genre et le type).
void afficher_pyramide(Age* tete, Vue vue, int filtre_genre, int filtre_type);//on va afficher notre pyramide selon les filtres quon a mis dans notre fonction

// Menu
void lancer_age_data(char* chemin);//la fonction avec laquelle on fait marcher ce mode
#endif
