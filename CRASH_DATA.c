#include "bibliotheque.h"
                                                                            // 1. Fonctions utilitaires
VICTIME* creerVICTIME(int annee, int type, int genre, int anneeNe, int gravite){           // 1.1 Fonctions initialisatrices (age/birthyear a regler)
    VICTIME* New = malloc(sizeof(VICTIME));
    if(New == NULL) exit(1);
    New->type = type;
    New->genre = genre;
    New->age = annee-anneeNe;
    New->gravite = gravite;
    New->suivant = NULL;
    return New;
}

VEHICULE* creerVEHICULE(int vehicle_id, int ttype, VICTIME* tete_vic){
    VEHICULE* New = malloc(sizeof(VEHICULE));
    if(New == NULL) exit(2);
    New->vehicule_id = vehicle_id;
    New->ttype = ttype;
    New->tete_vic = tete_vic;
    New->suivant = NULL;
    return New;
}

CRASH* creerCRASH(long long cle, VEHICULE* tete_vec){
    CRASH* New = malloc(sizeof(CRASH));
    if(New == NULL) exit(3);
    New->cle = cle;
    New->equilibre = 0;
    New->tete_vec = tete_vec;
    New->fg = NULL;
    New->fd = NULL;
    return New;                                                            
}                                                                          // 1.1

int max(int x,int y) {
	if(x>y) return x;
	return y;
}
int min(int x,int y) {
	if(x<y) return x;
	return y;
}
CRASH* rotationGauche(CRASH* pA) {
	if(pA==NULL) return NULL;
	CRASH* pivot = pA->fd;
	pA->fd = pivot->fg;
	pivot->fg = pA;

	int eq_pA = pA->equilibre;
	int eq_pivot = pivot->equilibre;

	pA->equilibre = pA->equilibre - max(eq_pivot,0) - 1;
	pivot->equilibre = min(min(eq_pA - 2,eq_pA + eq_pivot - 2),eq_pivot - 1 );

	pA = pivot;
	return pA;
}

CRASH* rotationDroite(CRASH* pA) {
	if(pA==NULL) return NULL;
	CRASH* pivot = pA->fg;
	pA->fg = pivot->fd;
	pivot->fd = pA;

	int eq_pA = pA->equilibre;
	int eq_pivot = pivot->equilibre;

	pA->equilibre = pA->equilibre - min(eq_pivot,0) + 1;
	pivot->equilibre = max(max(eq_pA + 2,eq_pA + eq_pivot + 2),eq_pivot + 1 );
	pA = pivot;
	return pA;
}

CRASH* doubleRotationGauche(CRASH* pA) {
	if(pA==NULL) return NULL;
	pA->fd = rotationDroite(pA->fd);
	return rotationGauche(pA);
}
CRASH* doubleRotationDroite(CRASH* pA) {
	if(pA==NULL) return NULL;
	pA->fg = rotationGauche(pA->fg);
	return rotationDroite(pA);
}
CRASH* equilibrerAVL(CRASH* pA) {
	if(pA==NULL) return NULL;

	if(pA->equilibre >=2) {
		if(pA->fd->equilibre>=0) return rotationGauche(pA);
		return doubleRotationGauche(pA);
	}
	if(pA->equilibre <= -2) {
		if(pA->fg->equilibre<=0) return rotationDroite(pA);
		return doubleRotationDroite(pA);
	}
	return pA;
}


VICTIME* InsereVICTIME(VICTIME* pVi, int annee, int type, int genre, int anneeNe, int gravite) {         // 1.2 Fonctions pour remplir liste chainée/AVL
    if(pVi==NULL) return creerVICTIME(annee,type,genre,anneeNe,gravite);
    VICTIME* pCourant = pVi;

    while(pCourant->suivant!=NULL) pCourant = pCourant->suivant;
    pCourant->suivant = creerVICTIME(annee,type,genre,anneeNe,gravite);

    return pVi;
}

VEHICULE* InsereVEHICULE(VEHICULE* pVe, int vehicule_id, int ttype, VICTIME* tete_vic) {
    if(pVe==NULL) return creerVEHICULE(vehicule_id, ttype, tete_vic);
    VEHICULE* pCourant = pVe;

    while(pCourant->suivant!=NULL) pCourant = pCourant->suivant;
    pCourant->suivant = creerVEHICULE(vehicule_id, ttype, tete_vic);

    return pVe;
}

CRASH* InsereCRASH(CRASH* pC, long long cle, VEHICULE* tete_vec, int* h) {
	if(pC==NULL) {
		*h = 1;
		return creerCRASH(cle, tete_vec);
	}

	if(cle < pC->cle) {
		pC->fg = InsereCRASH(pC->fg,cle,tete_vec,h);
		*h = -(*h);
	}
	else pC->fd = InsereCRASH(pC->fd,cle,tete_vec,h);

	if(h!=0) {
		pC->equilibre = pC->equilibre + *h;
		pC = equilibrerAVL(pC);
		if(pC->equilibre==0)*h = 0;
		else *h = 1;
	}

	return pC;
}
                                                                       // 1.2




CRASH* rechercheCRASH(CRASH* pA, long long cle){
    CRASH* courant = pA;
    while(courant!=NULL){
        if(courant->cle > cle) courant = courant->fg;
        else if(courant->cle < cle) courant = courant->fd;
        else return courant;
    }
    return NULL;
}

VEHICULE* rechercheVEHICULE(VEHICULE* pV, int vec_id){
    VEHICULE* courant = pV;
    while(courant!=NULL){
        if(courant->vehicule_id != vec_id) courant = courant->suivant;
        else return courant;        
    }
    return NULL;
}
char* genreEcrit(int genre){
    if(genre==1) return "homme";
    else if(genre==2) return "femme";
    else return "Non precisé";
}
char* graviteEcrit(int gravite){
    if(gravite==1) return "indemne";
    else if(gravite==2) return "tué";
    else if(gravite==3) return "blessé gravement";
    else return "blessé légerement";
}
char* ttypeEcrit(int ttype){
    if(ttype== -1 || ttype==0) return "non renseigné";
    else if(ttype==1) return "Domicile - Travail";
    else if(ttype==2) return "Domicile - école";
    else if(ttype==3) return "Courses";
    else if(ttype==4) return "Déplacement professionel";
    else if(ttype==5) return "Loisirs";
    else return "Autre type de trajet";
}
void afficherVEHICULES(CRASH* pC){
    if(pC==NULL) return;
    VEHICULE* pVcourant = pC->tete_vec;
    printf("Voici la liste des véhicules impliqués\n");
    while(pVcourant!=NULL){
        printf("ID du véhicule :%d, Type de trajet:%s\n", pVcourant->vehicule_id, ttypeEcrit(pVcourant->ttype));
        pVcourant = pVcourant->suivant;
    }
}
void afficherVICTIMES(VEHICULE* pVe){
    if(pVe==NULL) return;
    VICTIME* pViCourant = pVe->tete_vic;
    printf("Voici la liste des victimes impliqués avec le véhicule %d\n", pVe->vehicule_id);
    while(pViCourant!=NULL){
        printf("Genre :%s, Age :%d, Gravite de la blessure :%s\n", genreEcrit(pViCourant->genre), pViCourant->age, graviteEcrit(pViCourant->gravite));
        pViCourant = pViCourant->suivant;
    }
}


CRASH* CRASHAVL2(FILE* f){
    CRASH* pC = NULL;
    long long cle = 0, annee = 0;
    int h=0, num=0, col_id =0, vec_id=0, type=0, genre=0, anneeNe=0, gravite=0, ttype=0;
    
    char ligne[128];
    if(f == NULL){
        printf("Erreur : fichier introuvable\n");
        return NULL;
    }
    while(fgets(ligne, 128, f) != NULL){
        num++;
        if(num == 1) continue;
        sscanf(ligne, "%lld;%d;%d;%*d;%d;%d;%d;%d;%d", &annee, &col_id, &vec_id, &type, &gravite, &genre, &anneeNe, &ttype);
        annee *= 100000000;
        cle = annee + col_id;
        annee /= 100000000;
        
        CRASH* pA = rechercheCRASH(pC, cle);
        if(pA==NULL) pC = InsereCRASH(pC, cle, NULL, &h);
        pA = rechercheCRASH(pC, cle);

        VEHICULE* pV = rechercheVEHICULE(pA->tete_vec, vec_id);
        if(pV==NULL) pA->tete_vec = InsereVEHICULE(pA->tete_vec, vec_id, ttype ,NULL);
        pV = rechercheVEHICULE(pA->tete_vec, vec_id);

        pV->tete_vic = InsereVICTIME(pV->tete_vic, annee, type, genre, anneeNe, gravite);   
        
    }
    return pC;   
}




void CRASH_DATA(char* name){
    FILE* f;
    long long cle=0, annee = 0;
    int col_id =0;
    f = fopen(name, "r");
    if(f == NULL){
        printf("Erreur : fichier introuvable\n");
        return;
    }
    CRASH* C = CRASHAVL2(f);
    printf("Quelle est l'année de l'accident?\n");
    scanf("%lld", &annee);
    viderBuffer();
    printf("Quelle est l'ID de l'accident?\n");
    scanf("%d", &col_id);
    annee *= 100000000;
    cle = annee + col_id;
    annee /= 100000000;
    viderBuffer();
    CRASH* pA = rechercheCRASH(C, cle);
    if(pA == NULL) {
        printf("Aucun accident ne correspond a votre recherche\n");
        fclose(f);
        return;
    }
    afficherVEHICULES(pA);
    printf("\n");

    VEHICULE* pV = pA->tete_vec;
    while(pV!=NULL){
        afficherVICTIMES(pV);
        pV = pV->suivant;
    }
    fclose(f);
    printf("Appuyer sur │ENTRER│ pour quitter ...\n");
    attendreRetour();
}