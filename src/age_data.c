#include "age_data.h"


#define AGE_MAX 120
#define LARGEUR_BARRE 25

// Indices de genre:les trois genres
#define G_HOMME 0
#define G_FEMME 1
#define G_AUTRE 2
#define TOUS   -1 

//indice de type de personne 
#define T_CONDUCTEUR 0
#define T_PASSAGER   1
#define T_PIETON     2

//on mis notre tableau double avec [genre][type]
Age* trouver_ou_creer(Age** tete, int age) {//pour creer notree liste dchaineees qui contient un tableau avec les données quon a besoin 
    Age** courant = tete;

    while (*courant != NULL && (*courant)->age < age)
        courant = &(*courant)->suivant;

    if (*courant != NULL && (*courant)->age == age){ //si cela existe deja on va pas le remettre
        return *courant;
    }
    Age* nouveau = calloc(1, sizeof(Age));  //memoire allouee  avec des  zeros partout(on a un seul element0) 
    if (nouveau == NULL)
        erreur_fatale("Allocation mémoire impossible");
    nouveau->age = age;
    nouveau->suivant = *courant;
    *courant = nouveau;
    return nouveau;
}
  
 long charger_ages(const char* chemin, Age** tete) {//chemin cest notre fichier quon voulait ouvrir  
    LecteurCsv lecteur;
    LigneCsv ligne;
    unsigned long comptees = 0;//les n ombres de victimes 
    unsigned long ignorees = 0;//cest pour les victimes ou on n'a pas l'annee de naissance 

    csv_ouvrir(&lecteur, chemin);//on ouvre notre fichier 

     while (csv_suivante(&lecteur, &ligne)) {//si cest notre ligne existe 
        //age au moment de l'accident 
        int age = ligne.annee - ligne.annee_naissance;
        //verifiee nos donnees 
          if (ligne.annee_naissance <= 0 || age < 0 || age > AGE_MAX || ligne.type < 1 || ligne.type > 3) {
            ignorees++;
            continue;
        }
     if (ligne.genre == 1) {//on va voir on est sur quel genre 
    g = G_HOMME;
}
else {
    if (ligne.genre == 2) {
        g = G_FEMME;
    }
    else {
        g = G_AUTRE;
    }
 //maintenant on va remplir notre tableau chainee avec ce qui est trouve
     Age* a = trouver_ou_creer(tete, age);
        a->compte[g][ligne.type - 1]++;      //cest un tableau double avec [genre][type]
        comptees++;
    }
printf("%lu de victimes comptées, %lu ignorées (pas d'âge ou de type exploitable)\n",
           comptees, ignorees);
    printf("  %lu lignes du fichier mal formées\n", lecteur.nb_ignorees);
    csv_fermer(&lecteur);
    return comptees;
  }
}
long compter(const Age* a, int genre, int type) {
    unsigned long total = 0;//un compteur vide danslequel on va additionner les cases acceptes(pas mal formé) juste pour la robustesse du programme 

    for (int g = 0; g < 3; g++) {//on va parcourir les trois lignes de chaque genre 
        if (genre != TOUS && g != genre)//genre cest nous ce qu'on demande et le g cest le genre parcourue dans le tableau 
            continue;
        for (int t = 0; t < 3; t++) {//on va parcourir les colonnes qui sont les types
            if (type != TOUS && t != type)//type cest nous ce quon demande et t le  type parcourue dans le tableau 
                continue;
            total += a->compte[g][t];//on va ajouter cette ligne de tableau 
        }
    }
    return total;
}







void afficher_pyramide(const Age* tete, Vue vue, int filtre){

}

void liberer_ages(Age* tete){

}

void lancer_age_data(const char* chemin)[

}
6
