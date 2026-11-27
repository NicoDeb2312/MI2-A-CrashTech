all:crashTech

main.o : main.c
	gcc -c main.c -o main.o

year_data.o : YEAR_DATA.c libraries.h year_data.h
	gcc -c YEAR_DATA.c -o year_data.o

crashTech: main.o year_data.o
	gcc main.o year_data.o -o crashTech
	rm -f *.o

clean:
	rm -f *.o