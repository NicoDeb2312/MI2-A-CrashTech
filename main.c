// Main file with the function which calls the other to start
#include "libraries.h"
#include "year_data.h"

int main(int argc, char *argv[]) {
   
    if(argc != 3){
        printf("Erreur : nombre incorrect d'arguments !\n");
        exit(1);
    }
    printf("Bienvenue dans le programme CRASHTECH !\n");

    if(strcmp(argv[1], "YEAR_DATA") == 0){
        printf("Lancement du programme : %s\n", argv[1]);
        char* fileName = malloc(sizeof(char)*(strlen(argv[2])+strlen(PATH)+1));
        if(fileName==NULL){
            printf("Erreur d'allocation ...\n");
            return 1;
        }
        strcpy(fileName, PATH);
        strcat(fileName, argv[2]);
        YEAR_DATA(fileName);
        free(fileName);
    }
    /*else if(strcmp(argv[1], "AGE_DATA") == 0){
        printf("Lancement du programme : %s\n", argv[1]);
        AGE_DATA(argv[2]);
    }
    else if(strcmp(argv[1], "CRASH_DATA") == 0){
        printf("Lancement du programme : %s\n", argv[1]);
        CRASH_DATA(argv[2]);
    }*/
    else{
        printf("Erreur : commande inconnue\n");
        return 0;
    }
    printf("Fin du programme : %s\n", argv[1]);
    return 0;
}