#include "age_data.h"
#include "menu.h"
#include "utils.h"

// ---------- liste chainee ----------

Age* creer_age(int age){//on va crée un chaînon pour cet age avec tous les compteurs a 0
    Age* nouveau = malloc(sizeof(Age));
    if (nouveau == NULL){
        erreur_fatale("Allocation mémoire impossible");
    }

    nouveau->age = age;
    for (int g = 0; g < 3; g++){
        for (int t = 0; t < 3; t++){
            nouveau->compte[g][t] = 0;
        }
    }
    nouveau->suivant = NULL;
    return nouveau;
}

// la liste reste triee du plus vieux au plus jeune
// et comme ca la pyramide s'affiche dans l'ordre sans rien trier
Age* trouver_ou_creer(Age** tete, int age){
    Age* precedent = NULL;//precedent cest le chainon avant courant(null si on est en tete)
    Age* courant = *tete;

    while(courant!= NULL && courant->age >age){//on avance tant que l'age rencontre cest pas celui quon cherche
        precedent=courant;
        courant=courant->suivant;
    }

    if (courant!= NULL && courant->age ==age){//on a trouve l'age cherché
        return courant;//on renvoie ce chainon
    }

    //l'age n'existe pas encore:on l'insere entre precedent et courant
    Age* nouveau = creer_age(age);
    nouveau->suivant = courant;
   //insertion en tête de liste(liste vide ou âge le plus grand)
    if (precedent ==NULL){
        *tete =nouveau;
    } else {
        precedent->suivant =nouveau;
    }
    return nouveau;
}
//apres on libere toute la liste
void liberer_ages(Age* tete){
    while (tete != NULL){
        Age* suivant = tete->suivant; //on le recupere avant le free
        free(tete);
        tete =suivant;
    }
}


// ---------- lecture du fichier ----------
//on va Lire tout le CSV et remplit la liste chaînée *tete et retourne le nombre de victimes réellement comptées
long charger_ages(char* chemin, Age** tete){
    LecteurCsv lecteur;
    LigneCsv ligne;
    long comptees = 0;//victimes ajoutées a la pyramide
    long ignorees = 0;//lignes bien formées mais inutilisables ici

    csv_ouvrir(&lecteur, chemin);

    while (csv_suivante(&lecteur, &ligne)){
        int age = ligne.annee - ligne.annee_naissance;//l'age au moment de l'accident

        //sans age ou sans type la victime ne peut pas aller dans la pyramide
        int valide = 1;
        if (ligne.annee < ANNEE_MIN || ligne.annee > ANNEE_MAX) valide = 0;
        if (ligne.annee_naissance <= 0) valide = 0;//annee de naissance non renseignee
        if (age < 0 || age > AGE_MAX) valide = 0;//l'age est incoherent
        if (ligne.type < 1 || ligne.type > 3) valide = 0;

        if (valide == 0){
            ignorees++;
        } else{
            int g;
            if (ligne.genre == 1){
                g = G_HOMME;
            } else if (ligne.genre == 2){
                g = G_FEMME;
            } else {
                g = G_AUTRE;
            }

            int t=ligne.type - 1;//le fichier commence a 1 et le tableau a 0

            Age* a =trouver_ou_creer(tete, age);//le chainon de cet age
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

    for (int g = 0; g < 3; g++){
        for (int t = 0; t < 3; t++){
            int bon_genre = (genre == TOUS || genre == g);//genre ou type valant TOUS= pas de filtre sur cet axe
            int bon_type = (type == TOUS || type == t);
            if (bon_genre && bon_type){
                total = total + a->compte[g][t];
            }
        }
    }
    return total;
}

// une colonne disparait si le filtre de son propre axe l'exclut(nest pas valide)(par exemple on a choisit les femmes donc tous les autres genres disparaissent)
int colonne_active(Vue vue, int c, int filtre_genre, int filtre_type){
    int filtre;
    if (vue == VUE_GENRE){
        filtre =filtre_genre;
    } else{
        filtre =filtre_type;
    }
    return (filtre == TOUS || filtre == c);
}

// le contenu d'une colonne tient compte du filtre de l'autre axe
long valeur_colonne(Age* a, Vue vue, int c, int filtre_genre, int filtre_type){
    if (vue ==VUE_GENRE){// colonne=un type donc on filtre sur le genre
        return compter(a, c,filtre_type);
    } else{//sinon on filtre selon le type
        return compter(a,filtre_genre,c);
    }
}


// ---------- affichage ----------

void repeter(char c, int n){//on affiche n fois le caractere c(pour laffichage du pyramide)
    for (int i = 0; i < n; i++){
        printf("%c", c);
    }
}
//Convertit une valeur en longueur de barre (0 à LARGEUR_BARRE) par règle de trois par rapport à la valeur maximale
// la plus grande valeur du tableau prend toute la largeur
int longueur_barre(long valeur, long maxi){//on a choisi long pour eviter tout depassement de nombre
    if (maxi == 0){
        return 0;// pour eviter la devision par 0
    }
    long n = (valeur * (long)LARGEUR_BARRE)/maxi;//cette formule transforme le nb de victime  en largeur de notre barre
    if (n == 0 && valeur > 0) {
        n = 1;//sinon les toutes petites valeurs disparaissent
    }
    return (int)n;//on la force pour quelle soit un int
}

// barre collée au centre(vers la gauche):espaces puis '#'
void barre_vers_gauche(int n){
    repeter(' ', LARGEUR_BARRE - n);//les espaces qu'on va les faire
    repeter('#', n);//et apres on termine avec les hashtags
}//on fait les espaces afin d'avoir 20 cases

// barre collée au centre(vers la droite):'#' puis espaces
void barre_vers_droite(int n){  //ici cest linverse de la precedente
    repeter('#', n);
    repeter(' ', LARGEUR_BARRE - n);
}

void texte_a_gauche(char* texte, int largeur){  //tout a fait pareils que barre vers gauche mais dans notre cas on affiche un texte
    printf("%s", texte);
    int reste = largeur - (int)strlen(texte);  //nombre d'espace a rajouter
    if (reste > 0){
        repeter(' ', reste);
    }
}

void texte_a_droite(char* texte, int largeur){  //tout a fait pareils que barre vers droite mais dans notre cas on affiche un texte
    int reste = largeur - (int)strlen(texte);  //nombre d'espace a rajouter
    if (reste > 0){
        repeter(' ', reste);
    }
    printf("%s", texte);
}

void afficher_filtres(int filtre_genre, int filtre_type){  //on affiche les filtres actuellement applique 
    char* genres[3] = { "hommes", "femmes", "autre" };
    char* types[3] = { "conducteurs", "passagers", "piétons" };

    printf("genre = ");
    if (filtre_genre == TOUS) {
        printf("tous");
    } else {
        printf("%s", genres[filtre_genre]);   //le filtre cest un indice de case on le fait pour trouver le nom de ce filtre sur le genre
    }

    printf(", type = ");
    if (filtre_type == TOUS){
        printf("tous");
    } else {
        printf("%s", types[filtre_type]);   //pareils filtre type  cest un indice de case on le fait pour tourver le nom de filtre sur le type
    }
    printf("\n");
}

//affichage de la pyramide  selon les filtres choisit
//Une ligne par age les colonnes dépendent de la vue soit:
//   - VUE_GENRE : hommes | femmes | autre
//   - VUE_TYPE  : conducteurs | passagers | piétons
//ou bien le filtre sur le genre ou on trouve les hommes placé a gauche de l'age(comme ca on forme une sorte de pyramide)
void afficher_pyramide(Age* tete, Vue vue, int filtre_genre, int filtre_type){
    long totaux[3] = { 0, 0, 0 };//total  de chaque colonne(tous ages confondus)
    long total = 0;  //le total de colonne affichée
    long maxi = 0;  //plus grande valeur d'une case
    
    char* noms_genre[3] = { "HOMMES", "FEMMES", "AUTRE" };
    char* noms_type[3]  = { "CONDUCTEURS", "PASSAGERS", "PIETONS" };
    
    char** noms;  //les noms de colonnes a utiliser selon la vue(vue de genre ou de type)
    if (vue == VUE_GENRE){
        noms = noms_genre;
    } else {
        noms = noms_type;
    }

    // premier passage il faut avoir le total pour pouvoire calculer les pourcentages(valeur/total)
    Age* a = tete;  //a cest le chainon de l'age en cours et ce'est le plus agée
    while (a != NULL){  //un tour de boucle cest un age 
        for (int c = 0; c < 3; c++){  //on regarde les 3colonnes de cet age
            if (colonne_active(vue, c, filtre_genre, filtre_type)){  //on ignore les autres colonnes qui ont ete filtré(sans les compter)
                long v = valeur_colonne(a, vue, c, filtre_genre, filtre_type);   //v cest le nobmre de victime de cet age avec les filtres appliquées
                totaux[c] = totaux[c] + v;  //on l'ajoute au total de la colonne
                if (v > maxi){   //on retient la plus grande valeur
                    maxi = v;
                }
            }
        }
        a = a->suivant;    //l'age suivant c'est plus jeunne que le precedent
    }
    total = totaux[0] + totaux[1] + totaux[2];    //la somme des trois colonnes

    if (total == 0){   //si les filtres ne laissent aucun victime on sarrete ici(on peut pas diviser par 0 apres dans le calcul des pourceentages)
        printf("\n  Aucune victime pour ces filtres.\n");
        return;
    }

       //les hommes a gauche de l'age donnent une sorte forme de pyramide(cest comme ca notre affichage: "HOMMES | AGE | FEMMES | AUTRE"
    int hommes_a_gauche = 0;
    if (vue == VUE_GENRE && colonne_active(vue, G_HOMME, filtre_genre, filtre_type)){
        hommes_a_gauche = 1;
    }

    //si les hommes sont deja a gauche donc la partie droite commence aux femmes sinon la partie femme commence en premiere a gauche(a la colonne 0)
    int debut = 0;
    if (hommes_a_gauche){
        debut = 1;
    }
    //titre du pyramide avec les filtress appliquées
    if (vue == VUE_GENRE){
        afficher_titre("Pyramide des âges par genre");
    } else {
        afficher_titre("Pyramide des âges par type");
    }
    printf("  Filtres : ");
    afficher_filtres(filtre_genre, filtre_type);
    printf("\n");

    // largeur d'une colonne de barre + pourcentage (" 12.34%" = 7 chars + 1 espace)
    int largeur_colonne = LARGEUR_BARRE + 8;   //20 en total
    int largeur_tableau;

    printf("  ");
    if (hommes_a_gauche){   //le nom des hommes est aligné à droite pour finir juste avant la colonne de l'age
        texte_a_droite(noms[G_HOMME], largeur_colonne + 1);
        printf(" | AGE ");
        largeur_tableau = (largeur_colonne + 1) + 7;  //ces la zone des hommes + " | AGE "(7 caracteres)
    } else{
        printf("AGE ");
        largeur_tableau = 4;   //"AGE " (4caracteres)
    }
    for (int c = debut; c < 3; c++){    //la colonne a droite de l'age le nom est aligne a gauche juste apres la barre(et on saute biensur les colonnes masquees par un filtre)
        if (colonne_active(vue, c, filtre_genre, filtre_type)){
            printf("| ");
            texte_a_gauche(noms[c], largeur_colonne);
            printf(" ");
            largeur_tableau = largeur_tableau + largeur_colonne + 3;    //chaque colonne ajoutée allonge le tableau et devient (sa largeur + "| " (2) + l'espace final (1))
        }
    }
    printf("\n  ");
    repeter('-', largeur_tableau);
    printf("\n");

    // second passage :une ligne par age
    a = tete;
    while (a != NULL) {
        long somme = 0;//somme cest nombre de victimes de cet âge dans les colonnes affichées
        for (int c = 0; c < 3; c++){
            if (colonne_active(vue, c, filtre_genre, filtre_type)){
                somme = somme + valeur_colonne(a, vue, c, filtre_genre, filtre_type);
            }
        }

        //si personne ne correspond aux filtres pour cet age on ne l'affiche pas du tout
        if (somme > 0){
            if (hommes_a_gauche){    //partie a GAUCHE de l'age:"pourcentage"," barre des hommes","puis l'âge"
                long h = valeur_colonne(a, vue, G_HOMME, filtre_genre, filtre_type);   //nombre d'hommes de cet age
                printf("  %6.2f%% ", 100.0 * h / total);//%6.2f :nombre réel sur 6 caractères avec 2 décimales et %% : affiche le signe
                barre_vers_gauche(longueur_barre(h, maxi));//barre_vers_gauche colle la barre a la colonne de l'age
                printf(" | %3d ", a->age);//%3d:l'age sur 3 caractères pour aligner les les lignes 
            } else{
                printf("  %3d ", a->age);//pas de colonne a gauche:on affiche seulement 
            }

            for (int c = debut; c < 3; c++){//partie a droite de l'age
                if (colonne_active(vue, c, filtre_genre, filtre_type)){
                    long v = valeur_colonne(a, vue, c, filtre_genre, filtre_type);//victimes de cette colonne pour cet age
                    printf("| ");
                    barre_vers_droite(longueur_barre(v, maxi));//barre collee a la colonne de l'age cote droit
                    printf(" %6.2f%% ", 100.0 * v / total);
                }
            }
            printf("\n");//fin de la ligne de cet age
        }

        a = a->suivant;//age suivant
    }

    printf("  ");
    repeter('-', largeur_tableau);
    printf("\n  Total : %ld victimes  ", total);
    for (int c = 0; c < 3; c++) {
        if (colonne_active(vue, c, filtre_genre, filtre_type)) {//part de la colonne cest total de la colonne / total général(pour calculer par exemple la pourcentage des hommes)
            printf("  %s %.2f%%", noms[c], 100.0 * totaux[c] / total);
        }
    }
    printf("\n");
}


// ---------- menu ----------
//mode age data:charge le fichier puis affiche un menu en boucle jusqu'a ce que l'utilisateur tape 0 les filtres sont gardés en mémoire d'un tour de boucle a l'autre
void lancer_age_data(char* chemin){
    Age* tete = NULL;//liste des ages vide au depart le chargement le remplit
    int filtre_genre = TOUS;//aucun filtre au depart
    int filtre_type = TOUS;
    int choix;

    printf("\nChargement de %s ...\n", chemin);
    if (charger_ages(chemin, &tete) == 0){//charger_ages renvoie le nombre de victimes comptées 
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
        choix = lire_entier("> ", 0, 5);//redemande tant que la valeur donne nest pas entre 0 et 5

        // dans les sous-menus, 0 veut dire "tous" : le -1 donne TOUS,
        // et les autres choix tombent directement sur les bons indices
        if (choix == 1){//colonnes =conducteurs / passagers / piétons
            afficher_pyramide(tete, VUE_TYPE, filtre_genre, filtre_type);
        }
        else if (choix == 2){//colonnes=hommes / femmes / autre
            afficher_pyramide(tete, VUE_GENRE, filtre_genre, filtre_type);
        }
        else if (choix == 3){
            printf("Genre : 0. Tous  1. Hommes  2. Femmes  3. Autre\n");
            filtre_genre = lire_entier("> ", 0, 3) - 1;//on mémorise le filtre sans rien afficher
        }
        else if (choix == 4){
            printf("Type : 0. Tous  1. Conducteurs  2. Passagers  3. Piétons\n");
            filtre_type = lire_entier("> ", 0, 3) - 1;
        }
        else if (choix == 5){//on remet les deux filtres à "tous"
            filtre_genre = TOUS;
            filtre_type = TOUS;
        }
    } while (choix != 0);

    liberer_ages(tete);//on libere la liste avant de revenir au menu principal
}
