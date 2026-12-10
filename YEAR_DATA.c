#include "bibliotheque.h"

// Transforme une chaine de caractère en année numérique (entier)
int caractèresAnnée(char string[]){
    int annee = 0;
    int n = 1;
    for(int i = 3; i>=0; i--){
        if(string[i]>='0' && string[i]<='9'){
            annee += (string[i]-'0')*n;
            n = n*10;
        }
        else return -1;
    }
    return annee;
}

// Remplie le tableau des années entre 2005 et 2024
void remplir(Annee tab[] , FILE* f){
    for(int i = 0; i<20;i++){
        tab[i].annee = PREMIERE_ANNEE + i;
        tab[i].nb_accidents = 0;
        for(int j = 0; j<5; j++){
            tab[i].severite[j] = 0;
        }
    }
    int annee;
    int id;
    int severite;
    char ligne[85];
    int num = 0;
    while(fgets(ligne, sizeof(ligne), f) != NULL){
        num++;
        if(num !=1){
            if(sscanf(ligne, "%d;%d;%*d;%*d;%*d;%d;%*d;%*d;%*d", &annee, &id, &severite)!=3){
                printf("Ligne %d non valide!\n", num);
            }
            else if(annee < PREMIERE_ANNEE || annee > DERNIERE_ANNEE){
                printf("Année %d invalide !\n", annee);
            }
            else{
                if(id > tab[annee - PREMIERE_ANNEE].nb_accidents){
                    tab[annee - PREMIERE_ANNEE].nb_accidents = id;
                }

                if(severite >= 1 && severite <= 4){
                    tab[annee - PREMIERE_ANNEE].severite[severite]++;
                }
                else{
                    tab[annee - PREMIERE_ANNEE].severite[0]++;
                }
            }
        }
    }
}

// Fonction principale du mode YEAR_DATA
int YEAR_DATA(char* nom, int titreInvalide){
    FILE* f;
    f = fopen(nom, "r");
    if(f == NULL){
        printf(ROUGE "Erreur : fichier %s introuvable !\n" REINITIALISER, nom);
        return 1;
    }
    printf(CURSEURCLIGNOTANT);
    afficherMenu(0, titreInvalide);
    Annee tab[20];
    remplir(tab, f);
    char rep[10];
    int verif, annee = 0;
    while(1){
        do {
            verif = scanf("%9s", rep);
            viderBuffer();
            if (verif != 1 || *rep == '\0' || strlen(rep)!= 4) {
                annee = 0;
                afficherMenuTitre(1);
            }
            else if(strcmp(rep, "exit") == 0){
                return 0;
            }
            else if((annee = caractèresAnnée(rep))< PREMIERE_ANNEE || annee > DERNIERE_ANNEE){
                afficherMenuTitre(1);
            }
        } while (verif != 1 || annee < PREMIERE_ANNEE || annee > DERNIERE_ANNEE);
        afficherAnnee(annee, tab[annee - PREMIERE_ANNEE].nb_accidents, tab[annee - PREMIERE_ANNEE].severite[0], tab[annee - PREMIERE_ANNEE].severite[1], tab[annee - PREMIERE_ANNEE].severite[2], tab[annee - PREMIERE_ANNEE].severite[3], tab[annee - PREMIERE_ANNEE].severite[4]);
        attendreRetour();
        afficherMenuTitre(0);
    }
}