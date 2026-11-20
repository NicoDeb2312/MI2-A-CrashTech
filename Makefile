all:crashTech

main.o : main.c
	gcc -c main.c -o main.o

#newGame.o : newGame.c libraries.h structures.h newGame.h
#	gcc -c newGame.c -o newGame.o

crashTech: main.o
	gcc main.o -o crashTech
	rm -f *.o

clean:
	rm -f *.o