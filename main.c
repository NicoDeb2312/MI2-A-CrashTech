// Main file with the function which calls the other to start
#include "bibliotheque.h"

char* fileName(char* arg){
    char* fileName = malloc(sizeof(char)*(strlen(arg)+strlen(PATH)+1));
        if(fileName==NULL){
            printf("Erreur d'allocation ...\n");
            exit(2);
        }
        strcpy(fileName, PATH);
        strcat(fileName, arg);
    return fileName;
}

int main(int argc, char *argv[]) {
    tailleTerminal(30, 120);
    if(argc != 3){
        printf(RED "Erreur : nombre incorrect d'arguments !\n" RESET);
        exit(1);
    }

	int titreInvalide = printTitle();

    char* filename = fileName(argv[2]);
    /*
    if(strcmp(argv[1], "YEAR_DATA") == 0){
        if(YEAR_DATA(filename, titreInvalide)){
            printf("Fin du programme : %s\n", argv[1]);
            return 0;
        }
    }
    else if(strcmp(argv[1], "AGE_DATA") == 0){
        printf("Lancement du programme : %s\n", argv[1]);
        AGE_DATA(filename);
    }
        */
    else if(strcmp(argv[1], "CRASH_DATA") == 0){
        printf("Lancement du programme : %s\n", argv[1]);
        CRASH_DATA(filename);
    }
        
    else{
        printf("Erreur : Commande inconnue !\n");
        free(filename);
        return 0;
    }
    free(filename);
    effacerTerminal();
    printf("Fin du programme : %s\n", argv[1]);
    return 0;
}