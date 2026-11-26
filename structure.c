
typedef struct AGE {
    int age;

    int nbPietons;
    int nbPassagers;
    int nbConducteurs;

    int nbHommes;
    int nbFemmes;

    struct AGE* suivant;
} Age;

typedef struct YEAR{
    int year;
    int nb_crash;
    int severity[4]; 
} YEAR;