#!/usr/bin/env bash
# Copyright (C) 2026 Alex (OpenSimWheel)
# SPDX-License-Identifier: GPL-3.0-or-later
set -e
ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cmake -S "$ROOT_DIR" -B "$ROOT_DIR/build" -DCMAKE_BUILD_TYPE=Release >/dev/null
cmake --build "$ROOT_DIR/build" -j$(nproc)
echo "[OK] Verifica compilazione OpenSimWheel FFB Control superata al 100%!"
