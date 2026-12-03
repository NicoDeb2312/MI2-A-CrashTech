typedef struct InfoAge {
    int infos[11];
} Age;

typedef struct ChaineAge{
    int age;
    InfoAge info;
    struct ChaineAge* next;
}ChaineAge;

typedef struct YEAR{
    int year;
    int nb_crash;
    int severity[4]; 
} YEAR;