typedef struct Year{
    int year;
    int nb_crash;
    int severity[5]; 
}Year;

typedef struct InfoAge {
    float infos[11];
}InfoAge;

typedef struct ChaineAge{
    int age;
    InfoAge donnees;
    struct ChaineAge* suivant;
}ChaineAge;
