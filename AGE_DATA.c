#include "libraries.h"

//indice du tableau: PIETONS 0 PASSAGERS 1 CONDUCTEURS 2 HOMMES 3 FEMMES 4
//PIETONS_HOMMES 5 PIETONS_FEMMES 6 PASSAGERS_HOMMES 7 PASSAGERS_FEMMES 8 CONDUCTEURS_HOMMES 9 CONDUCTEURS_FEMMES 10

ChaineAge* creation(int age) {

    ChaineAge* newAge = malloc(sizeof(ChaineAge));

    if (newAge == NULL) {
        printf("Erreur allocation memoire\n");
        exit(1);
    }

    newAge->age = age;

    for (int i = 0; i < NB_INFOS; i++) {
        newAge->donnees.infos[i] = 0;
    }

    newAge->suivant = NULL;

    return newAge;
}

ChaineAge* insertion(ChaineAge* chainonage,
                    int age, int user_type, int gender) {

    ChaineAge* debut = chainonage;

    // liste vide -> creation du premier maillon
    if (chainonage == NULL) {
        chainonage = creation(age);
        debut = chainonage;
    }

    else {

        // age existant ?
        while (chainonage->suivant != NULL &&
               chainonage->age != age) {

            chainonage = chainonage->suivant;
        }

        // Si l'age n'existe pas, on cree un nouveau maillon
        if (chainonage->age != age) {

            chainonage->suivant = creation(age);
            chainonage = chainonage->suivant;
        }
    }


    // On met les informations dans le tableau
    if (user_type == 1) {

        chainonage->donnees.infos[1]++;

        if (gender == 1)
            chainonage->donnees.infos[8]++;

        else if (gender == 2)
            chainonage->donnees.infos[9]++;
    }

    else if (user_type == 2) {

        chainonage->donnees.infos[1]++;

        if (gender == 1)
            chainonage->donnees.infos[7]++;

        else if (gender == 2)
            chainonage->donnees.infos[8]++;
    }

    else if (user_type == 3) {

        chainonage->donnees.infos[1]++;

        if (gender == 1)
            chainonage->donnees.infos[5]++;

        else if (gender == 2)
            chainonage->donnees.infos[6]++;
    }

    if (gender == 1)
        chainonage->donnees.infos[3]++;

    else if (gender == 2)
        chainonage->donnees.infos[4]++;


    return debut;
}

int statistiques(ChaineAge* chainonage,int age,int type,int gender){
float stats
int choixgenre;
choixtype;
    while(chainonage-> age != age){
        chainonage = chainonage->suivant;
    }
printf("Choisissez le type de statistiques que vous voulez afficher :\n");
printf("Veux tu les stats des hommes, femmes ou les deux ?\n");
scanf("%d", &choix);
printf("Veux tu les stats des piétons, passagers ou conducteurs ?\n");
}

AGE_DATA(char* name){

    return 0;
}







