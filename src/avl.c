#include "avl.h"

int max2(int a, int b){
    return a > b ? a : b;
}

int min2(int a, int b){
    return a < b ? a : b;
}

int max3(int a, int b, int c){
    return max2(a, max2(b, c));
}

int min3(int a, int b, int c){
    return min2(a, min2(b, c));
}

void liberer_victimes(Victime *v) {
    while (v != NULL) {
        Victime *s = v->suivant;
        free(v);
        v = s;
    }
}

void liberer_vehicules(Vehicule *v) {
    while (v != NULL) {
        Vehicule *s = v->suivant;
        liberer_victimes(v->pVictime);
        free(v);
        v = s;
    }
}

void liberer_noeud(pAccident a) {
    liberer_vehicules(a->pVehicule);
    free(a);
}

pAccident creer_Arbre(char* cle) {
    pAccident n = malloc(sizeof(Accident));
    if (n == NULL) {
        printf("erreur malloc");
        exit(EXIT_FAILURE);
    }
    strncpy(n->cle, cle, sizeof(n->cle) - 1);
    n->cle[sizeof(n->cle) - 1] = '\0';
    n->pVehicule = NULL;
    n->equilibre = 0;
    n->fg = NULL;
    n->fd = NULL;
    return n;
}

pAccident ajouter_Fils_Gauche(pAccident a, char* cle) {
    a->fg = creer_Arbre(cle);
    return a->fg;
}

pAccident ajouter_Fils_Droit(pAccident a, char* cle) {
    a->fd = creer_Arbre(cle);
    return a->fd;
}

pAccident Rotation_Gauche(pAccident a) {
    pAccident pivot = a->fd;
    a->fd = pivot->fg;
    pivot->fg = a;

    int eqa = a->equilibre, eqp = pivot->equilibre;
    a->equilibre = eqa - 1 - max2(eqp, 0);
    pivot->equilibre = min3(eqa - 2, eqa + eqp - 2, eqp - 1);
    return pivot;
}

pAccident Rotation_Droite(pAccident a) {
    pAccident pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;

    int eqa = a->equilibre, eqp = pivot->equilibre;
    a->equilibre = eqa + 1 - min2(eqp, 0);
    pivot->equilibre = max3(eqa + 2, eqa + eqp + 2, eqp + 1);
    return pivot;
}

pAccident Double_Rotation_Gauche(pAccident a) {
    a->fd = Rotation_Droite(a->fd);
    return Rotation_Gauche(a);
}

pAccident Double_Rotation_Droite(pAccident a) {
    a->fg = Rotation_Gauche(a->fg);
    return Rotation_Droite(a);
}

pAccident equilibrer_AVL(pAccident a) {
    if (a->equilibre >= 2){
        if (a->fd->equilibre >= 0){
            return Rotation_Gauche(a);
        }
        else{
            return Double_Rotation_Gauche(a);
        }
    }
    if (a->equilibre <= -2) {
        if (a->fg->equilibre <= 0){
            return Rotation_Droite(a);
        }
        else{
            return Double_Rotation_Droite(a);
        }
    }
    return a;
}

pAccident insertion_AVL(pAccident a, char* cle, int *h) {
    if (a == NULL) {
        *h = 1;
        return creer_Arbre(cle);
    }
    int cmp = strcmp(cle, a->cle);
    if (cmp < 0) {
        a->fg = insertion_AVL(a->fg, cle, h);
        *h = -*h;
    } else if (cmp > 0) {
        a->fd = insertion_AVL(a->fd, cle, h);
    } else {
        *h = 0;
        return a;
    }

    if (*h != 0) {
        a->equilibre += *h;
        a = equilibrer_AVL(a);
        *h = (a->equilibre == 0) ? 0 : 1;
    }
    return a;
}

pAccident supp_Min_AVL(pAccident a, pAccident *min, int *h) {
    if (a->fg == NULL) {
        *min = a;
        *h = 1;
        return a->fd;
    }
    a->fg = supp_Min_AVL(a->fg, min, h);
    if (*h) {
        a->equilibre += 1;
        a = equilibrer_AVL(a);
        *h = (a->equilibre == 0) ? 1 : 0;
    }
    return a;
}

pAccident supp_AVL(pAccident a, char* cle, int *h) {
    if (a == NULL){
        *h = 0;
        return NULL;
    }

    int cmp = strcmp(cle, a->cle);
    if (cmp < 0) {
        a->fg = supp_AVL(a->fg, cle, h);
        if (*h) {
            a->equilibre += 1;
            a = equilibrer_AVL(a);
            *h = (a->equilibre == 0) ? 1 : 0;
        }
    } else if (cmp > 0) {
        a->fd = supp_AVL(a->fd, cle, h);
        if (*h) {
            a->equilibre -= 1;
            a = equilibrer_AVL(a);
            *h = (a->equilibre == 0) ? 1 : 0;
        }
    } else {
        if (a->fg == NULL) {
            pAccident tmp = a->fd;
            liberer_noeud(a);
            *h = 1;
            return tmp;
        }
        if (a->fd == NULL) {
            pAccident tmp = a->fg;
            liberer_noeud(a);
            *h = 1;
            return tmp;
        }
        pAccident m;
        pAccident nouveauDroit = supp_Min_AVL(a->fd, &m, h);
        m->fg = a->fg;
        m->fd = nouveauDroit;
        m->equilibre = a->equilibre;
        liberer_noeud(a);
        a = m;
        if (*h) {
            a->equilibre -= 1;
            a = equilibrer_AVL(a);
            *h = (a->equilibre == 0) ? 1 : 0;
        }
    }
    return a;
}

pAccident rechercher_AVL(pAccident a, char* cle) {
    while (a != NULL) {
        int cmp = strcmp(cle, a->cle);
        if (cmp == 0){
            return a;
        }
        a = (cmp < 0) ? a->fg : a->fd;
    }
    return NULL;
}

void liberer_AVL(pAccident a) {
    if (a == NULL) return;
    liberer_AVL(a->fg);
    liberer_AVL(a->fd);
    liberer_noeud(a);
}
