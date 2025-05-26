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
}

install_macos_deps() {
    if ! command -v brew >/dev/null 2>&1; then
        echo "❌ Homebrew n'est pas installé. Installe-le depuis https://brew.sh/"
        exit 1
    fi
    echo "📦 Installation des paquets pour macOS via Homebrew..."
    brew install sdl2 sdl2_image sdl2_ttf sdl2_mixer pkg-config

    echo "⚙️ Configuration des chemins pour pkg-config..."
    export PKG_CONFIG_PATH="/opt/homebrew/lib/pkgconfig:/opt/homebrew/share/pkgconfig:/usr/local/lib/pkgconfig:/usr/local/share/pkgconfig:$PKG_CONFIG_PATH"
    export CFLAGS+=" $(pkg-config --cflags SDL2 SDL2_image SDL2_ttf SDL2_mixer)"
    export LDFLAGS+=" $(pkg-config --libs SDL2 SDL2_image SDL2_ttf SDL2_mixer)"

    echo "ℹ️ N'oublie pas d'ajouter ces exports dans ton environnement si nécessaire."
}
check_nixos() {
    echo "📦 Sur NixOS, utilise un shell.nix ou flakes avec les bons paquets :"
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
            echo "❌ Distribution Linux non reconnue. Installe manuellement les libs SDL2."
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

echo "✅ Installation des dépendances terminée. Tu peux maintenant compiler ton projet avec make."

echo "Lancement de autogen.sh pour installer la librairie de fonts..."

(
    cd ../thirdparty/freetype-2.13.3/ && ./autogen.sh
)|| {
    echo "Échec de l'exécution de autogen.sh"
    exit 1
}