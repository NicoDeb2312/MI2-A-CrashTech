#include <stdio.h>
#include <stdlib.h>

typedef struct Arbre {
	int n;
	struct Arbre* fg;
	struct Arbre* fd;
	int equilibre;
} Arbre;

typedef Arbre* pArbre;

pArbre creerAVL(int a) {
	pArbre newArbre = malloc(sizeof(Arbre));
	if(newArbre==NULL) exit(1);
	newArbre->n = a;
	newArbre->fg = NULL;
	newArbre->fd = NULL;
	newArbre->equilibre = 0;
	return newArbre;
}
int max(int x,int y) {
	if(x>y) return x;
	return y;
}
int min(int x,int y) {
	if(x<y) return x;
	return y;
}
pArbre rotationGauche(pArbre pA) {
	if(pA==NULL) return NULL;
	pArbre pivot = pA->fd;
	pA->fd = pivot->fg;
	pivot->fg = pA;

	int eq_pA = pA->equilibre;
	int eq_pivot = pivot->equilibre;

	pA->equilibre = pA->equilibre - max(eq_pivot,0) - 1;
	pivot->equilibre = min(min(eq_pA - 2,eq_pA + eq_pivot - 2),eq_pivot - 1 );

	pA = pivot;
	return pA;
}

pArbre rotationDroite(pArbre pA) {
	if(pA==NULL) return NULL;
	pArbre pivot = pA->fg;
	pA->fg = pivot->fd;
	pivot->fd = pA;

	int eq_pA = pA->equilibre;
	int eq_pivot = pivot->equilibre;

	pA->equilibre = pA->equilibre - min(eq_pivot,0) + 1;
	pivot->equilibre = max(max(eq_pA + 2,eq_pA + eq_pivot + 2),eq_pivot + 1 );
	pA = pivot;
	return pA;
}

pArbre ajouterFG(pArbre pA, int a) {
	if(pA==NULL) return NULL;
	pA->fg = creerAVL(a);
	return pA;
}
pArbre ajouterFD(pArbre pA, int a) {
	if(pA==NULL) return NULL;
	pA->fd = creerAVL(a);
	return pA;
}

pArbre doubleRotationGauche(pArbre pA) {
	if(pA==NULL) return NULL;
	pA = rotationDroite(pA);
	return rotationGauche(pA);
}
pArbre doubleRotationDroite(pArbre pA) {
	if(pA==NULL) return NULL;
	pA = rotationGauche(pA);
	return rotationDroite(pA);
}
pArbre equilibrerAVL(pArbre pA) {
	if(pA==NULL) return NULL;

	if(pA->equilibre >=2) {
		if(pA->fd->equilibre>=0) return rotationGauche(pA);
		return doubleRotationGauche(pA);
	}
	if(pA->equilibre <= -2) {
		if(pA->fg->equilibre<=0) return rotationDroite(pA);
		return doubleRotationDroite(pA);
	}
	return pA;
}

pArbre insererAVL(pArbre pA, int e, int* h) {
	if(pA==NULL) {
		*h = 1;
		return creerAVL(e);
	}

	if(e < pA->n) {
		return pA->fg = insererAVL(pA->fg,e,h);
		*h = -(*h);
	}
	else return pA->fd = insererAVL(pA->fd,e,h);

	if(h!=0) {
		pA->equilibre = pA->equilibre + *h;
		pA = equilibrerAVL(pA);
		if(pA->equilibre==0)*h = 0;
		else *h = 1;
	}

	return pA;
}
pArbre suppMin(pArbre pA, int* h, int* min){
    if(pA->fg==NULL){
        pArbre temp = pA;
        *min = pA->n;
        pA = pA->fd;
        free(temp);
        *h = -1;
        return pA;
    }
    
    pA->fg  =suppMin(pA->fg, h, min);
    *h = -(*h);
    
    if(*h!=0){
        pA->equilibre+= *h;
        pA= equilibrerAVL(pA);
        if(pA->equilibre==0) *h=0;
        else *h=1;
    }
    return pA;   
}

pArbre suppAVL(pArbre pA, int e, int* h) {
	if(pA==NULL){
	    *h = 0;
	    return pA;
	}

	if(e < pA->n){ 
	    return pA->fg = suppAVL(pA->fg, e, h);
	    *h = -(*h);
	}
	else if(e > pA->n) return pA->fd = suppAVL(pA->fd, e, h);
	
	else {
		if(pA->fg==NULL) {
			pArbre temp = pA->fd;
			free(pA);
			*h = -1;
			return temp;
		}
        else if(pA->fd==NULL){
            pArbre temp = pA->fg;
            free(pA);
            *h = -1;
            return temp;
        }
        pA->fd = suppMin(pA->fd, h, &(pA->n));
	}
	if(*h!=0){
        pA->equilibre+= *h;
        pA= equilibrerAVL(pA);
        if(pA->equilibre==0) *h=0;
        else *h=1;
    }
	return pA;
}
void traiter(pArbre pA) {
	if(pA==NULL) return;
	printf("%d ", pA->n);
}

void parcoursPrefixe(pArbre pA) {
	if(pA==NULL) return;
	traiter(pA);
	parcoursPrefixe(pA->fg);
	parcoursPrefixe(pA->fd);
}
void parcoursInfixe(pArbre pA) {
	if(pA==NULL) return;
	parcoursInfixe(pA->fg);
	traiter(pA);
	parcoursInfixe(pA->fd);

}
void parcoursPostfixe(pArbre pA) {
	if(pA==NULL) return;
	parcoursPostfixe(pA->fg);
	parcoursPostfixe(pA->fd);
	traiter(pA);
}




int main() {
	pArbre pA1 = creerAVL(1);
	pA1 = ajouterFD(pA1,2);
	pA1->fd = ajouterFD(pA1->fd,3);
	parcoursPostfixe(pA1);
	printf("\n");
	pA1 = rotationGauche(pA1);
	parcoursPostfixe(pA1);
	return 0;
}
