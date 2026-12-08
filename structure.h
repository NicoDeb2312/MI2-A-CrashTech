typedef struct{
    int year;
    int nb_crash;
    int severity[4]; 
}Year;

typedef struct VICTIME{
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