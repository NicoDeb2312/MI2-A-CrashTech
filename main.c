// Fichier principal avec la fonction qui appelle le reste du programme pour commencer
#include "bibliotheque.h"

// Récupère le chemin du fichier avec son nom
char* nomFichier(char* arg){
    char* nomFichier = malloc(sizeof(char)*(strlen(arg)+strlen(CHEMIN)+1));
        if(nomFichier==NULL){
            printf("Erreur d'allocation ...\n");
            exit(2);
        }
        strcpy(nomFichier, CHEMIN);
        strcat(nomFichier, arg);
    return nomFichier;
}

// Fonction principale avec arguments de la commande
int main(int argc, char *argv[]) {
    tailleTerminal(30, 120);
    if(argc != 3){
        printf(ROUGE "Erreur : nombre incorrect d'arguments !\n" REINITIALISER);
        exit(1);
    }

	int titreInvalide = afficherTitre();

    char* FichierNom = nomFichier(argv[2]);
    FILE* f;
    f = fopen(FichierNom, "r");
    if(f == NULL){
        printf(ROUGE "Erreur : fichier %s introuvable !\n" REINITIALISER, FichierNom);
        free(FichierNom);
        printf("Fin du programme : %s\n", argv[1]);
        return 1;
    }
    if(strcmp(argv[1], "YEAR_DATA") == 0){
        if(YEAR_DATA(f, titreInvalide)){
            printf("Fin du programme : %s\n", argv[1]);
            fclose(f);
            return 0;
        }
    }
    else if(strcmp(argv[1], "AGE_DATA") == 0){
        printf("Lancement du programme : %s\n", argv[1]);
        AGE_DATA(f);
    }
    else if(strcmp(argv[1], "CRASH_DATA") == 0){
        printf("Lancement du programme : %s\n", argv[1]);
        CRASH_DATA(f);
    }
    else if(strcmp(argv[1], "PLACE_DU_MORT") == 0){
        printf("Lancement du programme : %s\n", argv[1]);
        PLACE_DU_MORT(f);
    }
    else{
        printf("Erreur : Commande inconnue !\n");
        fclose(f);
        free(FichierNom);
        return 0;
    }
    fclose(f);
    free(FichierNom);
    effacerTerminal();
    printf("Fin du programme : %s\n", argv[1]);
    return 0;
}