#define _POSIX_C_SOURCE 200809L// pour getline cest la fonction qui nous permet de lire tout une ligne 
#include "csv.h"
#include "utils.h"
#include <ctype.h>


// Convertit une colonne en entier. Renvoie 0 si ce n'est pas un nombre 
int champ_entier(const char* champ, int* resultat){
    char* fin;
    long valeur = strtol(champ, &fin, 10);//comme atoi mais ici elle le convertit en un long
    if (fin == champ || *fin != '\0')
        return 0;
    *resultat = (int)valeur;//on la force pour que ca soit un int
    return 1;
}


// Pareil mais ici une colonne vide est acceptée et vaut -1 (exp:année de naissance non renseignée) 
 int champ_entier_optionnel(const char* champ, int* resultat){
    if (*champ == '\0') {// colonne vide
        *resultat = -1;
        return 1;
    }
    return champ_entier(champ, resultat);//sinon comme d'habitude
}


// Copie une colonne texte dans destination si elle rentre dans le tableau (sinon on refuse) (taille =nombre de cases du tableau avec'\0'compris)
 int champ_texte(const char* champ, char* destination, size_t taille){
    size_t lg = strlen(champ);
    if (lg == 0 || lg >= taille)//">=" car il faut une case pour le '\0' 
        return 0;
    strcpy(destination, champ);
    return 1;
}


int lire_ligne(char *texte, LigneCsv *res)
{
    char *champs[9];   // champs[0] = début de la colonne 1 jusqu'a champs[8] = debut de la colonne 9
    char *p =texte;   // endroit où on est dans la ligne (on commence au début)
    
    int i;

    for (i = 0;i<9; i++){      // On répète pour chacune des 9 colonnes
        champs[i] = p;             // La colonne i commence ici
        p = strchr(p, ';');        //On cherche le  point virgul qui la termine pouur qu'on met notre '\0'
        if (p == NULL){           // si on trouve pas le point virgul
            break;                 // on arrête de chercher cest a dire quon a terminer la ligne
        }
        *p ='\0'; // On remplace le point virgul par '\0'
        p++;   // On avance d'un cran pour commencer la colonne suivante
    }

    if (i != 8){ // Si on n'a pas trouvé 9 colonnes (la 9e n'a pas de ';' donc i vaut 8 à la sortie du break)
        return 0; // la ligne est mauvaise
    }

    if (!champ_entier(champs[0], &res->annee)){//col 1:année
        return 0;
    } 
    if (!champ_texte(champs[1], res->collision_id, sizeof res->collision_id)){//col2:nombre d'accident
        return 0;
    } 
    if (!champ_texte(champs[2], res->vehicule_id, sizeof res->vehicule_id)){//col 3 : num de véhicule
        return 0;
    } 
    if (!champ_entier(champs[3], &res->place)){//col 4:place
        return 0;
    } 
    if (!champ_entier(champs[4], &res->type)){//col5:type dusager
        return 0;
    } 
    if (!champ_entier(champs[5], &res->gravite)){//col6:gravite
        return 0;
    } 
    if (!champ_entier(champs[6], &res->genre)){//col7:genre
        return 0;
    }
    if (!champ_entier_optionnel(champs[7], &res->annee_naissance)){//col8:
        return 0;
    } 
    if (!champ_entier_optionnel(champs[8], &res->trajet){//col 9:motif du trajet (-1 si vide)
        return 0;
    } 

return 1;
}



//on va ouvrir le fichier et initialisée notre nombre de ligne ainsi que la capacite a 0
void csv_ouvrir(LecteurCsv* lecteur, const char* chemin) {
    lecteur->fichier = fopen(chemin, "r");
    if (lecteur->fichier == NULL)
        erreur_fatale("Impossible d'ouvrir le fichier de données");
    lecteur->buffer = NULL;
    lecteur->capacite = 0;
    lecteur->num_ligne = 0;
    lecteur->nb_ignorees = 0;
}
//apres on retire les '\n' de fin de ligne et le '\r' qui est souvent présent dans des fichiers crées sur windows(on traite tous les cas pour que le code soit bien robuste)
 void retirer_fin_ligne(char* ligne) {
    size_t lg = strlen(ligne);
    while (lg > 0 && (ligne[lg - 1] == '\n' || ligne[lg - 1] == '\r')) {
        lg--;
        ligne[lg] = '\0'; //c'est dans cette ligne on le remplace avec \0
    }
}

    //appres on va lire ligne parligne jusqua trouver une ligne correcte (sous le format quon voulait avoir) et on va le recuperer
int csv_suivante(LecteurCsv* lecteur, LigneCsv* res) {
    while (getline(&lecteur->buffer, &lecteur->capacite, lecteur->fichier) != -1) {
        lecteur->num_ligne++;
        retirer_fin_ligne(lecteur->buffer);
//avec continue on continu a parcourir le tableau on la mis juste pour la robustesse de notre programme 
        if (lecteur->buffer[0] == '\0')
            continue;                                 
        if (lecteur->num_ligne == 1 && !isdigit((unsigned char)lecteur->buffer[0]))//il faut que notre lecteur soit positive  
            continue;                                  

        if (lire_ligne(lecteur->buffer, res))//on essaie de découper la ligne si ça marche donc on la renvoie
            return 1;
        lecteur->nb_ignorees++;                         
    }
    return 0;                                           
}

//si on a termine de lire notre fichier on va tout simplement le fermer
void csv_fermer(LecteurCsv* lecteur) {
    free(lecteur->buffer);//liberer tout lespace memoire allouer precedemment
    fclose(lecteur->fichier);
}



