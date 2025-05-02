{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  buildInputs = with pkgs; [
    # C compiler and build tools
    gcc
    gnumake
    ncurses
    
    # SQLite dependency
    sqlite
    sqlite.dev
    
    # Debugging tools
    gdb
    valgrind

    # SDL
    SDL2
    SDL2.dev
    SDL2_image
    SDL2_ttf
    pkg-config
  ];
  
  shellHook = ''
    echo "C development environment loaded with SQLite support"
    echo "Run 'make' to build your project"
    echo "Run 'make test' to run tests"
  '';
}