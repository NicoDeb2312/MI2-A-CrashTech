all:crashTech

main.o : main.c
	gcc -c main.c -o main.o

#--NICOLAS--#
#affichage.o : affichage.c bibliotheque.h 
#	gcc -c affichage.c -o affichage.o
#
#year_data.o : YEAR_DATA.c bibliotheque.h affichage.o
#	gcc -c YEAR_DATA.c -o year_data.o
#
#crashTech: main.o year_data.o affichage.o
#	gcc main.o year_data.o affichage.o -o crashTech
#	rm -f *.o

#--CLEMENT--#
#age_data.o : AGE_DATA.c bibliotheque.h 
#	gcc -c AGE_DATA.c -o age_data.o
#
#crashTech: main.o age_data.o
#	gcc main.o age_data.o -o crashTech
#	rm -f *.o

#--ZAYD--#
crash_data.o : CRASH_DATA.c bibliotheque.h 
	gcc -c CRASH_DATA.c -o crash_data.o

crashTech: main.o crash_data.o
	gcc main.o crash_data.o -o crashTech
	rm -f *.o

clean:
	rm -f *.o