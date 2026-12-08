#include "libraries.h"
#include "fonctions_AVL.h"
                                                                            // 1. Fonctions utilitaires
VICTIME* creerVICTIME(int type, int genre, int age, int gravite){           // 1.1 Fonctions initialisatrices (age/birthyear a regler)
    VICTIME* New = malloc(sizeof(VICTIME));
    if(New = NULL) exit(1);
    New->type = type;
    New->genre = genre;
    New->age = age;
    New->gravite = gravite;
    New->suivant = NULL;
    return New;
}

VEHICULE* creerVEHICULE(int vehicle_id, int purpose, VICTIME* tete_vic){
    VEHICULE* New = malloc(sizeof(VEHICULE));
    if(New = NULL) exit(2);
    New->vehicle_id = vehicle_id;
    New->ttype = ttype;
    New->tete_vic = tete_vic;
    New->suivant = NULL;
    return New;
}

CRASH* creerCRASH(int cle, VEHICULE* tete_vec){
    CRASH* New = malloc(sizeof(CRASH));
    if(New = NULL) exit(3);
    New->cle = cle;
    New->equilibre = 0;
    New->tete_vec = tete_vec;
    New->fg = NULL;
    New->fd = NULL;
    return New;                                                            
}                                                                          // 1.1

void CRASH_DATA(char* name){
    FILE* f;
    f = fopen(name, "r");
    if(f == NULL){
        printf("Erreur : fichier introuvable\n");
        return;
    }
    CRASH* C = NULL;
}

VICTIME* InsertVICTIME(VICTIME* pVi, int type, int genre, int age, int gravite) {         // 1.2 Fonctions pour remplir liste chainée/AVL
    if(pVi==NULL) return creerVICTIME(type,genre,age,gravite);
    VICTIME* pCourant = pVi;

    while(pCourant->suivant!=NULL) pCourant = pCourant->suivant;
    pCourant->suivant = creerVICTIME(type,genre,age,gravite);

    return pVi;
}

VEHICULE* InsertVEHICULE(VEHICULE* pVe, int vehicule_id, int ttype, VICTIME* tete_vic) {
    if(pVe==NULL) return creerVEHICULE(vehicule_id, ttype, tete_vic);
    VEHICULE* pCourant = pVe;

    while(pCourant->suivant!=NULL) pCourant = pCourant->suivant;
    pCourant->suivant = creerVEHICULE(vehicule_id, ttype, tete_vic);

    return pVe;
}

CRASH* InsertCRASH(CRASH* pC, int cle, VEHICULE* tete_vec, int* h) {
	if(pC==NULL) {
		*h = 1;
		return creerCRASH(cle, tete_vec);
	}

	if(cle < pC->cle) {
		return pC->fg = insererCRASH(pA->fg,cle,tete_vec,h);
		*h = -(*h);
	}
	else return pC->fd = insererCRASH(pA->fd,cle,tete_vec,h);

	if(h!=0) {
		pC->equilibre = pC->equilibre + *h;
		pC = equilibrerAVL(pC);
		if(pC->equilibre==0)*h = 0;
		else *h = 1;
	}

	return pC;
}                                                                       // 1.2
// fct qui construit avl remplis des cles ::statusdone::
// fct qui rempli un crash des ses vehicules ::statusdone::
// fct qui rempli ses vehicules de ses victimes ::statusdone::

CRASH* construireCRASH(FILE* f){
    int num = 0;
    long long cle;
    int annee;
    int anneePRCDT;
    int col_id;
    char ligne[85];
    CRASH* pC = NULL;
    if(f == NULL){
        printf("Erreur : fichier introuvable\n");
        return NULL;
    }
    while(fgets(ligne, 85, f) != NULL){
        num++;
        anneePRCDT = annee;
        if(num !=1){
            sscanf(ligne, "%d;%d;%*d;%*d;%*d;%*d;%*d;%*d;%*d", &annee, &col_id);
        }
        annee *= 100000000;
        cle = annee + col_id;
        if( anneePRCDT != annee) pC = InsertCRASH(pC, cle, NULL, &h);
    }
    return pC;   
}
CRASH* remplirCRASH(CRASH* pC, FILE* f){
    int num = 0;
    long long cle;
    int annee;
    int col_id;
    int vec_id;
    int ttype;
    char ligne[85];
    if(f == NULL){
        printf("Erreur : fichier introuvable\n");
        return NULL;
    }
    while(fgets(ligne, 85, f) != NULL){
        num++;
        if(num !=1){
            sscanf(ligne, "%d;%d;%d;%*d;%*d;%*d;%*d;%*d;%d", &annee, &col_id, &vec_id, &ttype);
        }
        annee *= 100000000;
        cle = annee + col_id;
        if(cle == pC->cle) pC->tete_vec = InsertVEHICULE(pC->tete_vec, vec_id, ttype, NULL);
    }
    return pC;   
}
VEHICULE* remplirVEHICULE(CRASH* pC, VEHICULE* pV, FILE* f){
    int num = 0;
    long long cle;
    int annee;
    int col_id;
    int vec_id;
    int type;
    int genre;
    int age;
    int gravite;
    char ligne[85];
    if(f == NULL){
        printf("Erreur : fichier introuvable\n");
        return NULL;
    }
    while(fgets(ligne, 85, f) != NULL){
        num++;
        if(num !=1){
            sscanf(ligne, "%d;%d;%d;%*d;%d;%d;%*d;%d;%*d", &annee, &col_id, &vec_id, &type, &gravite, &age );
        }
        annee *= 100000000;
        cle = annee + col_id;
        if(cle == pC->cle) if(vec_id = pV->vehicule_id) pV->tete_vic = InsertVICTIME(pV->tete_vic,type, genre, age, gravite);
    }
    return pV;   
}


CRASH* rechercheCRASH(CRASH* pA, int cle){
    CRASH* courant = pA;
    while(courant!=NULL){
        if(courant->n > e) courant = courant->fg;
        if(courant->n < e) courant = courant->fd;
        else return pA;
    }
    return NULL;
}

VEHICULE* rechercheVEHICULE(VEHICULE* pV, int vec_id){
    VEHICULE* courant = pV;
    while(courant!=NULL){
        if(courant->vec_id != vec_id) courant = courant->suivant;
        else return pV;        
    }
    return NULL;
}
VICTIME* rechercheVEHICULE(VICTIME* pV, int vic_id){
    VICTIME* courant = pV;
    while(courant!=NULL){
        if(courant->vec_id != vec_id) courant = courant->suivant;
        else return pV;        
    }
    return NULL;
}




CRASH* CRASHAVL2(FILE* f){
    CRASH* pC = NULL;
    int num = 0;
    long long cle;
    long long annee;
    int col_id;
    int vec_id;
    int type;
    int genre;
    int age;
    int gravite;
    char ligne[85];
    if(f == NULL){
        printf("Erreur : fichier introuvable\n");
        return NULL;
    }
    while(fgets(ligne, 85, f) != NULL){
        num++;
        if(num !=1){
            sscanf(ligne, "%d;%d;%d;%*d;%d;%d;%d;%d;%d", &annee, &col_id, &vec_id, &type, &gravite, &genre, &age, &purpose);
        }
        annee *= 100000000;
        cle = annee + col_id;
        if(num==2) {
            pC = InsertCRASH(pC, cle, NULL, &h);
            pC->tete_vec = InsertVEHICULE(pC->tete_vec, vec_id, ttype, NULL);
            pC->tete_vec->tete_vic = InsertVICTIME(pC->tete_vec->tete_vic, type, genre, gravite, age);
        }
        else{
            CRASH* pA = recherche(pC, cle);
            if(pA==NULL) pC = InsertCRASH(pC, cle, NULL, &h);
            pA = recherche(pC, cle);
            pA->tete_vec = InsertVEHICULE(pA->tete_vec, vec_id, ttype, NULL);
            pA->tete_vec->tete_vic = InsertVICTIME(pA->tete_vec->tete_vic, type, genre, gravite, age);   
        }
    }
    return pC;   
}











void doubleRemplir(FILE* f ,CRASH* pC){
    if(pC==NULL) return;

    remplirCRASH(pC, f);
    remplirVEHICULE(pC, pC->tete_vec , f);
    doubleRemplir(f, pC->fg);
    doubleRemplir(f, pC->fd);
}
CRASH* CRASHAVL(FILE* f){
    CRASH* pC = NULL;
    if(f == NULL){
        printf("Erreur : fichier introuvable\n");
        return NULL;
    pC = construireCRASH(f);
    doubleRemplir(f, pC);
    return pC;
}
