# Needs to clone raylib repo, run make and make install

.PHONY: run

run: main
	./main

phases: phases.c
	gcc -o phases phases.c

android: wasm
	cargo tauri android build

wasm-serve: wasm
	python3 -m http.server 8080 --directory ./web

wasm: main.c phases.c
	emcc -o ./web/index.html main.c phases.c -Os -Wall ./raylib-5.6-dev/lib/libraylib-wasm.a -I. -I./raylib-5.6-dev/include -L. -L./raylib-5.6-dev/lib -s USE_GLFW=3 -s ASYNCIFY -s WASM=1 -gsource-map -s ASSERTIONS=2 -s SAFE_HEAP=1 -s STACK_OVERFLOW_CHECK=1 --shell-file ./web/minshell.html -DPLATFORM_WEB --preload-file ./assets  --source-map-base http://localhost:8081/

main: main.c phases.c
	gcc -g -O0 main.c phases.c -I./raylib-5.6-dev/include -L./raylib-5.6-dev/lib  -framework OpenGL -framework Cocoa -framework IOKit -lraylib -lm -o main

