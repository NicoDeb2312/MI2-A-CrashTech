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

    for (int i = 0; i < 11; i++) {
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

//indice du tableau: PIETONS 0 PASSAGERS 1 CONDUCTEURS 2 HOMMES 3 FEMMES 4
//PIETONS_HOMMES 5 PIETONS_FEMMES 6 PASSAGERS_HOMMES 7 PASSAGERS_FEMMES 8 CONDUCTEURS_HOMMES 9 CONDUCTEURS_FEMMES 10
    
// On met les informations dans le tableau
    if (user_type == 1) {//conducteur

        chainonage->donnees.infos[2]++;

        if (gender == 1)
            chainonage->donnees.infos[9]++;

        else if (gender == 2)
            chainonage->donnees.infos[10]++;
    }

    else if (user_type == 2) {//passagers

        chainonage->donnees.infos[1]++;

        if (gender == 1)
            chainonage->donnees.infos[7]++;

        else if (gender == 2)
            chainonage->donnees.infos[8]++;
    }

    else if (user_type == 3) {//pietons

        chainonage->donnees.infos[0]++;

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



void statistiques(ChaineAge* chainonage,int age,int type,int gender){

    if(chainonage == NULL){
        printf("Erreur : liste vide\n");
        return;
    }

    float stats;
    float totalhomme = 0;
    float totalfemme = 0;
    float tot = 0;
    float total = 0;

    ChaineAge* temp = chainonage;

    while(temp != NULL){
        totalhomme += temp->donnees.infos[3];
        totalfemme += temp->donnees.infos[4];
        tot += temp->donnees.infos[3] + temp->donnees.infos[4];

        // Totaux par type et par genre
        if(gender == 1){
            if(type == 1)
                total += temp->donnees.infos[9];
            else if(type == 2)
                total += temp->donnees.infos[7];
            else if(type == 3)
                total += temp->donnees.infos[5];
        }

        else if(gender == 2){
            if(type == 1)
                total += temp->donnees.infos[10];
            else if(type == 2)
                total += temp->donnees.infos[8];
            else if(type == 3)
                total += temp->donnees.infos[6];
        }

        else if(gender == 3){
            if(type == 1)
                total += temp->donnees.infos[9] + temp->donnees.infos[10];
            else if(type == 2)
                total += temp->donnees.infos[7] + temp->donnees.infos[8];
            else if(type == 3)
                total += temp->donnees.infos[5] + temp->donnees.infos[6];
        }

        temp = temp->suivant;
    }

    if(type == 0){
        if(gender == 1)
            total = totalhomme;
        else if(gender == 2)
            total = totalfemme;
        else if(gender == 3)
            total = tot;
    }

    while(chainonage->age != age){
        chainonage = chainonage->suivant;

        if(chainonage == NULL){
            printf("Erreur : age non trouvé\n");
            return;
        }
    }

    //indice du tableau: PIETONS 0 PASSAGERS 1 CONDUCTEURS 2 HOMMES 3 FEMMES 4
    //PIETONS_HOMMES 5 PIETONS_FEMMES 6 PASSAGERS_HOMMES 7 PASSAGERS_FEMMES 8 CONDUCTEURS_HOMMES 9 CONDUCTEURS_FEMMES 10

    // On met les informations dans le tableau
    if(gender == 1){    //hommes

        if(type == 0){ //aucun filtre hommes
            stats = chainonage->donnees.infos[3] / total;
            printf("Les hommes de %d ans représentent %f%% des accident.\n",age, stats*100);
        }

        if(type == 1){//conducteur
            stats = chainonage->donnees.infos[9] / total;
            printf("Les hommes de %d ans conducteurs représentent %f%% des accidents.\n",age, stats*100);
        }

        if(type == 2){//passagers
            stats = chainonage->donnees.infos[7] / total;
            printf("Les hommes de %d ans passagers représentent %f%% des accidents.\n",age, stats*100);
        }

        if(type == 3){//pietons
            stats = chainonage->donnees.infos[5] / total;
            printf("Les hommes de %d ans piétons représentent %f%% des accidents.\n",age, stats*100);
        }
    }

    if(gender == 2){ //femmes

        if(type == 0){ //aucun filtre femmes
            stats = chainonage->donnees.infos[4] / total;
            printf("Les femmes de %d ans représentent %f%% des accidents.\n",age, stats*100);
        }

        if(type == 1){//conducteur
            stats = chainonage->donnees.infos[10] / total;
            printf("Les femmes de %d ans conducteurs représentent %f%% des accidents.\n",age, stats*100);
        }

        if(type == 2){//passagers
            stats = chainonage->donnees.infos[8] / total;
            printf("Les femmes de %d ans passagers représentent %f%% des accidents.\n",age, stats*100);
        }

        if(type == 3){//pietons
            stats = chainonage->donnees.infos[6] / total;
            printf("Les femmes de %d ans piétons représentent %f%% des accidents.\n",age, stats*100);
        }
    }

    if(gender == 3){ //tous

        if(type == 0){
            stats = (chainonage->donnees.infos[3] + chainonage->donnees.infos[4]) / total;
            printf("Les hommes et femmes de %d ans représentent %f%% des accidents.\n",age, stats*100);
        }

        if(type == 1){//conducteurs
            stats = (chainonage->donnees.infos[9] + chainonage->donnees.infos[10]) / total;
            printf("Les conducteurs hommes et femmes de %d ans représentent %f%% des accidents.\n",age, stats*100);
        }

        if(type == 2){//passagers
            stats = (chainonage->donnees.infos[7] + chainonage->donnees.infos[8]) / total;
            printf("Les passagers hommes et femmes de %d ans représentent %f%% des accidents.\n",age, stats*100);
        }

        if(type == 3){//pietons
            stats = (chainonage->donnees.infos[5] + chainonage->donnees.infos[6]) / total;
            printf("Les piétons hommes et femmes de %d ans représentent %f%% des accidents.\n",age, stats*100);
        }
    }
}





void interstatistiques(ChaineAge* chainonage,int debutAge,int finAge,int user_type,int gender){
int difference = finAge - DebutAge;
float totalhomme = 0;
float totalfemme = 0;
float tot = 0;
float stats;

float totinth = 0;
float totintf = 0;
float intconducth = 0;
float intconductf = 0;
float intpassagerh = 0;
float intpasssagerf = 0;
float intpietonsh = 0;
float intpietonsf = 0;

ChaineAge* temps1 = chainonage;
ChaineAge* temps2 = chainonage;

while(temp1 != NULL){
        totalhomme += temp->donnees.infos[3];
        totalfemme += temp->donnees.infos[4];
        temp = temp->suivant;
    }
    tot = totalhomme + totalfemme;


    for(int i = 0 ; i< debutAge ; i++){
    temps2 = temps -> suivant;
}


for(int i = 0; i < difference ; i++){
    totinth +=  chainonage -> donnees.infos[3];
    totintf +=  chainonage -> donnees.infos[4];
    intconducth += chainonage -> donnees.infos[9];
    intconductf += chainonage -> donnees.infos[10];
    intpassagerh += chainonage -> donnees.infos[7];
    intpassagerf += chainonage -> donnees.infos[8];
    intpietonsh += chainonage -> donnees.infos[5];
    intpietonsf += chainonage -> donnees.infos[6];
    temps2 = temps2 -> suivant;
}

    if( gender == 1){//tous les hommes dans l'intervalle
                if( user_type == 0){//stats homme dans intervalle représente combien d'accident sur la totalité des accidents
                        stats = totinth / tot;
                        printf("Les hommes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
            else if( user_type == 1){//nbr conducteur hommes dans l'intervalle d'age
                    stats = intconducth / tot;
                    printf("Les conducteur hommes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
            else if( user_type == 2){
                    stats = intpassagerh / tot;
                    printf("Les passagers hommes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAgestats * 100,);
        }
            else if( user_type == 3){
                    stats = intpietonsh / tot;
                    printf("Les piétons hommes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAgestats * 100);
        }  

    
    }
    else if( gender == 2){//toutes les femmes dans l'intervalle
                if( user_type == 0){//stats femme dans intervalle représente combien d'accident sur la totalité des accidents
                        stats = totintf / tot;
                        printf("Les femmes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
            else if( user_type == 1){//nbr conducteur hommes dans l'intervalle d'age
                    stats = intconductf / tot;
                    printf("Les conducteur femmes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
            else if( user_type == 2){
                    stats = intpassagerf / tot;
                    printf("Les passagers femmes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
            else if( user_type == 3){
                    stats = intpietonsf / tot;
                    printf("Les piétons femmes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }  
    }
    else if( gender == 3){
                if( user_type == 0){//stats femme et hommes dans intervalle représente combien d'accident sur la totalité des accidents
                        stats = totintf + totinth / tot;
                        printf("Les hommes et femmes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
            else if( user_type == 1){//nbr conducteur hommes et femmes dans l'intervalle d'age
                    stats = intconductf + intconducth / tot;
                    printf("Les conducteur hommes et femmes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
            else if( user_type == 2){
                    stats = intpassagerf + intpassagerh / tot;
                    printf("Les passagers hommes et femmes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
            else if( user_type == 3){
                    stats = intpietonsf + intpietonh / tot;
                    printf("Les piétons hommes et femmes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }  
    }



}


void AGE_DATA(char* name){
    int verif = 0;
    int verif2 = 0;
    int finAge,debutAge;
    int choix;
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
   
    printf("Veuillez saisir les paramètres voulu : \n");


    printf("Voulez vous les statistiques pour un age précis ou pour un intervalle d'age ( exemple : [5 à 20 ans] )\n");
do{
    printf("age precis : tapez 1\n");
    printf("intervalle d'age : tapez 2\n");

    verif = scanf("%d",&choix);

    if(verif != 1){
        while(getchar() != '\n');
    }

}while(verif != 1 || choix < 1 || choix > 2);
    

if( choix == 1){
        do{
            printf("Saisir l'age voulu : \n");
            verif = scanf("%d",&age);

            if(verif != 1){
                while (getchar() != '\n');
            }
        }while(verif != 1 );
}


if(choix == 2){
    do{
        printf("Saisir l'intervalle voulu : \n");
        printf("Debut de l'intervalle :\n ");
                verif = scanf("%d",&debutAge);
        
        if(verif != 1){
                    while (getchar() != '\n');
                    verif2 = 0; //si le premier ne marche pas recommence direct la boucle (evite les problemes avec le 2e scanf)
        }
        else{
                printf("fin intervalle : \n");
                verif2 = scanf("%d",&finAge);


            if(verif2 != 1){
                    while (getchar() != '\n');
            }
        }
    }while(verif != 1 || verif2 != 1 || debutAge < 0 || finAge < debutAge);

    printf("L'intervalle choisi est alors : %d années à %d annnées",debutAge,finAge);
}


    do {
    printf("Voulez-vous les statistiques pour les hommes : tapez 1, les femmes : tapez 2 ou les deux : tapez 3\n");

    verif = scanf("%d", &gender);

    if (verif != 1) {
        while (getchar() != '\n');//consomme les caractères jusqu'à la fin de la ligne.
    }

} while (verif != 1 || gender < 1 || gender > 3);


    printf("Voulez vous un filtre particulier ? \n");
do{
            printf("Aucun filtre voulu : tapez 0,\n");
        if(gender == 1){
                printf("Uniquement conducteur homme : tapez 1\n");
                printf("Uniquement passager homme : tapez 2\n");
                printf("Uniquement pietons homme : tapez 3\n");
    }
        if(gender == 2){
                printf("Uniquement conducteur femme : tapez 1\n");
                printf("Uniquement passager femme : tapez 2\n");
                printf("Uniquement pietons femme : tapez 3\n");
    }
        if(gender == 3){
                printf("conducteurs hommes et femmes : tapez 1\n");
                printf("passagers hommes et femmes : tapez 2\n");
                printf("pietons hommes et femmes : tapez 3");
    }
    verif = scanf("%d",&user_type);
    
    if(verif != 1){
        while(getchar() != '\n');
    }

}while(verif != 1 || user_type < 0 || user_type > 3);

if(choix == 1){
    
    chainonage = statistiques(chainonage,age,user_type,gender);

}
else if( choix == 2){
    chainonage = interstatistiques(Chainonage,debutAge,finAge,user_type,gender);
}
    return 0;
}

//fonction plusieurs age
//regardez le "autre"
//regarder stats
//liberez memoire
//une seule langue
//separer en plusieurs fichiers




