// Main file with the function which calls the other to start
#include "libraries.h"

int main(int argc, char *argv[]) {
   
    if(argc != 3){
        printf("erreur : nombre incorrect d'arguments\n");
        exit(1);
    }
    printf("Bienvenue dans le programme !\n");
    printf("Lancement du programme : %s\n", argv[1]);

    if(strcmp(argv[1], "YEAR_DATA") == 0){
        YEAR_DATA(argv[2]);
    }
    else if(strcmp(argv[1], "AGE_DATA") == 0){
        AGE_DATA(argv[2]);
    }
    else if(strcmp(argv[1], "CRASH_DATA") == 0){
        CRASH_DATA(argv[2]);
    }
    else{
        printf("erreur : commande inconnue\n");
        return 0;
    }
    printf("Fin du programme : %s\n", argv[1]);
    return 0;
}
    
