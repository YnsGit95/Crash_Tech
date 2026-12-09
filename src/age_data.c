#include "age_data.h"
#include "menu.h"
#include "utils.h"

// ---------- liste chainee ----------

Age* creer_age(int age) {
    Age* nouveau = malloc(sizeof(Age));
    if (nouveau == NULL) {
        erreur_fatale("Allocation mémoire impossible");
    }

    nouveau->age = age;
    for (int g = 0; g < 3; g++) {
        for (int t = 0; t < 3; t++) {
            nouveau->compte[g][t] = 0;
        }
    }
    nouveau->suivant = NULL;
    return nouveau;
}

// la liste reste triee du plus vieux au plus jeune,
// comme ca la pyramide s'affiche dans l'ordre sans rien trier
Age* trouver_ou_creer(Age** tete, int age){
    Age* precedent = NULL;
    Age* courant = *tete;

    while(courant!= NULL && courant->age >age){
        precedent=courant;
        courant=courant->suivant;
    }

    if (courant!= NULL && courant->age ==age){
        return courant;
    }

    // l'age n'existe pas encore : on l'insere entre precedent et courant
    Age* nouveau = creer_age(age);
    nouveau->suivant = courant;
   // insertion en tête de liste (liste vide ou âge le plus grand)
    if (precedent ==NULL){
        *tete =nouveau;
    } else {
        precedent->suivant =nouveau;
    }
    return nouveau;
}

void liberer_ages(Age* tete){
    while (tete != NULL){
        Age* suivant = tete->suivant; //on le recuperer avant le free
        free(tete);
        tete =suivant;
    }
}


// ---------- lecture du fichier ----------
//on va Lire tout le CSV et remplit la liste chaînée *tete et retourne le nombre de victimes réellement comptées
long charger_ages(char* chemin, Age** tete) {
    LecteurCsv lecteur;
    LigneCsv ligne;
    long comptees = 0;//victimes ajoutées à la pyramide
    long ignorees = 0;//lignes bien formées mais inutilisables ici

    csv_ouvrir(&lecteur, chemin);

    while (csv_suivante(&lecteur, &ligne)){
        int age = ligne.annee - ligne.annee_naissance;

        // sans age ou sans type, la victime ne peut pas aller dans la pyramide
        int valide = 1;
        if (ligne.annee < ANNEE_MIN || ligne.annee > ANNEE_MAX) valide = 0;
        if (ligne.annee_naissance <= 0) valide = 0;
        if (age < 0 || age > AGE_MAX) valide = 0;
        if (ligne.type < 1 || ligne.type > 3) valide = 0;

        if (valide == 0) {
            ignorees++;
        } else {
            int g;
            if (ligne.genre == 1) {
                g = G_HOMME;
            } else if (ligne.genre == 2) {
                g = G_FEMME;
            } else {
                g = G_AUTRE;
            }

            int t=ligne.type - 1;//le fichier commence a 1,le tableau a 0

            Age* a =trouver_ou_creer(tete, age);
            a->compte[g][t]++;
            comptees++;
        }
    }
//le bilan de chargement:
    printf("%ld victimes comptées, %ld ignorées (pas d'âge ou de type utilisable)\n",
           comptees, ignorees);
    printf("  %lu lignes du fichier mal formées\n", lecteur.nb_ignorees);
    csv_fermer(&lecteur);
    return comptees;
}


// ---------- calculs ----------

// additionne les cases du tableau qui passent les deux filtres
long compter(Age* a, int genre, int type){
    long total = 0;

    for (int g = 0; g < 3; g++) {
        for (int t = 0; t < 3; t++) {
            int bon_genre = (genre == TOUS || genre == g);//genre ou type valant TOUS= pas de filtre sur cet axe
            int bon_type = (type == TOUS || type == t);
            if (bon_genre && bon_type) {
                total = total + a->compte[g][t];
            }
        }
    }
    return total;
}

// une colonne disparait si le filtre de son propre axe l'exclut(nest pasa valide)
int colonne_active(Vue vue, int c, int filtre_genre, int filtre_type) {
    int filtre;
    if (vue == VUE_GENRE){
        filtre =filtre_genre;
    } else{
        filtre =filtre_type;
    }
    return (filtre == TOUS || filtre == c);
}

// le contenu d'une colonne tient compte du filtre de l'autre axe
long valeur_colonne(Age* a, Vue vue, int c, int filtre_genre, int filtre_type) {
    if (vue ==VUE_GENRE){// colonne=un type donc on filtre sur le genre
        return compter(a, c,filtre_type);
    } else{//sinon on filtre selon le type
        return compter(a,filtre_genre,c);
    }
}


// ---------- affichage ----------

void repeter(char c, int n){
    for (int i = 0; i < n; i++) {
        printf("%c", c);
    }
}
//Convertit une valeur en longueur de barre (0 à LARGEUR_BARRE) par règle de trois par rapport à la valeur maximale
// la plus grande valeur du tableau prend toute la largeur
int longueur_barre(long valeur, long maxi){//on a choisi long pour eviter tout depassement de nombre
    if (maxi == 0) {
        return 0;
    }
    long n = (valeur * (long)LARGEUR_BARRE)/maxi;
    if (n == 0 && valeur > 0) {
        n = 1;//sinon les toutes petites valeurs disparaissent
    }
    return (int)n;//on la force pour quelle soit un int
}

// barre collée au centre(vers la gauche):espaces puis '#'
void barre_vers_gauche(int n){
    repeter(' ', LARGEUR_BARRE - n);
    repeter('#', n);
}

// barre collée au centre(vers la droite):'#' puis espaces
void barre_vers_droite(int n) {
    repeter('#', n);
    repeter(' ', LARGEUR_BARRE - n);
}

void texte_a_gauche(char* texte, int largeur) {
    printf("%s", texte);
    int reste = largeur - (int)strlen(texte);
    if (reste > 0) {
        repeter(' ', reste);
    }
}

void texte_a_droite(char* texte, int largeur) {
    int reste = largeur - (int)strlen(texte);
    if (reste > 0) {
        repeter(' ', reste);
    }
    printf("%s", texte);
}

void afficher_filtres(int filtre_genre, int filtre_type) {
    char* genres[3] = { "hommes", "femmes", "autre" };
    char* types[3] = { "conducteurs", "passagers", "piétons" };

    printf("genre = ");
    if (filtre_genre == TOUS) {
        printf("tous");
    } else {
        printf("%s", genres[filtre_genre]);
    }

    printf(", type = ");
    if (filtre_type == TOUS) {
        printf("tous");
    } else {
        printf("%s", types[filtre_type]);
    }
    printf("\n");
}


void afficher_pyramide(Age* tete, Vue vue, int filtre_genre, int filtre_type) {
    long totaux[3] = { 0, 0, 0 };
    long total = 0;
    long maxi = 0;
    
    char* noms_genre[3] = { "HOMMES", "FEMMES", "AUTRE" };
    char* noms_type[3]  = { "CONDUCTEURS", "PASSAGERS", "PIETONS" };
    
    char** noms;
    if (vue == VUE_GENRE) {
        noms = NOMS_GENRE;
    } else {
        noms = NOMS_TYPE;
    }

    // premier passage : il faut le total pour les pourcentages
    // et la plus grande valeur pour l'echelle des barres
    Age* a = tete;
    while (a != NULL) {
        for (int c = 0; c < 3; c++) {
            if (colonne_active(vue, c, filtre_genre, filtre_type)) {
                long v = valeur_colonne(a, vue, c, filtre_genre, filtre_type);
                totaux[c] = totaux[c] + v;
                if (v > maxi) {
                    maxi = v;
                }
            }
        }
        a = a->suivant;
    }
    total = totaux[0] + totaux[1] + totaux[2];

    if (total == 0) {
        printf("\n  Aucune victime pour ces filtres.\n");
        return;
    }

    // les hommes a gauche de l'age donnent la forme de pyramide
    int hommes_a_gauche = 0;
    if (vue == VUE_GENRE && colonne_active(vue, G_HOMME, filtre_genre, filtre_type)) {
        hommes_a_gauche = 1;
    }

    // si les hommes sont deja a gauche, la partie droite commence aux femmes
    int debut = 0;
    if (hommes_a_gauche) {
        debut = 1;
    }

    if (vue == VUE_GENRE) {
        afficher_titre("Pyramide des âges par genre");
    } else {
        afficher_titre("Pyramide des âges par type");
    }
    printf("  Filtres : ");
    afficher_filtres(filtre_genre, filtre_type);
    printf("\n");

    // largeur d'une colonne de barre + pourcentage (" 12.34%" = 7 chars + 1 espace)
    int largeur_colonne = LARGEUR_BARRE + 8;
    int largeur_tableau;

    printf("  ");
    if (hommes_a_gauche) {
        texte_a_droite(noms[G_HOMME], largeur_colonne + 1);
        printf(" | AGE ");
        largeur_tableau = (largeur_colonne + 1) + 7;
    } else {
        printf("AGE ");
        largeur_tableau = 4;
    }
    for (int c = debut; c < 3; c++) {
        if (colonne_active(vue, c, filtre_genre, filtre_type)) {
            printf("| ");
            texte_a_gauche(noms[c], largeur_colonne);
            printf(" ");
            largeur_tableau = largeur_tableau + largeur_colonne + 3;
        }
    }
    printf("\n  ");
    repeter('-', largeur_tableau);
    printf("\n");

    // second passage : une ligne par age
    a = tete;
    while (a != NULL) {
        long somme = 0;
        for (int c = 0; c < 3; c++) {
            if (colonne_active(vue, c, filtre_genre, filtre_type)) {
                somme = somme + valeur_colonne(a, vue, c, filtre_genre, filtre_type);
            }
        }

        // on saute les ages ou personne ne correspond aux filtres
        if (somme > 0) {
            if (hommes_a_gauche) {
                long h = valeur_colonne(a, vue, G_HOMME, filtre_genre, filtre_type);
                printf("  %6.2f%% ", 100.0 * h / total);
                barre_vers_gauche(longueur_barre(h, maxi));
                printf(" | %3d ", a->age);
            } else {
                printf("  %3d ", a->age);
            }

            for (int c = debut; c < 3; c++) {
                if (colonne_active(vue, c, filtre_genre, filtre_type)) {
                    long v = valeur_colonne(a, vue, c, filtre_genre, filtre_type);
                    printf("| ");
                    barre_vers_droite(longueur_barre(v, maxi));
                    printf(" %6.2f%% ", 100.0 * v / total);
                }
            }
            printf("\n");
        }

        a = a->suivant;
    }

    printf("  ");
    repeter('-', largeur_tableau);
    printf("\n  Total : %ld victimes  ", total);
    for (int c = 0; c < 3; c++) {
        if (colonne_active(vue, c, filtre_genre, filtre_type)) {
            printf("  %s %.2f%%", noms[c], 100.0 * totaux[c] / total);
        }
    }
    printf("\n");
}


// ---------- menu ----------

void lancer_age_data(char* chemin) {
    Age* tete = NULL;
    int filtre_genre = TOUS;
    int filtre_type = TOUS;
    int choix;

    printf("\nChargement de %s ...\n", chemin);
    if (charger_ages(chemin, &tete) == 0) {
        printf("  Aucune victime avec un âge utilisable.\n");
        return;
    }

    do {
        printf("\n----- AGE_DATA -----\n");
        printf("Filtres actuels : ");
        afficher_filtres(filtre_genre, filtre_type);
        printf("  1. Statistiques par type de personne (conducteur / passager / piéton)\n");
        printf("  2. Statistiques par genre (homme / femme / autre)\n");
        printf("  3. Filtrer sur un genre\n");
        printf("  4. Filtrer sur un type de personne\n");
        printf("  5. Enlever les filtres\n");
        printf("  0. Retour\n");
        choix = lire_entier("> ", 0, 5);

        // dans les sous-menus, 0 veut dire "tous" : le -1 donne TOUS,
        // et les autres choix tombent directement sur les bons indices
        if (choix == 1) {
            afficher_pyramide(tete, VUE_TYPE, filtre_genre, filtre_type);
        }
        else if (choix == 2) {
            afficher_pyramide(tete, VUE_GENRE, filtre_genre, filtre_type);
        }
        else if (choix == 3) {
            printf("Genre : 0. Tous  1. Hommes  2. Femmes  3. Autre\n");
            filtre_genre = lire_entier("> ", 0, 3) - 1;
        }
        else if (choix == 4) {
            printf("Type : 0. Tous  1. Conducteurs  2. Passagers  3. Piétons\n");
            filtre_type = lire_entier("> ", 0, 3) - 1;
        }
        else if (choix == 5) {
            filtre_genre = TOUS;
            filtre_type = TOUS;
        }
    } while (choix != 0);

    liberer_ages(tete);
}
