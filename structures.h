// Définition des structures
typedef struct Annee{
    int annee;
    int nb_accidents;
    int severite[5]; 
}Annee;

typedef struct InfoAge {
    float infos[11];
}InfoAge;

typedef struct ChaineAge{
    int age;
    InfoAge donnees;
    struct ChaineAge* suivant;
}ChaineAge;
