#include "bibliotheque.h"

void compteur(CRASH* pC, float* vcoTot, float* vTot){
    *vTot =0;
    *vcoTot =0;
    VEHICULE* pVcourant = pC->tete_vec;
    
    while(pVcourant != NULL){
        VICTIME* pViCourant = pVcourant->tete_vic;
        while(pViCourant != NULL){
            (*vTot)++;
            if(pViCourant->emplacement == 2) (*vcoTot)++;
            pViCourant = pViCourant->suivant;
        }
        pVcourant = pVcourant->suivant;
    }
}
float pourcentage(float numerateur, float denominateur){
    return (numerateur/denominateur)*100;
}
void PLACE_DU_MORT(FILE* f){
    float vTot=0, vcoTot=0;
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
        compteur(pA, &vcoTot, &vTot);
        printf("La portion des morts étant a la place du copilote est de %f%c\n", pourcentage(vcoTot, vTot), '%');
        
        printf("\nVeuillez entrer une année entre %d et %d ou \"exit\" pour quitter ...\n", PREMIERE_ANNEE, DERNIERE_ANNEE);
    }
} 