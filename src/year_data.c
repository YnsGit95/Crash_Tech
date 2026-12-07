#include "year_data.h"
#include "csv.h"
#include "menu.h"
//pour le year data on voulait avoir les stats par annees ou Les compteurs sont rangés dans un TABLEAU STATIQUE de 20 cases avec une case par anneee
 
static void initialiser_stats(StatAnnee tab[]){//on va mettre tous les stats a 0
 for (int i = 0; i < NB_ANNEES; i++) {
        tab[i].nb_accidents = 0;
        tab[i].nb_indemnes = 0;
        tab[i].nb_tues = 0;
        tab[i].nb_graves = 0;
        tab[i].nb_legers = 0;
    }
}
//la on va lire le fichier csv et remplir notre tableau
static unsigned long charger_annees(const char* chemin, StatAnnee tab[]){//le chemin cest le dossier a etudier
    LecteurCsv lecteur;//lecture de notre csv
    LigneCsv ligne;//la ligne est decoupe  en case 
    unsigned long hors_periode = 0;//les lignes dans lannee nest pas entre 2005 et 2024
    unsigned long nb_lignes = 0;//ligne lu avec succes

    // accident de la ligne précédente pour savoir quand on passe au suivant 
    int annee_prec = -1;//-1 parcequil nexiste pas encore une ligne precedente
    char id_prec[TAILLE_ID_COLLISION] = "";//texte vide au depart(puisquon a pas encore parcourue une ligne)

    csv_ouvrir(&lecteur, chemin);//on ouvre notre fichier chemin 
   //le csv suivante nous renvoie 1 si la ligne est bien valide 0sinon
    while (csv_suivante(&lecteur, &ligne)){
        nb_lignes++;
      
        if (ligne.annee < ANNEE_MIN || ligne.annee > ANNEE_MAX){//anee hors la periode donnee 
            hors_periode++;
            continue;
        }
        StatAnnee* s = &tab[ligne.annee - ANNEE_MIN];//s pointe sur la case de l'année lue(puisque nootre tableau est entre 0 et 20

        //une ligne=une victime. Les victimes d'un même accident se suivent donc un nouvel accident commence quand l'année ou l'id change.
        if (ligne.annee != annee_prec || strcmp(ligne.collision_id, id_prec) != 0) {
            s->nb_accidents++;//on a un nouveau accident
            annee_prec = ligne.annee;//on retient cet accident
            strcpy(id_prec, ligne.collision_id);//pour la comparaison avec la ligne suivante
        }

        switch (ligne.gravite) {
            case 1: s->nb_indemnes++; break;//1:cest un indemne 
            case 2: s->nb_tues++;     break;//2:cest un tué
            case 3: s->nb_graves++;   break;//3:blesse grave
            case 4: s->nb_legers++;   break;//4:blesse leger
            default: break;           //gravité inconnue:on ne la compte pas 
        }
    }

    printf("%lu lignes valides,%lu lignes ignorées(mal formées)\n",nb_lignes,lecteur.nb_ignorees);//resumé de la lecture.note:"nb_lignes"inclut les lignes hors période(2005-2024)
    csv_fermer(&lecteur);
    return hors_periode;
}

//la on va afficher les statistiques dune annee
static void afficher_annee(const StatAnnee* s, int annee){//avec s cest le compteur de cet annee et lannee utilise ici juste pour laffichage
    unsigned int nb_victimes = s->nb_indemnes + s->nb_tues + s->nb_graves + s->nb_legers;

    afficher_titre("YEAR_DATA");
    printf("  Année %d\n\n", annee);
    printf("  Accidents          : %u\n", s->nb_accidents);//pour le u cest a dire un entier unsigned(entier positif)
    printf("  Victimes           : %u\n", nb_victimes);
    printf("    - tués           : %u\n", s->nb_tues);
    printf("    - blessés graves : %u\n", s->nb_graves);
    printf("    - blessés légers : %u\n", s->nb_legers);
    printf("    - indemnes       : %u\n", s->nb_indemnes);
}

//ici on charge le fichier puis laisse l'utilisateur consulter les années
void lancer_year_data(const char* chemin){
    StatAnnee tab[NB_ANNEES];//notre tableau avec 20 case une pour chaque annee    
    int annee;//cest lannee demande par lutilisateur

    initialiser_stats(tab);//on les remet tous a zero
   //lire le fichier et remplir le tableau
    printf("\nChargement de %s ...\n", chemin);//chemin cest le fichier que lutilisateur a choisi pour tester
    unsigned long hors_periode = charger_annees(chemin, tab);
    if (hors_periode > 0)
        printf("%lu lignes hors de la période %d-%d(ignorées)\n", hors_periode, ANNEE_MIN, ANNEE_MAX);

    do{//boucle pour consulter une annee on refait tans que lutilisateur ne tape pas 0
        printf("\nDe quelle année voulez-vous voir les statistiques?(%d-%d, 0 pour revenir)\n",ANNEE_MIN, ANNEE_MAX);//le point dinterrogation appartient a la question
        annee = lire_entier("> ", 0, ANNEE_MAX);//lit le nombre donne et redemande si il nest pas valide

        if(annee != 0 && annee < ANNEE_MIN)
            printf("Pas de données avant %d.\n", ANNEE_MIN);
        else if(annee != 0)
            afficher_annee(&tab[annee - ANNEE_MIN], annee);
    } while(annee != 0);

}
