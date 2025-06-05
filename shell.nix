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
    SDL2_mixer
    pkg-config

    pipewire
    dbus
    dbus.lib 
    udev

    # Graphics libraries
    mesa # For OpenGL
    libglvnd # Fournit libGL.so.1
    #vulkan-loader # Uncomment if you intend to use Vulkan
    
    # FreeType for font rendering
    freetype
    freetype.dev
    
    # CGLM for math operations
    cglm
  ];
  
  shellHook = ''
    echo "C development environment loaded"
    export LD_LIBRARY_PATH="${pkgs.libglvnd}/lib:${pkgs.mesa.driverLink}/lib:${pkgs.dbus.lib}/lib:${pkgs.pipewire}/lib:${pkgs.SDL2}/lib:${pkgs.SDL2_image}/lib:${pkgs.SDL2_ttf}/lib:${pkgs.freetype}/lib:${pkgs.udev}/lib:$LD_LIBRARY_PATH"
    export SDL_LOG_PRIORITY=debug # Pour un logging SDL détaillé
    export SDL_RENDER_DRIVER=opengl # Décommentez pour forcer OpenGL
    #export SDL_RENDER_DRIVER=software # Décommentez pour forcer le rendu logiciel (test)
    
    export PKG_CONFIG_PATH="${pkgs.SDL2}/lib/pkgconfig:${pkgs.SDL2_image}/lib/pkgconfig:${pkgs.SDL2_ttf}/lib/pkgconfig:${pkgs.freetype.dev}/lib/pkgconfig:${pkgs.cglm}/lib/pkgconfig:$PKG_CONFIG_PATH"
    
    echo "--- Debugging Info ---"
    echo "LD_LIBRARY_PATH is: $LD_LIBRARY_PATH"
    echo "XDG_RUNTIME_DIR is: $XDG_RUNTIME_DIR"
    echo "DBUS_SESSION_BUS_ADDRESS is: $DBUS_SESSION_BUS_ADDRESS"
    echo "----------------------"
    
    # The pkg-config line is for build time, not strictly needed in shellHook for runtime,
    # but doesn't hurt to see its output when entering the shell.
    pkg-config --cflags --libs sdl2 SDL2_image SDL2_ttf
  '';
}