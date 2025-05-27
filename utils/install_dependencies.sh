#!/bin/bash

set -e

# Détection OS
OS="$(uname -s)"
echo "🔍 Détection de l'OS : $OS"

# Fonction d'installation selon l'OS
install_ubuntu_deps() {
    echo "📦 Installation des paquets pour Ubuntu/Mint..."
    sudo apt update
    sudo apt install -y libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev pkg-config
    sudo apt install libfreetype6-dev
    sudo apt install libcglm-dev
}

install_macos_deps() {
    if ! command -v brew >/dev/null 2>&1; then
        echo "❌ Homebrew n'est pas installé. Installez-le depuis https://brew.sh/"
        exit 1
    fi
    echo "📦 Installation des paquets pour macOS via Homebrew..."
    brew install sdl2 sdl2_image sdl2_ttf sdl2_mixer pkg-config
    brew install freetype
    brew install cglm

    echo "⚙️ Configuration des chemins pour pkg-config..."
    export PKG_CONFIG_PATH="/opt/homebrew/lib/pkgconfig:/opt/homebrew/share/pkgconfig:/usr/local/lib/pkgconfig:/usr/local/share/pkgconfig:$PKG_CONFIG_PATH"

    # Ajout des CFLAGS et LDFLAGS pour SDL2, freetype et cglm
    export CFLAGS+=" $(pkg-config --cflags sdl2 SDL2_image SDL2_ttf SDL2_mixer freetype2)"
    export LDFLAGS+=" $(pkg-config --libs sdl2 SDL2_image SDL2_ttf SDL2_mixer freetype2)"

    # cglm ne passe pas par pkg-config, il faut juste inclure son chemin d'en-tête si besoin
    export CFLAGS+=" -I$(brew --prefix cglm)/include"
    export LDFLAGS+=" -L$(brew --prefix cglm)/lib"

    echo "ℹ️ Ajoutez ces exports dans votre environnement si nécessaire"
}
check_nixos() {
    echo "📦 Sur NixOS, utilisez un shell.nix ou flakes avec les bons paquets :"
    echo "👉 Exemple :"
    echo '
{
  pkgs ? import <nixpkgs> {}
}:
pkgs.mkShell {
  buildInputs = with pkgs; [
    pkg-config
    SDL2
    SDL2_image
    SDL2_ttf
    SDL2_mixer
  ];
}
'
    exit 0
}

case "$OS" in
    Linux)
        if [ -f "/etc/nixos/configuration.nix" ]; then
            check_nixos
        elif command -v apt >/dev/null 2>&1; then
            install_ubuntu_deps
        else
            echo "❌ Distribution Linux non reconnue. Installez manuellement les libs SDL2."
            exit 1
        fi
        ;;
    Darwin)
        install_macos_deps
        ;;
    *)
        echo "❌ OS non supporté : $OS"
        exit 1
        ;;
esac

echo "✅ Installation des dépendances terminée. Vous pouvez maintenant compiler."

