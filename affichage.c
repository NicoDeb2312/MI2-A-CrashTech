#include "bibliotheque.h"

void effacerTerminal() {
    printf("\033[2J\033[3J\033[H");
}

void tailleTerminal(int h, int l){
    printf("\033[8;%d;%dt", h, l);
}

void positionCurseur(int x, int y){
    printf("\033[%d;%dH", y, x);
}

void cacherCurseur(){
	printf(CACHERCURSEUR);
}

void afficherCurseur(){
	printf(AFFICHERCURSEUR);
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
int printTitle() {
	printf(BOLD);
	cacherCurseur();
    effacerTerminal();
	FILE* file = NULL;
	int c = EOF+1;
	file = fopen(TITLE, "r");
	if (file == NULL) {
		printf(BOLD "Bienvenue dans le programme CRASHTECH !\n\n" RESET);
		return 1;
	}
	while ((c = fgetc(file)) != EOF) {
		printf("%c", c);
		#ifndef WIN32
			usleep(750);
		#endif
	};
	printf(RESET);
	afficherCurseur();
	fclose(file);
	return 0;
}

void printMenu(int error, int titreInvalide) {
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
	cacherCurseur();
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
	titreInvalide ? positionCurseur(29,5) : positionCurseur(29,9);
	afficherCurseur();
	fclose(file);
}

// Print the menu with the title of CRASHTECH
void printMenuTitle(int error) {
    effacerTerminal();
	printf(BOLD);
	FILE* file = NULL;
	int c = EOF+1;
	file = fopen(TITLE, "r");
	if (file == NULL) {
		printf("Bienvenue dans le programme CRASHTECH !\n\n" RESET);
		printMenu(error, 1);
		return;
	}
	else{
		while ((c = fgetc(file)) != EOF) {
			printf("%c", c);
		};
		fclose(file);
	}
	printf(RESET);
    printMenu(error, 0);
}

void printAnnee(int annee, int accidents, int sev0, int sev1, int sev2, int sev3, int sev4) {
	effacerTerminal();
	FILE* file = NULL;
	int c = EOF+1;
	file = fopen(ANNEE, "r");
	if (file == NULL) {
		printf(RED "Erreur : Impossible d'ouvrir le fichier %s pour afficher les détails de l'année !\n\n" RESET, MENU);
        printf("Le nombre d'accident en %d est %d (%d indemne(s), %d tué(s), %d grave(s), %d léger(s))\n", annee, accidents, sev1, sev2, sev3, sev4);
        if(sev0){
            printf("%d sévérité(s) inconnue(s) ou non valide(s)\n", sev0);
        }
		printf(BOLD "Appuyer sur │ENTRER│ pour continuer ...\n" RESET);
		return;
	}
    char ligne[80];
    int num = 0;
	while(fgets(ligne, sizeof(ligne), file) != NULL){
        num++;
        switch(num){
            case 1:
                printf(ligne, annee);
                break;
            case 2:
                printf(ligne, sev1);
                break;
			case 3:
                printf(ligne, sev2);
                break;
			case 4:
                printf(ligne, sev3);
                break;
			case 5:
                printf(ligne, sev4);
                break;
            case 6:
				if(sev0){
                	printf(ligne, sev0);
				}
                break;
			case 8:
				printf(RED);
				printf(ligne, accidents);
				printf(RESET);
				break;
			case 10:
				printf(BOLD "%s" RESET, ligne);
				break;
            default:
                printf("%s", ligne);
                break;
        }
    }
	fclose(file);
}
