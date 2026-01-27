# Needs to clone raylib repo, run make and make install

t: texture
	./texture

run: main
	./main

main: main.c
	gcc main.c -I/usr/local/include -L/usr/local/lib -lraylib -lm -o main

texture: texture.c
	gcc texture.c -I/usr/local/include -L/usr/local/lib -lraylib -lm -o texture
