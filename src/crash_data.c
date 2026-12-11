#include "crash_data.h"

//complete un id numerique avec des zeros a gauche : "1" -> "00000001"
//un id non numerique ou deja trop long est recopie tel quel est
void normaliser_id_collision(const char* src, char* dest, size_t taille){//src cest l'id dorigine et dest cest le  tableau de sortie et la taille cest le nombre de case de dest
    if (dest == NULL || taille == 0 || src == NULL){
        return;
    }

    size_t longueur = strlen(src);
    int numerique = (longueur > 0);//un id vide n'est pas numérique

    for (size_t indice = 0; indice < longueur; indice++){//on vérifie que tous les caractères sont des chiffres
        if (!isdigit((unsigned char)src[indice])){
            numerique = 0;
            break;
        }
    }

    if (numerique && longueur <= LONGUEUR_ID_COLLISION && taille > LONGUEUR_ID_COLLISION){
        size_t zeros = LONGUEUR_ID_COLLISION - longueur;//nombre de zéros a ajouter devant
        memset(dest, '0', zeros);//on écrit les zéros
        memcpy(dest + zeros, src, longueur); //puis les chiffres de l'id juste 
        dest[LONGUEUR_ID_COLLISION] = '\0';
    }
    else {
        size_t indice = 0;
        while (indice + 1 < taille && src[indice] != '\0'){
            dest[indice] = src[indice];
            indice++;
        }
        dest[indice] = '\0';
    }
}

// verifie qu'une saisie utilisateur est un id valide : 1 a 8 chiffres et ca renvoie 1 si cest valide 0 sinon
int id_saisie_valide(const char* s){
    size_t longueur = strlen(s);
    if (longueur == 0 || longueur > LONGUEUR_ID_COLLISION){
        return 0;
    }
    for (size_t indice = 0; indice < longueur; indice++) {
        if (!isdigit((unsigned char)s[indice])){
            return 0;
        }
    }
    return 1;
}

// construit la cle unique :annee sur 4 chiffres + collision_id sur 8 chiffres(exp: 200500000001)
void fabriquer_cle_crash(char* dest, int taille_dest, int annee, char* id_collision){
    if (dest == NULL || taille_dest <= 0){
        return;
    }

    size_t capacite = (size_t)taille_dest;
     //tableau temporaire pour l'id complété :TAILLE_ID_COLLISION cases avec un minimum de 16
    char id_norm[TAILLE_ID_COLLISION > 16 ? TAILLE_ID_COLLISION : 16];//"? " pour choisir la plus grande des deux valeurs
    normaliser_id_collision(id_collision, id_norm, sizeof(id_norm));

    int annee_calculee = (annee < 0) ? 0 : annee;
    char annee_4[4];
    annee_4[0] = (char)('0' + ((annee_calculee / 1000) % 10));
    annee_4[1] = (char)('0' + ((annee_calculee / 100) % 10));
    annee_4[2] = (char)('0' + ((annee_calculee / 10) % 10));
    annee_4[3] = (char)('0' + (annee_calculee % 10));

    size_t position = 0;
    size_t indice_annee = 0;
    while (indice_annee < 4 && position + 1 < capacite){
        dest[position] = annee_4[indice_annee];
        position++;
        indice_annee++;
    }

    size_t indice_id = 0;
    while (position + 1 < capacite && id_norm[indice_id] != '\0'){
        dest[position] = id_norm[indice_id];
        position++;
        indice_id++;
    }
    dest[position] = '\0';//%04d (année) sur 4 chiffres
}

// cree un maillon victime avec toutes les infos de biblio.h
Victime* creer_victime_crash(int place, int genre, int age, int gravite, int type){
    Victime* v = malloc(sizeof(Victime));
    if (v == NULL) {
        erreur_fatale("Allocation memoire impossible pour une victime");
    }
    v->place = place;
    v->genre = genre;
    v->age = age;
    v->gravite = gravite;
    v->type = type;
    v->suivant = NULL;
    return v;
}

// ajoute une victime en fin de liste pour conserver l'ordre du fichier
void ajouter_victime_crash(Victime** tete, Victime* nouvelle){//tete est un pointeur sur le pointeur de tête : si la liste est vide la fonction doit pouvoir modifier la tête elle-meme.
    if (*tete == NULL){
        *tete = nouvelle;// liste vide la nouvelle victime devient la première
        return;
    }
    Victime* courant = *tete;
    while (courant->suivant != NULL){
        courant = courant->suivant;//on avance jusqu'au dernier maillon
    }
    courant->suivant = nouvelle;
}

// cherche un vehicule par son identifiant dans l'accident ou le cree s'il n'existe pas encore et la renvoie
Vehicule* trouver_ou_creer_vehicule_crash(Vehicule** tete, char* vehicule_id, int purpose){
    Vehicule* precedent = NULL;
    Vehicule* courant = *tete;

    while (courant != NULL){
        if (strcmp(courant->vehicule_id, vehicule_id) == 0){
            return courant;//vehicule deja connu donc on le renvoie
        }
        precedent = courant;
        courant = courant->suivant;
    }
   //sinon on la cree
    Vehicule* nouveau = malloc(sizeof(Vehicule));
    if (nouveau == NULL){
        erreur_fatale("Allocation memoire impossible pour un vehicule");
    }

    size_t capacite = sizeof(nouveau->vehicule_id);
    size_t indice = 0;
    if (vehicule_id != NULL && capacite > 0){
        while (indice + 1 < capacite && vehicule_id[indice] != '\0'){
            nouveau->vehicule_id[indice] = vehicule_id[indice];
            indice++;
        }
        nouveau->vehicule_id[indice] = '\0';
    }

    nouveau->purpose = purpose;
    nouveau->pVictime = NULL;
    nouveau->suivant = NULL;

    if (precedent == NULL){
        *tete = nouveau;
    }
    else {
        precedent->suivant = nouveau;
    }
    return nouveau;
}

// recherche un accident dans l'AVL a partir de l'annee et du collision_id
pAccident rechercher_accident_crash(pAccident racine, int annee, char* id_collision){
    char cle[TAILLE_CLE_CRASH];
    fabriquer_cle_crash(cle, sizeof(cle), annee, id_collision);
    return rechercher_AVL(racine, cle);
}

// affiche un accident dont ses vehicules(id + purpose) et pour chacun ses victimes
void afficher_crash(pAccident crash){
    if (crash == NULL) {
        printf("\nAucun accident trouve pour cette recherche.\n");
        return;
    }

    afficher_titre("CRASH_DATA");
    printf("Accident cle : %s\n\n", crash->cle);

    Vehicule* v = crash->pVehicule;
    int num_vehicule = 1;//numero d'ordre d'affichage (1er,2e)
    while (v != NULL){
        printf("Vehicule %d -> ID : %s | purpose : %d\n",
               num_vehicule, v->vehicule_id, v->purpose);

        Victime* vic = v->pVictime;
        int num_victime = 1;
        if (vic == NULL){
            printf("(Aucune victime enregistree pour ce vehicule)\n");
        }
        while (vic != NULL){
            printf("- Victime %d : age = %d | genre = %d | type = %d | place = %d | gravite = %d\n",
                   num_victime, vic->age, vic->genre, vic->type, vic->place, vic->gravite);
            vic = vic->suivant;
            num_victime++;
        }
        printf("\n");

        v = v->suivant;
        num_vehicule++;
    }
}

// charge les lignes du CSV, insere l'accident dans l'AVL si besoin etpuis rattache vehicule et victime et  renvoie le nombre de lignes traitées.
unsigned long charger_crashs(char* chemin, pAccident* racine){
    LecteurCsv lecteur;
    LigneCsv ligne;
    unsigned long nb_lignes = 0;
    char cle[TAILLE_CLE_CRASH];
    int h;//variable utilisée par insertion_AVL pour suivre la hauteur

    csv_ouvrir(&lecteur, chemin);

    while (csv_suivante(&lecteur, &ligne)){
        int age = -1;//age de la victime lors de l'accident (-1) si l'année de naissance est inconnue ou incohérente
        if (ligne.annee_naissance > 0 && ligne.annee >= ligne.annee_naissance){
            age = ligne.annee - ligne.annee_naissance;
        }

        fabriquer_cle_crash(cle, sizeof(cle), ligne.annee, ligne.collision_id);
        h = 0;
        *racine = insertion_AVL(*racine, cle, &h); //si la clé existe déjà dans l'arbre(autre victime du même accident) l'insertion ne change rien

        pAccident acc = rechercher_AVL(*racine, cle);
        if (acc != NULL) {
            Vehicule* v = trouver_ou_creer_vehicule_crash(&acc->pVehicule, ligne.vehicule_id, ligne.trajet);
            Victime* vic = creer_victime_crash(ligne.place, ligne.genre, age, ligne.gravite, ligne.type);
            ajouter_victime_crash(&v->pVictime, vic);
        }

        nb_lignes++;
    }

    printf("%lu lignes traitees, %lu lignes mal formees ignorees\n",nb_lignes, lecteur.nb_ignorees);

    csv_fermer(&lecteur);
    return nb_lignes;
}

// boucle interactive du mode CRASH_DATA
void lancer_crash_data(char* chemin){
    pAccident racine = NULL;//arbre vide au depart
    int annee;
    char saisie[64];

    charger_crashs(chemin, &racine);

    do {
        printf("\nEntrez l'annee de l'accident (%d-%d, 0 pour revenir) :\n", ANNEE_MIN, ANNEE_MAX);
        annee = lire_entier("> ", 0, ANNEE_MAX);

        if (annee == 0) {
            break;
        }

        // annee hors interval:on refuse et on redemande
        if (annee < ANNEE_MIN || annee > ANNEE_MAX){
            printf("Annee invalide : elle doit etre comprise entre %d et %d.\n",
                   ANNEE_MIN, ANNEE_MAX);
            continue;
        }

        printf("Entrez le collision_id de l'accident (1 a %d chiffres, ex: 1 = %0*d) :\n> ",//"%0*d"le '*' prend la largeur dans les arguments suivants (ici 8), et le '0'
               LONGUEUR_ID_COLLISION, LONGUEUR_ID_COLLISION, 1);

        if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
            break; // fin de saisie (Ctrl+D)
        }

        // si la ligne est trop longue on doit vider le reste du buffer
        size_t longueur = strlen(saisie);
        if (longueur > 0 && saisie[longueur - 1] == '\n'){
            saisie[longueur - 1] = '\0';
        }
        else{
            int c;
            while ((c = getchar()) != '\n' && c != EOF){
            }
        }

        if (!id_saisie_valide(saisie)){
            printf("Identifiant invalide : %d chiffres maximum, chiffres uniquement.\n", LONGUEUR_ID_COLLISION);
            continue;
        }

        pAccident trouve = rechercher_accident_crash(racine, annee, saisie);
        afficher_crash(trouve);
    } while (annee != 0);

    liberer_AVL(racine);//on libere tout l'arbre avant de revenir au menu
}
