#include "libraries.h"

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
    while(fgets(ligne, sizeof(ligne), f) != NULL){
        num++;
        if(num !=1){
            if(sscanf(ligne, "%d;%d;%*d;%*d;%*d;%d;%*d;%*d;%*d", &year, &id, &severity)!=3){
                printf("Ligne %d non valide!\n", num);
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

void YEAR_DATA(char* name){
    FILE* f;
    f = fopen(name, "r");
    if(f == NULL){
        printf("Erreur : fichier introuvable\n");
        return;
    }
    Year tab[20];
    remplir(tab, f);
}

