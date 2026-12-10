#include <stdio.h>
#include <stdlib.h>

typedef struct CRASH{
    long long cle;
    int equilibre;
    VEHICULE* tete_vec;
    struct CRASH* fg;
    struct CRASH* fd;
}CRASH;


int max(int x,int y) {
	if(x>y) return x;
	return y;
}
int min(int x,int y) {
	if(x<y) return x;
	return y;
}
CRASH* rotationGauche(CRASH* pA) {
	if(pA==NULL) return NULL;
	CRASH* pivot = pA->fd;
	pA->fd = pivot->fg;
	pivot->fg = pA;

	int eq_pA = pA->equilibre;
	int eq_pivot = pivot->equilibre;

	pA->equilibre = pA->equilibre - max(eq_pivot,0) - 1;
	pivot->equilibre = min(min(eq_pA - 2,eq_pA + eq_pivot - 2),eq_pivot - 1 );

	pA = pivot;
	return pA;
}

CRASH* rotationDroite(CRASH* pA) {
	if(pA==NULL) return NULL;
	CRASH* pivot = pA->fg;
	pA->fg = pivot->fd;
	pivot->fd = pA;

	int eq_pA = pA->equilibre;
	int eq_pivot = pivot->equilibre;

	pA->equilibre = pA->equilibre - min(eq_pivot,0) + 1;
	pivot->equilibre = max(max(eq_pA + 2,eq_pA + eq_pivot + 2),eq_pivot + 1 );
	pA = pivot;
	return pA;
}

CRASH* doubleRotationGauche(CRASH* pA) {
	if(pA==NULL) return NULL;
	pA = rotationDroite(pA);
	return rotationGauche(pA);
}
CRASH* doubleRotationDroite(CRASH* pA) {
	if(pA==NULL) return NULL;
	pA = rotationGauche(pA);
	return rotationDroite(pA);
}
CRASH* equilibrerAVL(CRASH* pA) {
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

