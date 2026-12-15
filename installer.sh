#!/usr/bin/env bash
# Copyright (C) 2026 Alex (OpenSimWheel)
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
INSTALL_DIR="$HOME/.local/share/OpenSimWheel-FFB"
APP_DIR="$HOME/.local/share/applications"
ICON_DIR="$HOME/.local/share/icons/hicolor/scalable/apps"
DESKTOP_DIR="$(xdg-user-dir DESKTOP 2>/dev/null || echo "$HOME/Desktop")"
[ ! -d "$DESKTOP_DIR" ] && [ -d "$HOME/Scrivania" ] && DESKTOP_DIR="$HOME/Scrivania"

mkdir -p "$INSTALL_DIR" "$APP_DIR" "$ICON_DIR"

if [ -x "$SCRIPT_DIR/build/osw_ffb_control" ]; then
    cp -f "$SCRIPT_DIR/build/osw_ffb_control" "$INSTALL_DIR/osw_ffb_control"
else
    PREBUILT_URL="https://github.com/AltursSimracer/OpenSimWheel-FFB-Control/releases/latest/download/OpenSimWheel-FFB-Control-x86_64.AppImage"
    if command -v curl >/dev/null 2>&1 && curl -fsSL --connect-timeout 6 "$PREBUILT_URL" -o "$INSTALL_DIR/osw_ffb_control"; then
        chmod +x "$INSTALL_DIR/osw_ffb_control"
    else
        cmake -S "$SCRIPT_DIR" -B "$SCRIPT_DIR/build" -DCMAKE_BUILD_TYPE=Release
        cmake --build "$SCRIPT_DIR/build" -j"$(nproc)"
        cp -f "$SCRIPT_DIR/build/osw_ffb_control" "$INSTALL_DIR/osw_ffb_control"
    fi
fi

[ -f "$SCRIPT_DIR/GUIDA_SALVATAGGIO_SETUP.txt" ] && cp -f "$SCRIPT_DIR/GUIDA_SALVATAGGIO_SETUP.txt" "$INSTALL_DIR/" || true
if [ -f "$SCRIPT_DIR/assets/osw_ffb_icon.svg" ]; then
    cp -f "$SCRIPT_DIR/assets/osw_ffb_icon.svg" "$INSTALL_DIR/osw_ffb_icon.svg"
    cp -f "$SCRIPT_DIR/assets/osw_ffb_icon.svg" "$ICON_DIR/opensimwheel-ffb-control.svg"
fi

if [ -d "$SCRIPT_DIR/scripts" ]; then
    NEED_UDEV=0
    for r in 99-opensimwheel-devices.rules; do
        [ -f "$SCRIPT_DIR/scripts/$r" ] && [ ! -f "/etc/udev/rules.d/$r" ] && NEED_UDEV=1
    done
    if [ "$NEED_UDEV" -ne 0 ] && [ -f "$SCRIPT_DIR/scripts/99-opensimwheel-devices.rules" ]; then
        CMD="cp -f '$SCRIPT_DIR/scripts/99-opensimwheel-devices.rules' /etc/udev/rules.d/ && udevadm control --reload-rules && udevadm trigger"
        if [ -n "${DISPLAY:-}${WAYLAND_DISPLAY:-}" ] && command -v pkexec >/dev/null 2>&1; then
            pkexec bash -c "$CMD" || sudo bash -c "$CMD" || true
        else
            sudo bash -c "$CMD" || true
        fi
    fi
fi

DESKTOP_ENTRY="[Desktop Entry]
Version=1.0
Type=Application
Name=OpenSimWheel FFB Control
Comment=Linux Direct Drive & Steering Wheel Force Feedback Manager
Exec=$INSTALL_DIR/osw_ffb_control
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
echo "[OK] OpenSimWheel FFB Control installato con icona ed etichetta corrette!"
