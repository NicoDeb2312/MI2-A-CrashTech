#include "libraries.h"

void clearTerminal() {
    printf("\033[2J\033[3J\033[H");
}

void terminalSize(int h, int l){
    printf("\033[8;%d;%dt", h, l);
}

void cursorPosition(int x, int y){
    printf("\033[%d;%dH", y, x);
}

void hideCursor(){
	printf(HIDECURSOR);
}

void displayCursor(){
	printf(SHOWCURSOR);
}

// Clear the input
void clearBuffer() {
    int b = -1;
    while ((b = getchar()) != '\n' && b != EOF);
}

// Wait the response
void waitEnter() {
    clearBuffer();
}

// Print the title of CRASHTECH
void printTitle() {
	hideCursor();
    clearTerminal();
	FILE* file = NULL;
	int c = EOF+1;
	file = fopen(TITLE, "r");
	if (file == NULL) {
		printf("Bienvenue dans le programme CRASHTECH !\n");
		return;
	}
	while ((c = fgetc(file)) != EOF) {
		printf("%c", c);
		#ifndef WIN32
			usleep(750);
		#endif
	};
	displayCursor();
	fclose(file);
}

void printMenu(int error) {
	FILE* file = NULL;
	int c = EOF+1;
	file = fopen(MENU, "r");
	if (file == NULL) {
		printf(RED "Erreur : Impossible d'ouvrir le fichier %s pour afficher le menu !\n\n" RESET, MENU);
		if(error == 1){
			printf(RED BOLD "Cette année n'est pas valide !\n" RESET);
		}
		printf("Veuillez entrer une année entre %d et %d ...\n" RED BOLD "│QUITTER│ avec \"exit\"\n" RESET "→ ", FIRST_YEAR, LAST_YEAR);
		return;
	}
	hideCursor();
    char ligne[80];
    int num = 0;
	while(fgets(ligne, sizeof(ligne), file) != NULL){
        num++;
        switch(num){
            case 5:
                if(error == 1){
                    printf(RED BOLD "%s" RESET, ligne);
                }
                break;
            case 6:
                printf(ligne, FIRST_YEAR, LAST_YEAR);
                break;
            case 7:
                printf(RED BOLD "%s" RESET, ligne);
                break;
            default:
                printf("%s", ligne);
                break;
        }
    }
	cursorPosition(29,9);
	displayCursor();
	fclose(file);
}

// Print the menu with the title of CRASHTECH
void printMenuTitle(int error) {
    clearTerminal();
	FILE* file = NULL;
	int c = EOF+1;
	file = fopen(TITLE, "r");
	if (file == NULL) {
		printf("Bienvenue dans le programme CRASHTECH !\n");
		return;
	}
	else{
		while ((c = fgetc(file)) != EOF) {
			printf("%c", c);
		};
		fclose(file);
	}
    printMenu(error);
}
// hauteur curseur si pas de titre avec menu