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

ChaineAge* insertion(ChaineAge* chainonage,int age, int user_type, int gender) {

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

ChaineAge statistiques(ChaineAge* chainonage,int age,int type,int gender){
float stats;
float totalhomme = 0;
float totalfemme = 0;
float tot = 0;
ChaineAge* debut = chainonage;
ChaineAge* temp = chainonage;
    while(temp != NULL){
        totalhomme += temp->donnees.infos[3];
        totalfemme += temp->donnees.infos[4];
        temp = temp->suivant;
    }
    tot = totalhomme + totalfemme;

    while(chainonage-> age != age){
        chainonage = chainonage->suivant;
            if(chainonage == NULL){
                printf("Erreur : age non trouvé\n");
                return 0;
        }
    }
            if(gender == 1){    //hommes
                if(type == 0){
                        stats = chainonage -> donnees.infos[3] / totalhomme;
                        printf("Les hommes représentent %f%% des accidents pour l'age %d\n", stats*100, age);
                }
                if(type == 1){
                        stats = chainonage -> donnees.infos[5] / chainonage -> donnees.infos[3];
                        printf("Les hommes piétons représentent %f%% des accidents pour l'age %d\n", stats*100, age);
                }

            if(type == 2){
                        stats = chainonage -> donnees.infos[7] / chainonage -> donnees.infos[3];
                        printf("Les hommes passagers représentent %f%% des accidents pour l'age %d\n", stats*100, age);
                }
            if(type == 3){
                    stats = chainonage -> donnees.infos[9] / chainonage -> donnees.infos[3];
                        printf("Les hommes passagers représentent %f%% des accidents pour l'age %d\n", stats*100, age);

        }  
            if(gender == 2){ //femmes
                if(type == 0){
                        stats = chainonage -> donnees.infos[4] / totalfemme;
                        printf("Les femmes représentent %f%% des accidents pour l'age %d\n", stats*100, age);
                }
                if(type == 1){
                        stats = chainonage -> donnees.infos[6] / chainonage -> donnees.infos[4];
                        printf("Les femmes piétons représentent %f%% des accidents pour l'age %d\n", stats*100, age);
                }
            if(type == 2){
                        stats = chainonage -> donnees.infos[8] / chainonage -> donnees.infos[4];
                        printf("Les femmes passagers représentent %f%% des accidents pour l'age %d\n", stats*100, age);
                }
            if(type == 3){
                    stats = chainonage -> donnees.infos[10] / chainonage -> donnees.infos[4];
                        printf("Les femmes passagers représentent %f%% des accidents pour l'age %d\n", stats*100, age);
        }


            if(gender == 3){ //tous           
                if(type == 0){
                        stats = (chainonage -> donnees.infos[3] + chainonage -> donnees.infos[4]) / tot;
                        printf("Les hommes et femmes représentent %f%% des accidents pour l'age %d\n", stats*100, age);
                }
                if(type == 1){
                        stats = (chainonage -> donnees.infos[5] + chainonage -> donnees.infos[6]) / (chainonage -> donnees.infos[3] + chainonage -> donnees.infos[4]);
                        printf("Les piétons représentent %f%% des accidents pour l'age %d\n", stats*100, age);
        }
            if(type == 2){
                        stats = (chainonage -> donnees.infos[7] + chainonage -> donnees.infos[8]) / (chainonage -> donnees.infos[3] + chainonage -> donnees.infos[4]);
                        printf("Les passagers représentent %f%% des accidents pour l'age %d\n", stats*100, age);
                }
            if(type == 3){
                    stats = (chainonage -> donnees.infos[9] + chainonage -> donnees.infos[10]) / (chainonage -> donnees.infos[3] + chainonage -> donnees.infos[4]);
                        printf("Les conducteurs représentent %f%% des accidents pour l'age %d\n", stats*100, age);
        }

return debut;
}

AGE_DATA(char* name){
    ChaineAge* chainonage = NULL;
    int num = 0;
    int,age,user_type,gender,birth;
    while(fgets(ligne, 85, f) != NULL){
        num++;
        if(num !=1){
            if(sscanf(ligne, "%*d;%*d;%*d;%*d;%d;%*d;%d;%d;%*d", &user_type, &gender, &birth)!=3){
                printf("Ligne %d non valide!\n", num);
            }
            age = 2024 - birth;
            chainonage = insertion(chainonage,age,user_type,gender);
        }
    }
    chainonage = statistiques(chainonage,age,user_type,gender);
    return 0;
}







