#include "libraries.h"

int stringToYear(char string[]){
    int year = 0;
    int n = 1;
    for(int i = 3; i>=0; i--){
        if(string[i]>='0' && string[i]<='9'){
            year += (string[i]-'0')*n;
            n = n*10;
        }
        else return -1;
    }
    return year;
}

void remplir(Year tab[] , FILE* f){
    for(int i = 0; i<20;i++){
        tab[i].year = FIRST_YEAR + i;
        tab[i].nb_crash = 0;
        for(int j = 0; j<5; j++){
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
                    tab[year - FIRST_YEAR].severity[severity]++;
                }
                else{
                    tab[year - FIRST_YEAR].severity[0]++;
                }
            }
        }
    }
}

int YEAR_DATA(char* name){
    FILE* f;
    f = fopen(name, "r");
    if(f == NULL){
        printf(RED "Erreur : fichier %s introuvable !\n" RESET, name);
        return 1;
    }
    printf(BLINKCURSOR);
    printMenu(0);
    Year tab[20];
    remplir(tab, f);
    char rep[10];
    int verif, year = 0;
    while(1){
        do {
            verif = scanf("%9s", rep);
            clearBuffer();
            if (verif != 1 || *rep == '\0' || strlen(rep)!= 4) {
                year = 0;
                printMenuTitle(1);
            }
            else if(strcmp(rep, "exit") == 0){
                return 0;
            }
            else if((year = stringToYear(rep))< FIRST_YEAR || year > LAST_YEAR){
                printMenuTitle(1);
            }
        } while (verif != 1 || year < FIRST_YEAR || year > LAST_YEAR);
        clearTerminal();
        printf("Le nombre d'accident en %d est %d (%d,%d,%d,%d)\n", year, tab[year - FIRST_YEAR].nb_crash, tab[year - FIRST_YEAR].severity[1], tab[year - FIRST_YEAR].severity[2], tab[year - FIRST_YEAR].severity[3], tab[year - FIRST_YEAR].severity[4]);
        if(tab[year - FIRST_YEAR].severity[0]!=0){
            printf("%d sévérité(s) inconnue(s) ou non valide(s)\n", tab[year - FIRST_YEAR].severity[0]);
        }
        printf("Appuyer sur ENTRER pour continuer ...\n");
        waitEnter();
        printMenuTitle(0);
    }
}