// Main file with the function which calls the other to start
#include "libraries.h"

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

void clearTerminal(){
    printf("\033[2J\033[3J\033[H");
}

// Print the title of the game FLIPTECH
int printTitle() {
    clearTerminal();
	FILE* file = NULL;
	int c = EOF+1;
	file = fopen(TITLE, "r");
	if (file == NULL) {
		printf("Erreur : impossible d'ouvrir le fichier %s\n", "title.txt");
		return 1;
	}
	while ((c = fgetc(file)) != EOF) {
		printf("%c", c);
		#ifndef WIN32
			usleep(750);
		#endif
	};
	fclose(file);
	return 0;
}

int main(int argc, char *argv[]) {
   
    if(argc != 3){
        printf("Erreur : nombre incorrect d'arguments !\n");
        exit(1);
    }

	if (printTitle() != 0) {
		printf("CRASHTECH\n");
	}
    printf("Bienvenue dans le programme CRASHTECH !\n");
    char* filename = fileName(argv[2]);
    if(strcmp(argv[1], "YEAR_DATA") == 0){
        printf("Lancement du programme : %s\n", argv[1]);
        YEAR_DATA(filename);
    }
    /*
    else if(strcmp(argv[1], "AGE_DATA") == 0){
        printf("Lancement du programme : %s\n", argv[1]);
        AGE_DATA(filename);
    }
    else if(strcmp(argv[1], "CRASH_DATA") == 0){
        printf("Lancement du programme : %s\n", argv[1]);
        CRASH_DATA(filename);
    }
        */
    else{
        printf("Erreur : Commande inconnue !\n");
        free(filename);
        return 0;
    }
    free(filename);
    printf("Fin du programme : %s\n", argv[1]);
    return 0;
}