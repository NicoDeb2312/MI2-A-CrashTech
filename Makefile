all:crashTech

main.o : main.c
	gcc -c main.c -o main.o

affichage.o : affichage.c bibliotheque.h 
	gcc -c affichage.c -o affichage.o

year_data.o : YEAR_DATA.c bibliotheque.h affichage.o
	gcc -c YEAR_DATA.c -o year_data.o

age_data.o : AGE_DATA.c bibliotheque.h  affichage.o
	gcc -c AGE_DATA.c -o age_data.o

crash_data.o : CRASH_DATA.c bibliotheque.h affichage.o
	gcc -c CRASH_DATA.c -o crash_data.o

place_du_mort.o : PLACE_DU_MORT.c bibliotheque.h affichage.o
	gcc -c PLACE_DU_MORT.c -o place_du_mort.o

crashTech: main.o year_data.o affichage.o age_data.o crash_data.o place_du_mort.o
	gcc main.o year_data.o affichage.o age_data.o crash_data.o place_du_mort.o -o crashTech
	rm -f *.o

clean:
	rm -f *.o