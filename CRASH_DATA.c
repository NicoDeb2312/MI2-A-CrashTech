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

	if(e < pC->n) {
		return pC->fg = insererAVL(pA->fg,cle,tete_vec,h);
		*h = -(*h);
	}
	else return pC->fd = insererAVL(pA->fd,cle,tete_vec,h);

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
    int cle;
    int annee;
    int col_id;
    char ligne[85];
    CRASH* pC = NULL;
    if(f == NULL){
        printf("Erreur : fichier introuvable\n");
        return;
    }
    while(fgets(ligne, 85, f) != NULL){
        num++;
        anneePRCDT = year;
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
    int cle;
    int annee;
    int col_id;
    int vec_id;
    int ttype;
    char ligne[85];
    if(f == NULL){
        printf("Erreur : fichier introuvable\n");
        return;
    }
    while(fgets(ligne, 85, f) != NULL){
        num++;
        if(num !=1){
            sscanf(ligne, "%d;%d;%d;%*d;%*d;%*d;%*d;%*d;%d", &annee, &col_id, &vec_id, &ttype);
        }
        annee *= 100000000;
        cle = annee + col_id;
        if(cle == pC->cle) pC->tete_vec = InsertVEHICULE(tete_vec, vec_id, ttype, NULL);
    }
    return pC;   
}
VEHICULE* remplirVEHICULE(CRASH* pC, VEHICULE* pV, FILE* f){
    int cle;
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
        return;
    }
    while(fgets(ligne, 85, f) != NULL){
        num++;
        if(num !=1){
            sscanf(ligne, "%d;%d;%d;%*d;%d;%d;%d;%d;%d", &annee, &col_id, &vec_id, &type, &gravite, &age );
        }
        annee *= 100000000;
        cle = annee + col_id;
        if(cle == pC->cle) if(vec_id = pV->vehicule_id) pV->tete_vic = InsertVICTIME(type, genre, age, gravite);
    }
    return pV;   
}
void remplir(Year tab[] , FILE* f){
    if(f == NULL){
        printf("Erreur : fichier introuvable\n");
        return;
    }
    for(int i = 0; i<20;i++){
        tab[i].year = FIRST_YEAR + i;
        tab[i].nb_crash = 0;
        for(int j = 0; j<4; j++){
            tab[i].severity[j] = 0;
        }
    }
    int year;
    int id;
    int severity;
    char ligne[85];
    int num = 0;
    while(fgets(ligne, 85, f) != NULL){
        num++;
        if(num !=1){
            sscanf(ligne, "%d;%d;%*d;%*d;%*d;%*d;%*d;%*d;%*d", &year, &id,)!=3)
                
            }
            else if(year < FIRST_YEAR || year > LAST_YEAR){
                printf("Année %d invalide !\n", year);
            }
            else{
                if(id > tab[year - FIRST_YEAR].nb_crash){
                    tab[year - FIRST_YEAR].nb_crash = id;
                }

                if(severity >= 1 && severity <= 4){
                    tab[year - FIRST_YEAR].severity[severity-1]++;
                }
                else{
                    printf("Severity non valide pour accident id=%d année=%d !\n", id, year);
                }
            }
        }
    }
    printf("Le nombre d'accident en %d est %d (%d,%d,%d,%d)\n", tab[0].year, tab[0].nb_crash, tab[0].severity[0], tab[0].severity[1], tab[0].severity[2], tab[0].severity[3]);
    printf("Le nombre d'accident en %d est %d (%d,%d,%d,%d)\n", tab[5].year, tab[5].nb_crash, tab[5].severity[0], tab[5].severity[1], tab[5].severity[2], tab[5].severity[3]);
}