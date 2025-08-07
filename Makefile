build:
	gcc --std=c99 ./src/*c -lSDL2 -o raycast;

debug:
	gcc --std=c99 ./src/*c -lSDL2 -g -O0 -o raycast;

run:
	./raycast;

clean:
	rm ./raycast
