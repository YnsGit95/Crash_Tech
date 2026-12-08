#include "year_data.h"
#include "csv.h"
#include "menu.h"
#include "utils.h"
#include <stdlib.h>
#include <string.h>

// pour le year data on voulait avoir les stats par annees ou Les compteurs sont rangés dans un TABLEAU STATIQUE de 20 cases avec une case par anneee

// maillon de liste pour retenir les identifiants d'accidents (collision_id) déjà vus sur une année
typedef struct NoeudId {
    char id[TAILLE_ID_COLLISION];
    struct NoeudId* suivant;
} NoeudId;

void initialiser_stats(StatAnnee tab[]) { // on va mettre tous les stats a 0
    for (int i = 0; i < NB_ANNEES; i++) {
        tab[i].nb_accidents = 0;
        tab[i].nb_indemnes = 0;
        tab[i].nb_tues = 0;
        tab[i].nb_graves = 0;
        tab[i].nb_legers = 0;
    }
}

// vérifie si un collision_id a déjà été compté dans la liste de l'année
int id_deja_vu(NoeudId* tete, char* id) {
    NoeudId* courant = tete;
    while (courant != NULL) {
        if (strcmp(courant->id, id) == 0) {
            return 1; // déjà vu
        }
        courant = courant->suivant;
    }
    return 0; // pas encore vu
}

// ajoute un nouveau collision_id en tête de la liste de l'année
void ajouter_id(NoeudId** tete, char* id) {
    NoeudId* nouveau = malloc(sizeof(NoeudId));
    if (nouveau == NULL) {
        erreur_fatale("Allocation mémoire impossible lors du suivi des accidents");
    }
    strcpy(nouveau->id, id);
    nouveau->suivant = *tete;
    *tete = nouveau;
}

// libère toute la mémoire allouée pour une liste d'identifiants
void liberer_ids(NoeudId* tete) {
    while (tete != NULL) {
        NoeudId* suivant = tete->suivant; // à récupérer avant le free
        free(tete);
        tete = suivant;
    }
}

// la on va lire le fichier csv et remplir notre tableau
unsigned long charger_annees(char* chemin, StatAnnee tab[]) { // le chemin cest le dossier a etudier
    LecteurCsv lecteur; // lecture de notre csv
    LigneCsv ligne; // la ligne est decoupe en case
    unsigned long hors_periode = 0; // les lignes dans lannee nest pas entre 2005 et 2024
    unsigned long gravite_invalide = 0; // lignes avec une gravité hors de 1..4
    unsigned long nb_lignes = 0; // ligne lu avec succes
    NoeudId* ids_par_annee[NB_ANNEES]; // une liste de collision_id par année (2005 à 2024)

    for (int i = 0; i < NB_ANNEES; i++) {
        ids_par_annee[i] = NULL;
    }

    csv_ouvrir(&lecteur, chemin); // on ouvre notre fichier chemin

    // le csv suivante nous renvoie 1 si la ligne est bien valide 0sinon
    while (csv_suivante(&lecteur, &ligne)) {
        nb_lignes++;

        if (ligne.annee < ANNEE_MIN || ligne.annee > ANNEE_MAX) { // anee hors la periode donnee
            hors_periode++;
            continue;
        }

        // on vérifie que la gravité est bien entre 1 et 4 avant de traiter la ligne
        if (ligne.gravite < 1 || ligne.gravite > 4) {
            gravite_invalide++;
            continue;
        }

        int index = ligne.annee - ANNEE_MIN; // indice dans le tableau de 20 cases (0 à 19)
        StatAnnee* s = &tab[index]; // s pointe sur la case de l'année lue (puisque notre tableau est entre 0 et 20)

        // une ligne = une victime : on compte l'accident si son collision_id n'a pas encore été vu cette année-là
        // (même si les lignes d'un même accident ne se suivent pas dans le CSV)
        if (!id_deja_vu(ids_par_annee[index], ligne.collision_id)) {
            ajouter_id(&ids_par_annee[index], ligne.collision_id);
            s->nb_accidents++; // on a un nouveau accident
        }

        switch (ligne.gravite) {
            case 1: s->nb_indemnes++; break; // 1:cest un indemne
            case 2: s->nb_tues++;     break; // 2:cest un tué
            case 3: s->nb_graves++;   break; // 3:blesse grave
            case 4: s->nb_legers++;   break; // 4:blesse leger
            default: break;                  // gravité inconnue:on ne la compte pas
        }
    }

    // on libère toutes les listes d'identifiants avant de quitter la fonction
    for (int i = 0; i < NB_ANNEES; i++) {
        liberer_ids(ids_par_annee[i]);
    }

    printf("%lu lignes valides,%lu lignes ignorées(mal formées)\n", nb_lignes, lecteur.nb_ignorees); // resumé de la lecture.note:"nb_lignes"inclut les lignes hors période(2005-2024)
    if (gravite_invalide > 0) {
        printf("%lu lignes ignorées(gravité invalide)\n", gravite_invalide);
    }

    csv_fermer(&lecteur);
    return hors_periode;
}

// la on va afficher les statistiques dune annee
void afficher_annee(StatAnnee* s, int annee) { // avec s cest le compteur de cet annee et lannee utilise ici juste pour laffichage
    unsigned int nb_victimes = s->nb_indemnes + s->nb_tues + s->nb_graves + s->nb_legers;

    afficher_titre("YEAR_DATA");
    printf("  Année %d\n\n", annee);
    printf("  Accidents          : %u\n", s->nb_accidents); // pour le u cest a dire un entier unsigned(entier positif)
    printf("  Victimes           : %u\n", nb_victimes);
    printf("    - tués           : %u\n", s->nb_tues);
    printf("    - blessés graves : %u\n", s->nb_graves);
    printf("    - blessés légers : %u\n", s->nb_legers);
    printf("    - indemnes       : %u\n", s->nb_indemnes);
}

// ici on charge le fichier puis laisse l'utilisateur consulter les années
void lancer_year_data(char* chemin) {
    StatAnnee tab[NB_ANNEES]; // notre tableau avec 20 case une pour chaque annee
    int annee; // cest lannee demande par l'utilisateur

    initialiser_stats(tab); // on les remet tous a zero

    // lire le fichier et remplir le tableau
    printf("\nChargement de %s ...\n", chemin); // chemin cest le fichier que lutilisateur a choisi pour tester
    unsigned long hors_periode = charger_annees(chemin, tab);
    if (hors_periode > 0)
        printf("%lu lignes hors de la période %d-%d(ignorées)\n", hors_periode, ANNEE_MIN, ANNEE_MAX);

    do { // boucle pour consulter une annee on refait tans que lutilisateur ne tape pas 0
        printf("\nDe quelle année voulez-vous voir les statistiques?(%d-%d, 0 pour revenir)\n", ANNEE_MIN, ANNEE_MAX); // le point dinterrogation appartient a la question
        annee = lire_entier("> ", 0, ANNEE_MAX); // lit le nombre donne et redemande si il nest pas valide

        if (annee != 0 && annee < ANNEE_MIN)
            printf("Pas de données avant %d.\n", ANNEE_MIN);
        else if (annee != 0)
            afficher_annee(&tab[annee - ANNEE_MIN], annee);
    } while (annee != 0);
}
