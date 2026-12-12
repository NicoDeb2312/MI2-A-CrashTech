#include "bibliotheque.h"
                                                                                           // 1. Fonctions utilitaires
VICTIME* creerVICTIME(int annee, int emplacement, int type, int genre, int anneeNe, int gravite){           // 1.1 Fonctions initialisatrices
    VICTIME* New = malloc(sizeof(VICTIME));
    if(New == NULL) exit(1);
    New->emplacement = emplacement;
    New->type = type;
    New->genre = genre;
    if(anneeNe>annee) New->age = -1;
    else New->age = annee-anneeNe;
    New->gravite = gravite;
    New->suivant = NULL;
    return New;
}

VEHICULE* creerVEHICULE(int vehicle_id, int ttype, VICTIME* tete_vic){                    //ttype = type de trajet (purpose)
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

int max(int x,int y) {                                                     // 1.2 Fonctions AVL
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
}                                                                                      // 1.2

VICTIME* InsereVICTIME(VICTIME* pVi, int annee, int emplacement, int type, int genre, int anneeNe, int gravite) {         // 1.3 Fonctions pour remplir liste chainée/AVL
    VICTIME* tete = creerVICTIME(annee,emplacement,type,genre,anneeNe,gravite);
    tete->suivant = pVi;
    return tete;
}

VEHICULE* InsereVEHICULE(VEHICULE* pVe, int vehicule_id, int ttype, VICTIME* tete_vic) {
    VEHICULE* pCourant = pVe;
    if(pVe==NULL || pVe->vehicule_id >= vehicule_id){
        pVe = creerVEHICULE(vehicule_id, ttype, tete_vic);
        pVe->suivant = pCourant;
    }
    else{
        VEHICULE* pPrecedent = NULL;
        while(pCourant!=NULL && pCourant->vehicule_id < vehicule_id){
            pPrecedent = pCourant;
            pCourant = pCourant->suivant;
        }
        pPrecedent->suivant = creerVEHICULE(vehicule_id, ttype, tete_vic);
        pPrecedent->suivant->suivant = pCourant;
    }
    return pVe;
}

CRASH* InsereCRASH(CRASH* pC, long long cle, VEHICULE* tete_vec, int* h, CRASH** accident) {
	if(pC==NULL) {
		*h = 1;
        *accident = creerCRASH(cle, tete_vec);
		return *accident;
	}

	if(cle < pC->cle) {
		pC->fg = InsereCRASH(pC->fg,cle,tete_vec,h, accident);
		*h = -(*h);
	}
	else if(cle > pC->cle) pC->fd = InsereCRASH(pC->fd,cle,tete_vec,h, accident);
    else{
        *h = 0;
        *accident = pC;
        return pC;
    }
	if(*h!=0) {
		pC->equilibre = pC->equilibre + *h;
		pC = equilibrerAVL(pC);
		if(pC->equilibre==0) *h = 0;
		else *h = 1;
	}

	return pC;
}                                                                                     // 1.3

CRASH* rechercheCRASH(CRASH* pA, long long cle){                                      // 1.4 Fonctions de recherche AVL/liste chainee
    CRASH* courant = pA;                                                              // avec l'id/cle on trouve le VEHICULE/CRASH respectivement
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
}                                                                               // 1.4

char* genreEcrit(int genre){                                                    // 1.5 Fonctions int -> char*
    if(genre==1) return "homme";                                                // plus comprehensible que 'Genre: 1'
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
}                                                                              // 1.5

void afficherVEHICULES(CRASH* pC){                                             // 1.6 Fonctions d'affichage de liste chainee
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
}                                                                              // 1.6

                                                                               // 2. Fonctions realisatrices
CRASH* CRASHAVL2(FILE* f){                                                     // 2.1 Fonction constructricve d'un AVL entier d'accidents
    CRASH* pC = NULL;
    long long cle = 0, annee = 0;
    int h=0, num=0, col_id =0, vec_id=0, emplacement=0, type=0, genre=0, anneeNe=0, gravite=0, ttype=0;
    
    char ligne[128];
    if(f == NULL){
        printf("Erreur : fichier introuvable\n");
        return NULL;
    }
    CRASH* pA = NULL;
    while(fgets(ligne, 128, f) != NULL){
        num++;
        if(num == 1) continue;
        if(sscanf(ligne, "%lld;%d;%d;%d;%d;%d;%d;%d;%d", &annee, &col_id, &vec_id, &emplacement, &type, &gravite, &genre, &anneeNe, &ttype) != 9){
            printf(ROUGE "Ligne %d non valide!\n" REINITIALISER, num);
        }
        else{
        cle = (annee * 100000000) + col_id;
        pC = InsereCRASH(pC, cle, NULL, &h, &pA);

        VEHICULE* pV = rechercheVEHICULE(pA->tete_vec, vec_id);
        if(pV==NULL) pA->tete_vec = InsereVEHICULE(pA->tete_vec, vec_id, ttype, NULL);
        pV = rechercheVEHICULE(pA->tete_vec, vec_id);
        if(ttype > 0 && pV->ttype <= 0) pV->ttype = ttype;
        pV->tete_vic = InsereVICTIME(pV->tete_vic, annee, emplacement, type, genre, anneeNe, gravite);
        } 
    }
    return pC;   
}                                                                               // 2.1

void libererListeVictime(VICTIME* victime){                                     // 2.2 Fonctions pour liberer les pointeurs

    VICTIME* temp;

    while(victime != NULL){
        temp = victime;
        victime = victime->suivant;
        free(temp);
    }
}

void libererListeVehicule(VEHICULE* vehicule){

    VEHICULE* temp;

    while(vehicule != NULL){
        temp = vehicule;
        libererListeVictime(vehicule->tete_vic);
        vehicule = vehicule->suivant;
        free(temp);
    }
}

void libererCRASH(CRASH* pC) {
    if(pC == NULL) return;
    // Libération du sous-arbre gauche
    libererCRASH(pC->fg);
    // Libération du sous-arbre droit
    libererCRASH(pC->fd);
    // Libération des véhicules de l'accident
    libererListeVehicule(pC->tete_vec);
    // Libération du noeud de l'AVL
    free(pC);
}                                                                            // 2.2

void CRASH_DATA(FILE* f){                                                    // 2.3 Fonction Finale: utilise tout pour construire, demander et afficher
    long long cle = 0;
    int col_id = 0;
    printf("Veuillez entrer une année entre %d et %d ou \"exit\" pour quitter ...\n", PREMIERE_ANNEE, DERNIERE_ANNEE);
    CRASH* C = CRASHAVL2(f);
    CRASH* pA = NULL;
    int verif = 0;
    char rep[10];
    int annee;
    while(1){
        do {
            verif = scanf("%9s", rep);
            viderBuffer();
            if (verif != 1 || *rep == '\0' || strlen(rep)!= 4) {
                annee = 0;
                printf(ROUGE "Cette année n'est pas valide !\n" REINITIALISER);
                printf("Veuillez entrer une année entre %d et %d ou \"exit\" pour quitter ...\n", PREMIERE_ANNEE, DERNIERE_ANNEE);
            }
            else if(strcmp(rep, "exit") == 0){
                libererCRASH(C);
                return;
            }
            else if((annee = caractèresAnnée(rep))< PREMIERE_ANNEE || annee > DERNIERE_ANNEE){
                printf(ROUGE "Cette année n'est pas valide !\n" REINITIALISER);
                printf("Veuillez entrer une année entre %d et %d ou \"exit\" pour quitter ...\n", PREMIERE_ANNEE, DERNIERE_ANNEE);
            }
        } while (verif != 1 || annee < PREMIERE_ANNEE || annee > DERNIERE_ANNEE);
        do{
            printf("Veuillez entrer un ID d'accident en %d ...\n", annee);
            verif = scanf("%d", &col_id);
            viderBuffer();
            if (verif != 1 || col_id < 0) {
                printf(ROUGE "Cet ID n'est pas valide !\n" REINITIALISER);
            }
            else{
                long long anneeLong = 0;
                cle = ((anneeLong + annee) * 100000000) + col_id;
                pA = rechercheCRASH(C, cle);
                if(pA == NULL) {
                    col_id = -1;
                    printf(ROUGE "Aucun accident ne correspond à votre recherche ! ID invalide !\n" REINITIALISER);
                }
            }
        }while(verif != 1 || col_id < 0);
        afficherVEHICULES(pA);
        printf("\n");
        printf("\n");
        VEHICULE* pV = pA->tete_vec;
        while(pV!=NULL){
            afficherVICTIMES(pV);
            printf("\n");
            pV = pV->suivant;
        }
        printf("\nVeuillez entrer une année entre %d et %d ou \"exit\" pour quitter ...\n", PREMIERE_ANNEE, DERNIERE_ANNEE);
    }
}                                                                            // 2.3