#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
INSTALL_DIR="$HOME/.local/share/OpenSimWheel-FFB"
APP_DIR="$HOME/.local/share/applications"
ICON_DIR="$HOME/.local/share/icons/hicolor/scalable/apps"
DESKTOP_DIR="$(xdg-user-dir DESKTOP 2>/dev/null || echo "$HOME/Desktop")"
[ ! -d "$DESKTOP_DIR" ] && [ -d "$HOME/Scrivania" ] && DESKTOP_DIR="$HOME/Scrivania"

mkdir -p "$INSTALL_DIR" "$APP_DIR" "$ICON_DIR"

# Compila se necessario e copia il nuovo binario locale
cmake --build "$SCRIPT_DIR/build" -j"$(nproc)"
BIN_SRC="$SCRIPT_DIR/build/opensimwheel_ffb_control"
[ ! -x "$BIN_SRC" ] && BIN_SRC="$SCRIPT_DIR/build/osw_ffb_control"

cp -f "$BIN_SRC" "$INSTALL_DIR/opensimwheel_ffb_control"
chmod +x "$INSTALL_DIR/opensimwheel_ffb_control"

# Copia eventuali script helper e profile.ini (solo se non già presente nella cartella installata)
[ -f "$SCRIPT_DIR/auto_centro_hw.py" ] && cp -f "$SCRIPT_DIR/auto_centro_hw.py" "$INSTALL_DIR/"
[ -f "$SCRIPT_DIR/GUIDA_SALVATAGGIO_SETUP.txt" ] && cp -f "$SCRIPT_DIR/GUIDA_SALVATAGGIO_SETUP.txt" "$INSTALL_DIR/"
if [ ! -f "$INSTALL_DIR/profile.ini" ] && [ -f "$SCRIPT_DIR/profile.ini" ]; then
    cp -f "$SCRIPT_DIR/profile.ini" "$INSTALL_DIR/profile.ini"
fi

if [ -f "$SCRIPT_DIR/assets/osw_ffb_icon.svg" ]; then
    cp -f "$SCRIPT_DIR/assets/osw_ffb_icon.svg" "$INSTALL_DIR/osw_ffb_icon.svg"
    cp -f "$SCRIPT_DIR/assets/osw_ffb_icon.svg" "$ICON_DIR/opensimwheel-ffb-control.svg"
fi

DESKTOP_ENTRY="[Desktop Entry]
Version=1.0
Type=Application
Name=OpenSimWheel FFB Control
Comment=Linux Direct Drive & Steering Wheel Force Feedback Manager
Path=$INSTALL_DIR
Exec=$INSTALL_DIR/opensimwheel_ffb_control
Icon=opensimwheel-ffb-control
Terminal=false
Categories=Game;Utility;
StartupNotify=true"

printf "%s\n" "$DESKTOP_ENTRY" > "$APP_DIR/opensimwheel-ffb-control.desktop"
chmod +x "$APP_DIR/opensimwheel-ffb-control.desktop"

if [ -d "$DESKTOP_DIR" ]; then
    printf "%s\n" "$DESKTOP_ENTRY" > "$DESKTOP_DIR/OpenSimWheel_FFB_Control.desktop"
    chmod +x "$DESKTOP_DIR/OpenSimWheel_FFB_Control.desktop"
    command -v gio >/dev/null 2>&1 && gio set "$DESKTOP_DIR/OpenSimWheel_FFB_Control.desktop" metadata::trusted true 2>/dev/null || true
fi

gtk-update-icon-cache -f -t "$HOME/.local/share/icons/hicolor" 2>/dev/null || true
update-desktop-database "$APP_DIR" 2>/dev/null || true
command -v kbuildsycoca6 >/dev/null 2>&1 && kbuildsycoca6 --noincremental 2>/dev/null || true

echo "[OK] Installazione locale su Fedora aggiornata con successo in $INSTALL_DIR!"
