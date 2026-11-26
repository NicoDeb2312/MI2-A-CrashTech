#include "libraries.hi"

void remplir(Year tab[], File* f){
    int annee;
    int c;
    char supp[4];
    char idea[8];
    int j = 0;
    int max;
    for(int i = 0; i<4;i++){
        tab[i].year = 2005 + i;
    }
    while(c =(fgetc(f) != ';')){
     supp[j] = c;
     j++;
    }
    annee = atoi(supp);
    j = 0;

    while(c =(fgetc(f) != ';')){
        idea[j] = c;
        j++;
    }
    if(atoi(idea) > Year[annee - 2005].nb_crash){
        Year[annee - 2005].nb_crash = atoi(idea);
    }

    for(int i = 0; i < 3; i++){
        while(c =(fgetc(f) != ';')){
        }
    }
    int severity = atoi(fgetc(f));
    Year[annee - 2005].severity[severity-1]++;
}

void YEAR_DATA(char* name){
    File* f;
    f = fopen(name, "r");
    if(f == NULL){
        printf("Erreur : fichier introuvable\n");
        return 0;
    }
    Year tab[20];
    
    
        



    
}

