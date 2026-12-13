#!/usr/bin/env bash
# Copyright (C) 2026 Alex (OpenSimWheel)
# SPDX-License-Identifier: GPL-3.0-or-later
set -e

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
    PREBUILT_URL="https://https://github.comAltursSimracer/OpenSimWheel-FFB-Control/releases/latest/download/OpenSimWheel-FFB-Control-x86_64.AppImage"
    if command -v curl >/dev/null 2>&1 && curl -fsSL --connect-timeout 6 "$PREBUILT_URL" -o "$INSTALL_DIR/osw_ffb_control"; then
        chmod +x "$INSTALL_DIR/osw_ffb_control"
    else
        cmake -S "$SCRIPT_DIR" -B "$SCRIPT_DIR/build" -DCMAKE_BUILD_TYPE=Release
        cmake --build "$SCRIPT_DIR/build" -j$(nproc)
        cp -f "$SCRIPT_DIR/build/osw_ffb_control" "$INSTALL_DIR/osw_ffb_control"
    fi
fi

[ -f "$SCRIPT_DIR/assets/osw_ffb_icon.svg" ] && cp -f "$SCRIPT_DIR/assets/osw_ffb_icon.svg" "$INSTALL_DIR/osw_ffb_icon.svg" && cp -f "$SCRIPT_DIR/assets/osw_ffb_icon.svg" "$ICON_DIR/opensimwheel-ffb-control.svg"
[ -f "$SCRIPT_DIR/assets/osw_ffb_icon.png" ] && cp -f "$SCRIPT_DIR/assets/osw_ffb_icon.png" "$INSTALL_DIR/osw_ffb_icon.png"

if [ -d "$SCRIPT_DIR/scripts" ]; then
    NEED_UDEV=0
    for r in 99-opensimwheel.rules 98-pxn-vd10-pidff.rules; do
        [ -f "$SCRIPT_DIR/scripts/$r" ] && [ ! -f "/etc/udev/rules.d/$r" ] && NEED_UDEV=1
    done
    if [ "$NEED_UDEV" -ne 0 ]; then
        CMD="install -m 644 '$SCRIPT_DIR/scripts/99-opensimwheel.rules' /etc/udev/rules.d/ && install -m 644 '$SCRIPT_DIR/scripts/98-pxn-vd10-pidff.rules' /etc/udev/rules.d/ && udevadm control --reload-rules && udevadm trigger --subsystem-match=input --subsystem-match=hidraw"
        if [ -n "${DISPLAY:-}${WAYLAND_DISPLAY:-}" ] && command -v pkexec >/dev/null 2>&1; then
            pkexec bash -c "$CMD" || sudo bash -c "$CMD" || true
        else
            sudo bash -c "$CMD" || true
        fi
    fi
fi

DESKTOP_ENTRY="[Desktop Entry]
Type=Application
Name=OpenSimWheel FFB Control
Comment=Linux Direct Drive & Steering Wheel Force Feedback Manager
Exec=$INSTALL_DIR/osw_ffb_control
Icon=$INSTALL_DIR/osw_ffb_icon.svg
Terminal=false
Categories=Game;Utility;"

printf "%s\n" "$DESKTOP_ENTRY" > "$APP_DIR/opensimwheel-ffb-control.desktop"
chmod +x "$APP_DIR/opensimwheel-ffb-control.desktop"
if [ -d "$DESKTOP_DIR" ]; then
    printf "%s\n" "$DESKTOP_ENTRY" > "$DESKTOP_DIR/OpenSimWheel FFB Control.desktop"
    chmod +x "$DESKTOP_DIR/OpenSimWheel FFB Control.desktop"
    command -v gio >/dev/null 2>&1 && gio set "$DESKTOP_DIR/OpenSimWheel FFB Control.desktop" metadata::trusted true 2>/dev/null || true
fi
echo "[OK] OpenSimWheel FFB Control installato con icona stile OSW!"
