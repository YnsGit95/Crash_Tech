#include "menu.h"
#include "utils.h"
#include <dirent.h>//(opendir,readdir:parcourir le contenu d'un dossier) 

void afficher_titre(const char* titre) {//affichage du titre entre deux lignes
    printf("\n==================================================\n");
    printf("   %s\n", titre);
    printf("==================================================\n");
}

// lit une ligne au clavier et enlève le '\n' 
static void lire_ligne(char* buffer, size_t taille){
    if (fgets(buffer, (int)taille, stdin) == NULL)//avec fgets on lit toute la ligne(elle renvoie NULL si la est interrompue)
        erreur_fatale("Entrée clavier interrompue");

    size_t lg = strlen(buffer);//buffer  cest un tableau ou on stock ce qui est tape
    if (lg > 0 && buffer[lg - 1] == '\n') {
        buffer[lg - 1] = '\0';//on remplace la tout derniere case par '\0'
    } else {
        // la saisie était plus longue que le tampon on vide le reste 
        int c;
        while ((c = getchar()) != '\n' && c != EOF);//on vide le buffer
    }
}
//cette fonction demande un entier entre min et max elle le verifie si cest pas correct elle  redemande jusqua avoir un nombre qui marche bien
int lire_entier(const char* invite, int min, int max){//invite cest le texte mis avant la saisie 
    char saisie[64];
    char* fin;//on va verifier la conversion avec cette variable

    while (1) {//1 voulait dire vrai
        printf("%s", invite);//on afficher ce qui est avant la saisie et apres on va lire la saisie
        lire_ligne(saisie, sizeof saisie);

        long valeur = strtol(saisie, &fin, 10);//le fin nous dit ou on doit sarrete dans ce qui est tape(des la premiere lettre on sarrete)
        if (fin != saisie && *fin == '\0' && valeur >= min && valeur <= max)//tout est bon on renvoie le nombre
            return (int)valeur;

        printf("  Saisie invalide, entrez un nombre entre %d et %d.\n", min, max);//sinon un message derreur
    }
}

Mode menu_choisir_mode(){//notre menu principal
    afficher_titre("CRASH TECH - Accidents de la route 2005-2024");
    printf("  1. Statistiques par année        (YEAR_DATA)\n");
    printf("  2. Statistiques par âge          (AGE_DATA)\n");
    printf("  3. Rechercher un accident        (CRASH_DATA)\n");
    printf("  0. Quitter\n");

    switch (lire_entier("> ", 0, 3)){//on va lire lentier saisie(ca doit etre entre 0 et 3
        case 1: return MODE_YEAR;
        case 2: return MODE_AGE;
        case 3: return MODE_CRASH;
        default: return MODE_QUITTER;
    }
}

static int est_un_csv(const char* nom){//on va voir si cest un csv ou pas
    size_t lg = strlen(nom);
    return lg > 4 && strcmp(nom + lg - 4, ".csv") == 0;//le  nom doit avoir plus de 4caractere(car ".csv") avec lg cest le nombre de cractere dans toute la ligne on enlere celui de"csv.c"
}

//affiche les .csv du dossier data/ numérotés à partir de 1 et renvoie leur nombre
 //Si "cible" vaut un numéro elle copie le nom correspondant dans "nom_trouve" 
static int parcourir_csv(int cible, char* nom_trouve, size_t taille){
    DIR* dossier = opendir(DOSSIER_DONNEES);//dossier donnee cest le data 
    if (dossier == NULL)//elle renvoie null si le dossier nexiste pas
        return 0;

    int n = 0;
    struct dirent* entree;//entrer va designer un element du dossier(un fichier ou un sous dosier)
    while ((entree = readdir(dossier))!=NULL){//readdir donne lelement suivant du dossier ou null si yen a plus
        if (!est_un_csv(entree->d_name))//si cest un csv
            continue;//on continue
        n++;
        if (cible == 0)//le cible cest le numero du fichier quon voulait trouve
            printf("  %d. %s\n", n, entree->d_name);
        else if (n == cible)
            snprintf(nom_trouve, taille, "%s", entree->d_name);//elle entree->d_name dans le tableau nom_trouve
    }
    closedir(dossier);//la on ferme le dossier on a terminer
    return n;//cest le nombre de fichier csv quon a
}

//cette fonction elle va nous dire si on peut ouvrir ce fichier ou pas
static int fichier_lisible(const char* chemin){
    FILE* f = fopen(chemin, "r");
    if (f == NULL)
        return 0;
    fclose(f);
    return 1;
}

int menu_choisir_fichier(char* chemin, size_t taille){
    char nom[256];

    printf("\nFichiers trouvés dans %s/ :\n", DOSSIER_DONNEES);
    int nb = parcourir_csv(0, NULL, 0);//on va determiner le nombre de fichier et on va avoir la liberte de choisir quel fichier on voulait tester
    if (nb == 0)//cest a dire on a aucun fichier quon peut parcourir
        printf("  (aucun fichier .csv)\n");
    printf("  %d. Saisir un autre chemin\n", nb + 1);
    printf("  0. Retour\n");

    int choix = lire_entier("> ", 0, nb + 1);//on va lire notre choix
    if (choix == 0)
        return 0;

    if (choix <= nb){//on doit retrouver le nom de fichier trouver et on va copier le choix dans le nom
        parcourir_csv(choix, nom, sizeof nom);
        snprintf(chemin, taille, "%s/%s", DOSSIER_DONNEES, nom);//snprintf écrit dans "chemin" sans jamais dépasser "taille" cases(le choix de snprintf parcequon voulait pas afficher mais on voulait stocker le chemin dans chemin pour quon puisse sen servir apres
    } else{
        printf("Chemin du fichier : ");
        lire_ligne(chemin, taille);//cest lutilisateur qui va ecrire son propre chemin
    }

    if (!fichier_lisible(chemin)){//si on peut pas ouvrir le fichier
        printf("  Impossible d'ouvrir \"%s\".\n", chemin);
        return 0;
    }
    return 1;
}
