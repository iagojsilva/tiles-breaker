# Needs to clone raylib repo, run make and make install

.PHONY: run

run: main
	./main

phases: phases.c
	gcc -o phases phases.c

android: wasm
	cargo tauri android build

wasm: main.c phases.c
	emcc -o ./web/index.html main.c phases.c -Os -Wall ./raylib-5.6-dev/lib/libraylib-wasm.a -I. -I./raylib-5.6-dev/include -L. -L./raylib-5.6-dev/lib -s USE_GLFW=3 -s ASYNCIFY --shell-file ./web/minshell.html -DPLATFORM_WEB --preload-file ./assets

main: main.c phases.c
	gcc -g -O0 main.c phases.c -I./raylib-5.6-dev/include -L./raylib-5.6-dev/lib  -framework OpenGL -framework Cocoa -framework IOKit -lraylib -lm -o main

