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
    sudo apt instal libsqlite3-dev
}

install_fedora_deps() {
    echo "📦 Installation des paquets pour Fedora"
    sudo dnf install -y SDL2-devel
    sudo dnf install -y SDL2_image-devel
    sudo dnf install -y SDL2_ttf-devel
    sudo dnf install -y SDL2_mixer-devel
    sudo dnf install -y freetype-devel
    sudo dnf install -y sqlite-devel
    sudo dnf install -y ncurses-devel
    sudo dnf install -y libasan
    sudo dnf install -y pkgconf-pkg-config
    echo "✅ Installation terminée"
    echo "🔧 Installation manuelle de la librairie CGLM via github"
    CURRENT_DIR=.
    TMP_DIR="temp/cglm"
    git clone --depth=1 https://github.com/recp/cglm.git "$TMP_DIR"
    mkdir -p "$TMP_DIR/build"
    cd "$TMP_DIR/build"
    cmake ..
    make
    sudo make install
    echo "🧹 Nettoyage..."
    cd "$CURRENT_DIR"
    rm -rf "temp/"
    echo "✅ CGLM installée avec succès"
    #!/bin/bash

    # Ajout de la librairie libasan au path de manière permanente
    echo "Ajout du chemin vers la librairie au path"
    # Répertoire à ajouter
    LIB_DIR="/usr/local/lib64"
    EXPORT_LINE="export LD_LIBRARY_PATH=${LIB_DIR}:\$LD_LIBRARY_PATH"

    # Détection du shell
    USER_SHELL=$(basename "$SHELL")

    # Fichier de configuration selon le shell
    case "$USER_SHELL" in
        bash)
            CONFIG_FILE="$HOME/.bashrc"
            ;;
        zsh)
            CONFIG_FILE="$HOME/.zshrc"
            ;;
        fish)
            CONFIG_FILE="$HOME/.config/fish/config.fish"
            EXPORT_LINE="set -x LD_LIBRARY_PATH ${LIB_DIR} \$LD_LIBRARY_PATH"
            ;;
        *)
            echo "⚠️ Shell non reconnu : $USER_SHELL. Ajoute manuellement $EXPORT_LINE à ton fichier de config."
            exit 1
            ;;
    esac

    # Évite les doublons
    if ! grep -Fxq "$EXPORT_LINE" "$CONFIG_FILE"; then
        echo "$EXPORT_LINE" >> "$CONFIG_FILE"
        echo "✅ Chemin $LIB_DIR ajouté à $CONFIG_FILE"
    else
        echo "ℹ️ Le chemin $LIB_DIR est déjà présent dans $CONFIG_FILE"
    fi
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
    brew install sqlite3

    echo "⚙️ Configuration des chemins pour pkg-config..."
    export PKG_CONFIG_PATH="/opt/homebrew/lib/pkgconfig:/opt/homebrew/share/pkgconfig:/usr/local/lib/pkgconfig:/usr/local/share/pkgconfig:$PKG_CONFIG_PATH"

    # Ajout des CFLAGS et LDFLAGS pour SDL2, freetype et cglm
    export CFLAGS+=" $(pkg-config --cflags sdl2 SDL2_image SDL2_ttf SDL2_mixer freetype2)"
    export LDFLAGS+=" $(pkg-config --libs sdl2 SDL2_image SDL2_ttf SDL2_mixer freetype2)"

    # Ajout des flags pour sqlite3
    export CFLAGS="-I$(brew --prefix sqlite3)/include"
    export LDFLAGS="-L$(brew --prefix sqlite3)/lib"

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
            echo "🐧 NixOS détécté"
            check_nixos
        elif command -v apt >/dev/null 2>&1; then
            echo "🐧 Ubuntu détecté"
            install_ubuntu_deps
        elif command -v dnf>/dev/null 2>&1; then
            echo "🐧 Fedora détécté"
            install_fedora_deps 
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

