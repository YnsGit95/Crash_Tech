#include "utils.h"
#include "menu.h" 
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"

// Les modes sont branchés ici au fur et à mesure
void lancer_mode(Mode mode, char* chemin){//moode cest le mode demande et chemin cest la data
    switch (mode) {//on a nos trois modes
        case MODE_YEAR:
            lancer_year_data(chemin);
            break;
        case MODE_AGE:
            lancer_age_data(chemin);
            break;
        case MODE_CRASH:
            lancer_crash_data(chemin);
            break;
        default:
            printf("\n  Mode %s sur le fichier %s : pas encore disponible.\n", nom_mode(mode), chemin);
            break;
    }
}

int main(int argc, char* argv[]) {
    //./crashTech YEAR_DATA data.csv : lancement direct avec la commande
    
    //crashTech:sans argument,on affiche un menu interactif(parce que oui on a trouve ca plus cool) 
    //cest quoi argc et argv? on va faire un exemple simple:Exemple : //crashTech YEAR_DATA data.csv
 //     argc    = 3
 //     argv[0] = "./crashTech"
   //   argv[1] = "YEAR_DATA"
     // argv[2] = "data.csv"
    if(argc== 3){
        Mode mode=texte_vers_mode(argv[1]);//on a le preùier mode year data
        if(mode==MODE_INVALIDE)//si le mode nexiste pas
            erreur_fatale("Mode inconnu. Modes possibles : YEAR_DATA, AGE_DATA, CRASH_DATA");
        lancer_mode(mode, argv[2]);
        return EXIT_SUCCESS;//0 si tout a bien marche
    }

 //cas2: si on lance sans argument 
    if (argc==1){
        char chemin[512];
        Mode mode;
        while((mode = menu_choisir_mode()) != MODE_QUITTER){//Tant que l'utilisateur ne choisit pas "Quitter", on recommence :
         //   1/ menu_choisir_mode():quel traitement ?
           // 2/ menu_choisir_fichier():quel fichier ? (renvoie 0 si annulé ou illisible)
           //3/ lancer_mode()  : on exécute le traitement
        
            if(menu_choisir_fichier(chemin, sizeof chemin))
                lancer_mode(mode, chemin);
        }
        printf("Au revoir !\n");
        return EXIT_SUCCESS;
    }

    fprintf(stderr, "Usage : %s (menu)\n", argv[0]);//stderr:separer les messages nnormaux des messages erreurs
    fprintf(stderr, "%s MODE fichier.csv (MODE = YEAR_DATA, AGE_DATA ou CRASH_DATA)\n", argv[0]);
    return EXIT_FAILURE;
}
