#ifndef STRUCTURES_H
#define STRUCTURES_H


typedef struct Year{
    int year;
    int nb_crash;
    int severity[4]; 
}Year;

typedef struct InfoAge {
    float infos[11];
}InfoAge;

typedef struct ChaineAge{
    int age;
    InfoAge donnees;
    struct ChaineAge* suivant;
}ChaineAge;


void freeAgeList(ChaineAge* chainonage);

#endif