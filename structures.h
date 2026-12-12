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

typedef struct VICTIME{
    int emplacement;
    int type;
    int genre;
    int age;
    int gravite;
    struct VICTIME* suivant;
}VICTIME;

typedef struct VEHICULE{
    int vehicule_id;
    int ttype;
    VICTIME* tete_vic;
    struct VEHICULE* suivant;
}VEHICULE;

typedef struct CRASH{
    long long cle;
    int equilibre;
    VEHICULE* tete_vec;
    struct CRASH* fg;
    struct CRASH* fd;
}CRASH;