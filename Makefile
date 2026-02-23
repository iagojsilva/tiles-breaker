# Needs to clone raylib repo, run make and make install

wasm:
	emcc -o ./web/index.html main.c -Os -Wall ./raylib-5.6-dev/lib/libraylib-wasm.a -I. -I./raylib-5.6-dev/include -L. -L./raylib-5.6-dev/lib -s USE_GLFW=3 -s ASYNCIFY --shell-file ./web/minshell.html -DPLATFORM_WEB --preload-file ./assets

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

