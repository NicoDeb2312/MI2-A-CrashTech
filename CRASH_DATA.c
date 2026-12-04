#include "libraries.h"

creerVictime(int type, int genre, int age, int gravite){
    Victime* New = malloc(sizeof(Victime));
    if(New = NULL) exit(1);
    New->type = type;
    New->genre = genre;
    New->age = age;
    New->gravite = gravite;
    New->suivant = NULL;
    return New;
}

creerVehicle(int vehicle_id, int purpose, Victime* tete_vic){
    Vehicle* New = malloc(sizeof(Vehicle));
    if(New = NULL) exit(2);
    New->vehicle_id = vehicle_id;
    New->purpose = purpose;
    New->tete_vic = tete_vic;
    New->suivant = NULL;
    return New;
}

creerCRASH(int cle, Vehicle* tete_vec, int age, int gravite){
    Victime* New = malloc(sizeof(Vehicule));
    if(New = NULL) exit(3);
    New->cle = cle;
    New->tete_vec = tete_vec;
    New->fg = NULL;
    New->fd = NULL;
    return New;
}
