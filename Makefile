all: crashTech

main.o: main.c
	gcc -c main.c -o main.o

year_data.o: YEAR_DATA.c libraries.h year_data.h structure.h
	gcc -c YEAR_DATA.c -o year_data.o

liste.o: liste.c libraries.h structure.h
	gcc -c liste.c -o liste.o

crashTech: main.o year_data.o liste.o
	gcc main.o year_data.o liste.o -o crashTech

clean:
	rm -f *.o crashTech