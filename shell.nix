{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  buildInputs = [
    pkgs.gcc
    pkgs.xorg.libX11.dev
    pkgs.xorg.libXcursor
    pkgs.xorg.libXrandr
    pkgs.xorg.libXinerama
    pkgs.xorg.libXi
    pkgs.libGL
    pkgs.pkg-config  
    pkgs.xorg.libXxf86vm 
    pkgs.libxkbcommon 
    pkgs.wayland
  ];

  shellHooks = ''
    alias b="gcc -I raylib/src -Wl,-rpath=raylib/src -L raylib/src -lraylib main.c -o main"
    alias br="b && ./main"
  '';
}
