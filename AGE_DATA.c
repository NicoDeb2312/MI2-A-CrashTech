#include "bibliotheque.h"

// Création de la chaine
ChaineAge* creation(int age) {

    ChaineAge* nouveauAge = malloc(sizeof(ChaineAge));

    if (nouveauAge == NULL) {
        printf("Erreur d'allocation mémoire\n");
        exit(1);
    }

    nouveauAge->age = age;

    for (int i = 0; i < 11; i++) {
        nouveauAge->donnees.infos[i] = 0;
    }

    nouveauAge->suivant = NULL;

    return nouveauAge;
}

// Insertion dans la chaine
ChaineAge* insertion(ChaineAge* chainonAge,int age, int typeUsager, int genre) {

    ChaineAge* debut = chainonAge;

    // liste vide -> creation du premier maillon
    if (chainonAge == NULL) {
        chainonAge = creation(age);
        debut = chainonAge;
    }

    else {

        // age existant ?
        while (chainonAge->suivant != NULL && chainonAge->age != age) {
            chainonAge = chainonAge->suivant;
        }

        // Si l'age n'existe pas, on cree un nouveau maillon
        if (chainonAge->age != age) {
            chainonAge->suivant = creation(age);
            chainonAge = chainonAge->suivant;
        }
    }

    if (genre == 1 || genre == 2) {//exclusion des cas autres  (ni homme ni femme)

    // On met les informations dans le tableau
    if (typeUsager == 1) {//conducteur

        chainonAge->donnees.infos[CONDUCTEURS]++;
        if (genre == 1) chainonAge->donnees.infos[CONDUCTEURS_HOMMES]++;
        else if (genre == 2) chainonAge->donnees.infos[CONDUCTEURS_FEMMES]++;

    }

    else if (typeUsager == 2) {//passagers

        chainonAge->donnees.infos[PASSAGERS]++;
        if (genre == 1) chainonAge->donnees.infos[PASSAGERS_HOMMES]++;
        else if (genre == 2) chainonAge->donnees.infos[PASSAGERS_FEMMES]++;

    }

    else if (typeUsager == 3) {//pietons

        chainonAge->donnees.infos[PIETONS]++;
        if (genre == 1) chainonAge->donnees.infos[PIETONS_HOMMES]++;
        else if (genre == 2) chainonAge->donnees.infos[PIETONS_FEMMES]++;

    }
    // Augmente genre pour âge donné
    if (genre == 1) chainonAge->donnees.infos[HOMMES]++;
    else if (genre == 2) chainonAge->donnees.infos[FEMMES]++;

    }
    return debut;
}

// Calcul des statistiques pour un âge
void statistiques(ChaineAge* chainonAge,int age,int type,int genre){

    if(chainonAge == NULL){
        printf("Erreur : liste vide\n");
        return;
    }

    float stats;
    float totalhomme = 0;
    float totalfemme = 0;
    float tot = 0;
    float total = 0;

    ChaineAge* temp = chainonAge;

    while(temp != NULL){
        totalhomme += temp->donnees.infos[HOMMES];
        totalfemme += temp->donnees.infos[FEMMES];
        tot += temp->donnees.infos[HOMMES] + temp->donnees.infos[FEMMES];

        // Totaux par type et par genre de l'âge donné
        if(genre == 1){ // Hommes

            if(type == 1) total += temp->donnees.infos[CONDUCTEURS_HOMMES];
            else if(type == 2) total += temp->donnees.infos[PASSAGERS_HOMMES];
            else if(type == 3) total += temp->donnees.infos[PIETONS_HOMMES];

        }

        else if(genre == 2){ // Femmes
            if(type == 1) total += temp->donnees.infos[CONDUCTEURS_FEMMES];
            else if(type == 2) total += temp->donnees.infos[PASSAGERS_FEMMES];
            else if(type == 3) total += temp->donnees.infos[PIETONS_FEMMES];
        }

        else if(genre == 3){ // Hommes + Femmes
            if(type == 1) total += temp->donnees.infos[CONDUCTEURS_HOMMES] + temp->donnees.infos[CONDUCTEURS_FEMMES];
            else if(type == 2) total += temp->donnees.infos[PASSAGERS_HOMMES] + temp->donnees.infos[PASSAGERS_FEMMES];
            else if(type == 3) total += temp->donnees.infos[PIETONS_HOMMES] + temp->donnees.infos[PIETONS_FEMMES];
        }

        temp = temp->suivant;
    }

    if(type == 0){ // Pas de filtre de type

        if(genre == 1) total = totalhomme;
        else if(genre == 2) total = totalfemme;
        else if(genre == 3) total = tot;

    }

    if(total == 0){
    printf("Aucun individu dans la population sélectionnée.\n");
    return;
}

    // Avance jusqu'à l'âge voulu
    while(chainonAge->age != age){
        chainonAge = chainonAge->suivant;

        if(chainonAge == NULL){
            printf("Erreur : age non trouvé\n");
            return;
        }
    }

    if(genre == 1){ //hommes

        if(type == 0){ //aucun filtre hommes
            // Calcul pourcentage hommes de l'âge étudié sur le total des hommes accidentés
            stats = chainonAge->donnees.infos[HOMMES] / total;
            printf("Les hommes de %d ans représentent %f%% des accident.\n",age, stats*100);
        }

        if(type == 1){ //conducteur
            // Calcul pourcentage hommes conducteurs de l'âge étudié sur le total des hommes accidentés en tant que conducteurs
            stats = chainonAge->donnees.infos[CONDUCTEURS_HOMMES] / total;
            printf("Les hommes de %d ans conducteurs représentent %f%% des accidents.\n",age, stats*100);
        }

        if(type == 2){//passagers
            // Calcul pourcentage hommes passagers de l'âge étudié sur le total des hommes accidentés en tant que passagers
            stats = chainonAge->donnees.infos[PASSAGERS_HOMMES] / total;
            printf("Les hommes de %d ans passagers représentent %f%% des accidents.\n",age, stats*100);
        }

        if(type == 3){//pietons
            // Calcul pourcentage hommes piétons de l'âge étudié sur le total des hommes accidentés en tant que piétons
            stats = chainonAge->donnees.infos[PIETONS_HOMMES] / total;
            printf("Les hommes de %d ans piétons représentent %f%% des accidents.\n",age, stats*100);
        }
    }

    if(genre == 2){ //femmes

        if(type == 0){ //aucun filtre femmes
            // Calcul pourcentage femmes de l'âge étudié sur le total des femmes accidentées
            stats = chainonAge->donnees.infos[FEMMES] / total;
            printf("Les femmes de %d ans représentent %f%% des accidents.\n",age, stats*100);
        }

        if(type == 1){//conducteur
            // Calcul pourcentage femmes conductrices de l'âge étudié sur le total des femmes accidentées en tant que conductrices
            stats = chainonAge->donnees.infos[CONDUCTEURS_FEMMES] / total;
            printf("Les femmes de %d ans conducteurs représentent %f%% des accidents.\n",age, stats*100);
        }

        if(type == 2){//passagers
            // Calcul pourcentage femmes passagères de l'âge étudié sur le total des femmes accidentées en tant que passagères
            stats = chainonAge->donnees.infos[PASSAGERS_FEMMES] / total;
            printf("Les femmes de %d ans passagers représentent %f%% des accidents.\n",age, stats*100);
        }

        if(type == 3){//pietons
            // Calcul pourcentage femmes piétonnes de l'âge étudié sur le total des femmes accidentées en tant que piétonnes
            stats = chainonAge->donnees.infos[PIETONS_FEMMES] / total;
            printf("Les femmes de %d ans piétons représentent %f%% des accidents.\n",age, stats*100);
        }
    }

    if(genre == 3){ //tous

        if(type == 0){ // Aucun filtre
            // Calcul pourcentage de l'âge étudié sur le total des accidentés
            stats = (chainonAge->donnees.infos[HOMMES] + chainonAge->donnees.infos[FEMMES]) / total;
            printf("Les hommes et femmes de %d ans représentent %f%% des accidents.\n",age, stats*100);
        }

        if(type == 1){//conducteurs
            // Calcul pourcentage des conducteurs de l'âge étudié sur le total des accidentés en tant que conducteurs
            stats = (chainonAge->donnees.infos[CONDUCTEURS_HOMMES] + chainonAge->donnees.infos[CONDUCTEURS_FEMMES]) / total;
            printf("Les conducteurs hommes et femmes de %d ans représentent %f%% des accidents.\n",age, stats*100);
        }

        if(type == 2){//passagers
            // Calcul pourcentage passagers de l'âge étudié sur le total des accidentés en tant que passagers
            stats = (chainonAge->donnees.infos[PASSAGERS_HOMMES] + chainonAge->donnees.infos[PASSAGERS_FEMMES]) / total;
            printf("Les passagers hommes et femmes de %d ans représentent %f%% des accidents.\n",age, stats*100);
        }

        if(type == 3){//pietons
            // Calcul pourcentage piétons de l'âge étudié sur le total des accidentés en tant que piétons
            stats = (chainonAge->donnees.infos[PIETONS_HOMMES] + chainonAge->donnees.infos[PIETONS_FEMMES]) / total;
            printf("Les piétons hommes et femmes de %d ans représentent %f%% des accidents.\n",age, stats*100);
        }
    }
}



void interstatistiques(ChaineAge* chainonAge,int debutAge,int finAge,int typeUsager,int genre){

    if(chainonAge == NULL){
        printf("Erreur : liste vide\n");
        return;
    }

    float totalhomme = 0;
    float totalfemme = 0;
    float tot = 0;
    float stats;
    float denominateur = 0;

    float totinth = 0;
    float totintf = 0;
    float intconducth = 0;
    float intconductf = 0;
    float intpassagerh = 0;
    float intpassagerf = 0;
    float intpietonsh = 0;
    float intpietonsf = 0;

    float totalconducth = 0;
    float totalconductf = 0;
    float totalpassagerh = 0;
    float totalpassagerf = 0;
    float totalpietonsh = 0;
    float totalpietonsf = 0;

    ChaineAge* temps1 = chainonAge;
    ChaineAge* temps2 = chainonAge;

    while(temps1 != NULL){
        totalhomme += temps1->donnees.infos[HOMMES];
        totalfemme += temps1->donnees.infos[FEMMES];

        totalconducth += temps1->donnees.infos[CONDUCTEURS_HOMMES];
        totalconductf += temps1->donnees.infos[CONDUCTEURS_FEMMES];
        totalpassagerh += temps1->donnees.infos[PASSAGERS_HOMMES];
        totalpassagerf += temps1->donnees.infos[PASSAGERS_FEMMES];
        totalpietonsh += temps1->donnees.infos[PIETONS_HOMMES];
        totalpietonsf += temps1->donnees.infos[PIETONS_FEMMES];

        temps1 = temps1->suivant;
    }

    tot = totalhomme + totalfemme;

    // Recherche du début de l'intervalle
    while(temps2 != NULL){

        if(temps2->age >= debutAge && temps2->age <= finAge){

            totinth += temps2->donnees.infos[HOMMES];
            totintf += temps2->donnees.infos[FEMMES];
            intconducth += temps2->donnees.infos[CONDUCTEURS_HOMMES];
            intconductf += temps2->donnees.infos[CONDUCTEURS_FEMMES];
            intpassagerh += temps2->donnees.infos[PASSAGERS_HOMMES];
            intpassagerf += temps2->donnees.infos[PASSAGERS_FEMMES];
            intpietonsh += temps2->donnees.infos[PIETONS_HOMMES];
            intpietonsf += temps2->donnees.infos[PIETONS_FEMMES];

            
        }
        temps2 = temps2->suivant;
    }
        // Calcul du dénominateur
    if(genre == 1){
        
        if(typeUsager == 0) denominateur = totalhomme;
        if(typeUsager == 1) denominateur = totalconducth;
        if(typeUsager == 2) denominateur = totalpassagerh;
        if(typeUsager == 3) denominateur = totalpietonsh;
    }

    if(genre == 2){

        if(typeUsager == 0) denominateur = totalfemme;
        if(typeUsager == 1) denominateur = totalconductf;
        if(typeUsager == 2) denominateur = totalpassagerf;
        if(typeUsager == 3) denominateur = totalpietonsf;
    }

    if(genre == 3){

        if(typeUsager == 0) denominateur = tot;
        if(typeUsager == 1) denominateur = totalconducth + totalconductf;
        if(typeUsager == 2) denominateur = totalpassagerh + totalpassagerf;
        if(typeUsager == 3) denominateur = totalpietonsh + totalpietonsf;
    }

    if(denominateur == 0){
        printf("Aucun individu dans la population sélectionnée.\n");
        return;
    }

    if(genre == 1){//tous les hommes dans l'intervalle

        if(typeUsager == 0){
            stats = totinth / denominateur;
            printf("Les hommes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
        else if(typeUsager == 1){
            stats = intconducth / denominateur;
            printf("Les conducteurs hommes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
        else if(typeUsager == 2){
            stats = intpassagerh / denominateur;
            printf("Les passagers hommes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
        else if(typeUsager == 3){
            stats = intpietonsh / denominateur;
            printf("Les piétons hommes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
    }

    else if(genre == 2){//toutes les femmes dans l'intervalle
        if(typeUsager == 0){
            stats = totintf / denominateur;
            printf("Les femmes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
        else if(typeUsager == 1){
            stats = intconductf / denominateur;
            printf("Les conductrices entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
        else if(typeUsager == 2){
            stats = intpassagerf / denominateur;
            printf("Les passagères entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
        else if(typeUsager == 3){
            stats = intpietonsf / denominateur;
            printf("Les piétonnes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
    }

    else if(genre == 3){
        if(typeUsager == 0){
            stats = (totintf + totinth) / denominateur;
            printf("Les hommes et femmes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
        else if(typeUsager == 1){
            stats = (intconductf + intconducth) / denominateur;
            printf("Les conducteurs hommes et femmes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
        else if(typeUsager == 2){
            stats = (intpassagerf + intpassagerh) / denominateur;
            printf("Les passagers hommes et femmes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
        else if(typeUsager == 3){
            stats = (intpietonsf + intpietonsh) / denominateur;
            printf("Les piétons hommes et femmes entre %d et %d ans représentent %f des accidents.\n",debutAge,finAge,stats * 100);
        }
    }
}


void libererAgeListe(ChaineAge* chainonAge){

    ChaineAge* temp;

    while(chainonAge != NULL){
        temp = chainonAge;
        chainonAge = chainonAge->suivant;
        free(temp);
    }
}





void AGE_DATA(char* nom){
    FILE* f;
    char ligne[85];

    f = fopen(nom, "r");

    if(f == NULL){
        printf("Erreur : fichier introuvable\n");
        return;
    }

    int verif = 0;
    int verif2 = 0;
    int finAge,debutAge;
    int choix;
    ChaineAge* chainonAge = NULL;
    int num = 0;
    int age,typeUsager,genre,naissance,anneeAccident;

    while(fgets(ligne, 85, f) != NULL){
        num++;
        if(num !=1){
            if(sscanf(ligne, "%d;%*d;%*d;%*d;%d;%*d;%d;%d;%*d",&anneeAccident, &typeUsager, &genre, &naissance)!=4){
                printf("Ligne %d non valide!\n", num);
            }
            else{
                age = anneeAccident - naissance;
                chainonAge = insertion(chainonAge,age,typeUsager,genre);
            }
        }
    }
    fclose(f); 
    if(chainonAge == NULL){
        printf("Problème fichier.\n");
        return;
    }



    printf("Veuillez saisir les paramètres voulu : \n");


    printf("Voulez vous les statistiques pour un age précis ou pour un intervalle d'age ( exemple : [5 à 20 ans] )\n");
    
    do{
        printf("age precis : tapez 1\n");
        printf("intervalle d'age : tapez 2\n");

        verif = scanf("%d",&choix);
        viderBuffer();

    }while(verif != 1 || choix < 1 || choix > 2);
        

    if( choix == 1){
            do{
                printf("Saisir l'age voulu : \n");
                verif = scanf("%d",&age);
                viderBuffer();
            }while(verif != 1 || age < 0);
    }


    if(choix == 2){
        do{
            printf("Saisir l'intervalle voulu : \n");
            printf("Debut de l'intervalle :\n ");
                    verif = scanf("%d",&debutAge);
                    viderBuffer();
            if(verif != 1) verif2 = 0; //si le premier ne marche pas recommence direct la boucle (evite les problemes avec le 2e scanf)
            else{
                    printf("fin intervalle : \n");
                    verif2 = scanf("%d",&finAge);
                    viderBuffer();
            }
        }while(verif != 1 || verif2 != 1 || debutAge < 0 || finAge < debutAge);

        printf("L'intervalle choisi est alors : %d années à %d annnées",debutAge,finAge);
    }


    do {
        printf("Voulez-vous les statistiques pour les hommes : tapez 1, les femmes : tapez 2 ou les deux : tapez 3\n");

        verif = scanf("%d", &genre);
        viderBuffer();

    } while (verif != 1 || genre < 1 || genre > 3);


    printf("Voulez vous un filtre particulier ? \n");
    do{
                printf("Aucun filtre voulu : tapez 0,\n");
            if(genre == 1){
                    printf("Uniquement conducteur homme : tapez 1\n");
                    printf("Uniquement passager homme : tapez 2\n");
                    printf("Uniquement pietons homme : tapez 3\n");
        }
            if(genre == 2){
                    printf("Uniquement conducteur femme : tapez 1\n");
                    printf("Uniquement passager femme : tapez 2\n");
                    printf("Uniquement pietons femme : tapez 3\n");
        }
            if(genre == 3){
                    printf("conducteurs hommes et femmes : tapez 1\n");
                    printf("passagers hommes et femmes : tapez 2\n");
                    printf("pietons hommes et femmes : tapez 3");
        }
        verif = scanf("%d",&typeUsager);
        viderBuffer();
        if(verif != 1){
            while(getchar() != '\n');
        }

    }while(verif != 1 || typeUsager < 0 || typeUsager > 3);

    if(choix == 1) statistiques(chainonAge,age,typeUsager,genre);

    else if( choix == 2) interstatistiques(chainonAge,debutAge,finAge,typeUsager,genre);
    printf("Appuyer sur │ENTRER│ pour quitter ...\n");
    attendreRetour();
    libererAgeListe(chainonAge);

    return;   
}