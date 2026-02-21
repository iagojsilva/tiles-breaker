# Needs to clone raylib repo, run make and make install

run: main
	./main

main: main.c
	gcc -g -O0 main.c -I./raylib-5.6-dev/include -L./raylib-5.6-dev/lib  -framework OpenGL -framework Cocoa -framework IOKit -lraylib -lm -o main

t: texture
	./texture

texture: texture.c
	gcc texture.c -I/usr/local/include -L/usr/local/lib -lraylib -lm -o texture

run-da: da
	./da

da: da.c
	gcc da.c -o da

