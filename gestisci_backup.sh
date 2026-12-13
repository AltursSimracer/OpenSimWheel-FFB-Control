#!/usr/bin/env bash
# Copyright (C) 2026 Alex (OpenSimWheel)
# SPDX-License-Identifier: GPL-3.0-or-later
set -e
ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
VAULT_DIR="$HOME/.local/share/OpenSimWheel-FFB-Vault"
mkdir -p "$VAULT_DIR"

case "${1:-seal}" in
  seal)
    read -s -p "Inserisci PIN per sigillare il backup FFB Control: " PIN; echo ""
    [ -z "$PIN" ] && { echo "PIN vuoto, annullato."; exit 1; }
    tar -C "$ROOT_DIR" --exclude='build' --exclude='.git' -czf - . | openssl enc -aes-256-cbc -pbkdf2 -salt -pass pass:"$PIN" -out "$VAULT_DIR/osw_ffb_golden.enc"
    echo "[OK] Backup cifrato sigillato in $VAULT_DIR/osw_ffb_golden.enc"
    ;;
  restore)
    read -s -p "Inserisci PIN per ripristinare FFB Control: " PIN; echo ""
    openssl enc -d -aes-256-cbc -pbkdf2 -pass pass:"$PIN" -in "$VAULT_DIR/osw_ffb_golden.enc" | tar -C "$ROOT_DIR" -xzf -
    echo "[OK] Ripristino completato!"
    ;;
  *)
    echo "Uso: ./gestisci_backup.sh [seal|restore]"
    ;;
esac
