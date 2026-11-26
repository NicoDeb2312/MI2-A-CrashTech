#include "libraries.h"

void Age_data(char* name){
    File* f;
    Age* age = malloc(sizeof(Age));
    char c;
    char phrase[10];
    int a = 0;
    int databirth;
    int j = 0;
    f = fopen(name, "r");
            if(f == NULL){
                printf("erreur : fichier introuvable\n");
                return 1;
            }
for(int i = 0; i<7;i++){
    while(c =(fgetc(f) != ';'));
    
}
while(c =(fgetc(f) != ';')){
    phrase[j] = c;
    j++;
}
databirth = atoi(phrase);
a = 2024 - databirth;








}
