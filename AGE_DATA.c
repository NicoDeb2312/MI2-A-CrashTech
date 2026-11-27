#include "libraries.h"
Age* creation(int age, int nbPietons, int nbPassagers, int nbConducteurs, int nbHommes, int nbFemmes){
    Age* newAge = malloc(sizeof(Age));
    newAge->age = age;
    newAge->nbPietons = nbPietons;
    newAge->nbPassagers = nbPassagers;
    newAge->nbConducteurs = nbConducteurs;
    newAge->nbHommes = nbHommes;
    newAge->nbFemmes = nbFemmes;
    newAge->suivant = NULL;
    return newAge;
}

Age* insertion(Age* chainonage, int age, int nbPietons, int nbPassagers, int nbConducteurs, int nbHommes, int nbFemmes){

    if(chainonage == NULL){
        chainonage = malloc(sizeof(Age));
        chainonage = creation(age, nbPietons, nbPassagers, nbConducteurs, nbHommes, nbFemmes);
        return chainonage;
    }
    Arbre* debut = chainonage;
    while (chainonage -> suivant != NULL){
        
    
    if(chainonage -> age == age){
        chainonage -> nbPietons += nbPietons;
        chainonage -> nbPassagers += nbPassagers;
        chainonage -> nbConducteurs += nbConducteurs;
        chainonage -> nbHommes += nbHommes;
        chainonage -> nbFemmes += nbFemmes;
        return debut;
        }

    }
Arbre newage = creation(age, nbPietons, nbPassagers, nbConducteurs, nbHommes, nbFemmes);
chainonage -> suivant = newage;
return debut;

}

int statistique(Age* chainonage){
    int choix,condition;
    int stats = 0;
    int totalh = 0;
    int totalf = 0;
    int totalfcitoyen = 0;
    Age *debut = chainonage;
    printf("Choisissez le type de statistique que vous voulez afficher :\n");
    printf(" Homme : tapez 1\n");
    printf(" Femme : tapez 2\n");
    scanf("%d", &choix);
    printf("Voulez vous rajouter une condition");
    printf(" Pieton : tapez 1\n");
    printf(" Passager : tapez 2\n");
    printf(" Conducteur : tapez 3\n");
    printf("Aucune condition : tapez 4\n");
    scanf("%d", &condition);

    while(debut != NULL){
        totalh += debut->nbHommes;
        totalf += debut->nbFemmes;
        debut = debut->suivant; 
        if(debut ->)
    }


    if(choix == 1 && condition == 4){
        stats = chainonage->nbHommes;

    }


}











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
