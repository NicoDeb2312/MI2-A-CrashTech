#include "libraries.hi"

void remplir(Year tab[],File* f){
int annee;
int c;
char supp[4];
char idea[8];
int j = 0;
int max;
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

    for(int i = 0; i<4;i++){

    }

    for(int i = 0; i < 3; i++){
        while(c =(fgetc(f) != ';')){
        }

        tab[i].year = 2005 + i;
        tab[i].nb_crash = ;
    }
}

void YEAR_DATA(char* name){
    File* f;
    char phrase[100];
    f = fopen(name, "r");
            if(f == NULL){
                printf("erreur : fichier introuvable\n");
                return 1;
            }
    YEAR tab[20];
    
    
        



    
}

