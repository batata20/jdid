all: game

game: main.o functions.o
	gcc -o game main.o functions.o -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

main.o: main.c game.h
	gcc -Wall -g -c main.c

functions.o: functions.c game.h
	gcc -Wall -g -c functions.c

clean:
	rm -f *.o game
