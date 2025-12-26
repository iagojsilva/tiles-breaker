# Needs to clone raylib repo, run make and make install
build:
	gcc main.c -I/usr/local/include -L/usr/local/lib -lraylib -lm -o main
