#include "avl.h"

int max2(int a, int b){
    return a > b ? a : b;//? pour dire si cest vrai en prend a sinon b
}

int min2(int a, int b){
    return a < b ? a : b;//? pour dire si cest vrai en prend a sinon b
}

int max3(int a, int b, int c){
    return max2(a, max2(b, c));//pour avoir le max entre 3 entiers
}

int min3(int a, int b, int c){
    return min2(a, min2(b, c));//le minimum entre 3 entiers
}

// Libère la liste chaînée des victimes d'un véhicule
void liberer_victimes(Victime *v){
    while (v != NULL){
        Victime *s = v->suivant;//on recupe ce qui est suivant avant de liberer
        free(v);
        v = s;
    }
}

// Libère chaque véhicule ainsi que ses victimes
void liberer_vehicules(Vehicule *v){
    while (v != NULL){
        Vehicule *s = v->suivant;
        liberer_victimes(v->pVictime);//d'abord les victimes de ce vehicule
        free(v);//puis le vehicule lui meme
        v = s;
    }
}

// Libère un nœud accident et tout ce qu'il contient par contre les fils droits et gauches ne sonts pas liberes ce sont dautres accidents de larbre
void liberer_noeud(pAccident a){
    liberer_vehicules(a->pVehicule);
    free(a);
}

// Alloue et initialise un nouveau nœud AVL
pAccident creer_Arbre(char* cle){
    pAccident n = malloc(sizeof(Accident));
    if (n == NULL){
        printf("erreur malloc");
        exit(EXIT_FAILURE);
    }
    strncpy(n->cle, cle, sizeof(n->cle) - 1);//copie 12 caractères (la clé en a 12 + '\0')
    n->cle[sizeof(n->cle) - 1] = '\0'; // garantit la fin de chaîne
    n->pVehicule = NULL;
    n->equilibre = 0;
    n->fg = NULL;
    n->fd = NULL;
    return n;
}

pAccident ajouter_Fils_Gauche(pAccident a, char* cle){//crée un nœud et l'accroche comme fils gauche de a et renvoie ce nouveau fils.
    a->fg = creer_Arbre(cle);
    return a->fg;
}
//crée un nœud et l'accroche comme fils droit de a et renvoie ce nouveau fils.
pAccident ajouter_Fils_Droit(pAccident a, char* cle){
    a->fd = creer_Arbre(cle);
    return a->fd;
}

// Rotation simple à gauche + mise à jour des facteurs d'équilibre(hauteur_droit - hauteur_gauche(dapres le td))
pAccident Rotation_Gauche(pAccident a){
    pAccident pivot = a->fd;
    a->fd = pivot->fg;
    pivot->fg = a;

    int eqa = a->equilibre, eqp = pivot->equilibre;
    a->equilibre = eqa - 1 - max2(eqp, 0);
    pivot->equilibre = min3(eqa - 2, eqa + eqp - 2, eqp - 1);
    return pivot;//avec pivot la nouvelle racine de cet arbre
}

// Rotation simple à droite + mise à jour des facteurs d'équilibre
pAccident Rotation_Droite(pAccident a){
    pAccident pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;

    int eqa = a->equilibre, eqp = pivot->equilibre;
    a->equilibre = eqa + 1 - min2(eqp, 0);
    pivot->equilibre = max3(eqa + 2, eqa + eqp + 2, eqp + 1);
    return pivot;
}

// Cas zig-zag droite-gauche : redresse d'abord le sous-arbre droit
pAccident Double_Rotation_Gauche(pAccident a){
    a->fd = Rotation_Droite(a->fd);
    return Rotation_Gauche(a);
}

// Cas zig-zag gauche-droite :redresse d'abord le sous-arbre gauche
pAccident Double_Rotation_Droite(pAccident a){
    a->fg = Rotation_Gauche(a->fg);
    return Rotation_Droite(a);
}

// Rééquilibre le nœud si son facteur d'équilibre sort de [-1, 1]
pAccident equilibrer_AVL(pAccident a){
    if (a->equilibre >= 2){
        if (a->fd->equilibre >= 0){
            return Rotation_Gauche(a);
        }
        else{
            return Double_Rotation_Gauche(a);
        }
    }
    if (a->equilibre <= -2){
        if (a->fg->equilibre <= 0){
            return Rotation_Droite(a);
        }
        else{
            return Double_Rotation_Droite(a);
        }
    }
    return a;
}

// Insère une clé et met à jour l'équilibre ; *h vaut 1 si la hauteur du sous-arbre a augmenté
pAccident insertion_AVL(pAccident a, char* cle, int *h) {
    if (a == NULL){
        *h = 1;
        return creer_Arbre(cle);
    }
    int cmp = strcmp(cle, a->cle);
    if (cmp < 0){//cest a dire le cle plus petit
        a->fg = insertion_AVL(a->fg, cle, h);
        *h = -*h; //insertion a gauche: diminue l'équilibre(hauteur gauche augmente)
    } else if (cmp > 0){
        a->fd = insertion_AVL(a->fd, cle, h);
    } else {
        *h = 0; //clé déjà présente : pas de nouvel ajout
        return a;
    }

    if (*h != 0){
        a->equilibre += *h;
        a = equilibrer_AVL(a);
        //la hauteur globale ne change plus si l'équilibre revient à 0
        *h = (a->equilibre == 0) ? 0 : 1;//si cest vrai alors *h=0 sinon 1
    }
    return a;
}

//détache et renvoie le plus petit nœud du sous-arbre(*h indique si la hauteur a diminué)
pAccident supp_Min_AVL(pAccident a, pAccident *min, int *h){
    if (a->fg == NULL){
        *min = a;
        *h = 1;
        return a->fd;
    }
    a->fg = supp_Min_AVL(a->fg, min, h);
    if (*h){
        a->equilibre += 1; // branche gauche raccourcie -> équilibre augmente
        a = equilibrer_AVL(a);
        *h = (a->equilibre == 0) ? 1 : 0;
    }
    return a;
}

// Supprime un nœud par clé et rééquilibre si nécessaire (*h = 1 si la hauteur a diminué)
pAccident supp_AVL(pAccident a, char* cle, int *h){
    if (a == NULL){
        *h = 0;
        return NULL;
    }

    int cmp = strcmp(cle, a->cle);
    if (cmp < 0){//suppression a gauche si la hauteur gauche diminue alors l'équilibre augmente
        a->fg = supp_AVL(a->fg, cle, h);
        if (*h){
            a->equilibre += 1;
            a = equilibrer_AVL(a);
            *h = (a->equilibre == 0) ? 1 : 0;
        }
    } else if (cmp > 0){//sinon on fait la suppression a droite
        a->fd = supp_AVL(a->fd, cle, h);
        if (*h) {
            a->equilibre -= 1;
            a = equilibrer_AVL(a);
            *h = (a->equilibre == 0) ? 1 : 0;
        }
    } else {
        // Nœud trouvé : cas 0 ou 1 fils
        if (a->fg == NULL){
            pAccident tmp = a->fd;//remplace par le fils droit ou Null sil nexiste pas
            liberer_noeud(a);
            *h = 1;
            return tmp;
        }
        if (a->fd == NULL){
            pAccident tmp = a->fg;
            liberer_noeud(a);
            *h = 1;
            return tmp;
        }
        // Cas 2 fils:on remplace par le plus petit élément du sous-arbre droit
        pAccident m;
        pAccident nouveauDroit = supp_Min_AVL(a->fd, &m, h);
        m->fg = a->fg;//m reprend la place de a le mêmes fils gauche
        m->fd = nouveauDroit;//sous arbre droit prive de m
        m->equilibre = a->equilibre;
        liberer_noeud(a);
        a = m;
        if (*h){
            a->equilibre -= 1;//le sous arbre droit a raccourcis
            a = equilibrer_AVL(a);
            *h = (a->equilibre == 0) ? 1 : 0;
        }
    }
    return a;
}

//recherche itérative dans l'arbre(plus léger en pile que la récursion)
pAccident rechercher_AVL(pAccident a, char* cle){//Renvoie le nœud trouvé ou NULL si la clé n'existe pas
    while (a != NULL){
        int cmp = strcmp(cle, a->cle);
        if (cmp == 0){
            return a;
        }
        a = (cmp < 0) ? a->fg : a->fd;
    }
    return NULL;
}

// Parcours postfixe pour libérer tout l'arbre sans perdre les fils
void liberer_AVL(pAccident a){
    if (a == NULL) return;
    liberer_AVL(a->fg);
    liberer_AVL(a->fd);
    liberer_noeud(a);
    a = NULL;
}
