// Main file with the function which calls the other to start
#include "libraries.h"

int main(int argc, char *argv[]) {
   
    if(argc > 3){
        printf("error: too many arguments\n");
        exit(1);
    }
    printf("Bienvenue dans le programme !\n");
    printf("Lancement du programme : %s\n", argv[1]);
    return 0;
}
    
