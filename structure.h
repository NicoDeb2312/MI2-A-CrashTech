typedef struct{
    int year;
    int nb_crash;
    int severity[4]; 
}Year;

typedef struct Victime{
    int type;
    int genre;
    int age;
    int gravite;
    struct Victime* suivant;
}Victime;

typedef struct Vehicle{
    int vehicle_id;
    int purpose;
    Victime tete_vic;
    struct Vehicle* suivant;
}Vehicle;

typedef struct CRASH{
    int cle;
    Vehicle tete_vec;
    struct CRASH* fg;
    struct CRASH* fd;
}CRASH;