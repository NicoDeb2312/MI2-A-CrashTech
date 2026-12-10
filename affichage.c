#include "bibliotheque.h"

// Style du terminal pour affichage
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

// Nettoyer l'entrée de l'utilisateur
void viderBuffer() {
    int b = -1;
    while ((b = getchar()) != '\n' && b != EOF);
}

// Attendre la réponse
void attendreRetour() {
    viderBuffer();
}

// Afficher titre CRASHTECH
int afficherTitre() {
	printf(GRAS);
	cacherCurseur();
    effacerTerminal();
	FILE* fichier = NULL;
	int c = EOF+1;
	fichier = fopen(TITRE, "r");
	if (fichier == NULL) {
		printf(GRAS "Bienvenue dans le programme CRASHTECH !\n\n" REINITIALISER);
		return 1;
	}
	while ((c = fgetc(fichier)) != EOF) {
		printf("%c", c);
		#ifndef WIN32
			usleep(750);
		#endif
	};
	printf(REINITIALISER);
	afficherCurseur();
	fclose(fichier);
	return 0;
}

// Afficher le menu de YEAR_DATA
void afficherMenu(int erreur, int titreInvalide) {
	FILE* fichier = NULL;
	int c = EOF+1;
	fichier = fopen(MENU, "r");
	if (fichier == NULL) {
		printf(ROUGE "Erreur : Impossible d'ouvrir le fichier %s pour afficher le menu !\n\n" REINITIALISER, MENU);
		if(erreur == 1){
			printf(ROUGE GRAS "Cette année n'est pas valide !\n" REINITIALISER);
		}
		printf("Veuillez entrer une année entre %d et %d ...\n" ROUGE GRAS "│QUITTER│ avec \"exit\"\n" REINITIALISER "→ ", PREMIERE_ANNEE, DERNIERE_ANNEE);
		return;
	}
	cacherCurseur();
    char ligne[80];
    int num = 0;
	while(fgets(ligne, sizeof(ligne), fichier) != NULL){
        num++;
        switch(num){
            case 5:
                if(erreur == 1){
                    printf(ROUGE GRAS "%s" REINITIALISER, ligne);
                }
                break;
            case 6:
                printf(ligne, PREMIERE_ANNEE, DERNIERE_ANNEE);
                break;
            case 7:
                printf(ROUGE GRAS "%s" REINITIALISER, ligne);
                break;
            default:
                printf("%s", ligne);
                break;
        }
    }
	titreInvalide ? positionCurseur(29,5) : positionCurseur(29,9);
	afficherCurseur();
	fclose(fichier);
}

// Afficher le menu YEAR_DATA avec le titre CRASHTECH
void afficherMenuTitre(int erreur) {
    effacerTerminal();
	printf(GRAS);
	FILE* fichier = NULL;
	int c = EOF+1;
	fichier = fopen(TITRE, "r");
	if (fichier == NULL) {
		printf("Bienvenue dans le programme CRASHTECH !\n\n" REINITIALISER);
		afficherMenu(erreur, 1);
		return;
	}
	else{
		while ((c = fgetc(fichier)) != EOF) {
			printf("%c", c);
		};
		fclose(fichier);
	}
	printf(REINITIALISER);
    afficherMenu(erreur, 0);
}

void afficherAnnee(int annee, int accidents, int sev0, int sev1, int sev2, int sev3, int sev4) {
	effacerTerminal();
	FILE* fichier = NULL;
	int c = EOF+1;
	fichier = fopen(ANNEE, "r");
	if (fichier == NULL) {
		printf(ROUGE "Erreur : Impossible d'ouvrir le fichier %s pour afficher les détails de l'année !\n\n" REINITIALISER, MENU);
        printf("Le nombre d'accident en %d est %d (%d indemne(s), %d tué(s), %d grave(s), %d léger(s))\n", annee, accidents, sev1, sev2, sev3, sev4);
        if(sev0){
            printf("%d sévérité(s) inconnue(s) ou non valide(s)\n", sev0);
        }
		printf(GRAS "Appuyer sur │ENTRER│ pour continuer ...\n" REINITIALISER);
		return;
	}
    char ligne[80];
    int num = 0;
	while(fgets(ligne, sizeof(ligne), fichier) != NULL){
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
				printf(ROUGE);
				printf(ligne, accidents);
				printf(REINITIALISER);
				break;
			case 10:
				printf(GRAS "%s" REINITIALISER, ligne);
				break;
            default:
                printf("%s", ligne);
                break;
        }
    }
	fclose(fichier);
}
