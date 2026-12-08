all:crashTech

main.o : main.c
	gcc -c main.c -o main.o

#--NICOLAS--#
display.o : display.c libraries.h 
	gcc -c display.c -o display.o

year_data.o : YEAR_DATA.c libraries.h display.o
	gcc -c YEAR_DATA.c -o year_data.o

crashTech: main.o year_data.o display.o
	gcc main.o year_data.o display.o -o crashTech
	rm -f *.o

#--CLEMENT--#
#age_data.o : AGE_DATA.c libraries.h 
#	gcc -c AGE_DATA.c -o age_data.o
#
#crashTech: main.o age_data.o
#	gcc main.o age_data.o -o crashTech
#	rm -f *.o

#--ZAYD--#
#crash_data.o : CRASH_DATA.c libraries.h 
#	gcc -c CRASH_DATA.c -o crash_data.o
#
#crashTech: main.o crash_data.o
#	gcc main.o crash_data.o -o crashTech
#	rm -f *.o

clean:
	rm -f *.o