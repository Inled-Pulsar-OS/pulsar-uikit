#!/bin/bash
# Pulsar OS - pulsar-uikit asset preparer: builds libuikit and stages it (library, headers, CMake package).
set -euo pipefail
STAGE_DIR="$(realpath -m "${1:?usage: prepare-assets.sh <staging-dir>}")"
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
WORK_DIR="$(mktemp -d)"
trap 'rm -rf "$WORK_DIR"' EXIT

cmake -S "$SCRIPT_DIR" -B "$WORK_DIR/build" -G Ninja \
    -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr -DCMAKE_INSTALL_LIBDIR=lib \
    -DUIKIT_BUILD_APPS=OFF -DUIKIT_BUILD_TESTS=OFF -DUIKIT_USE_SYSTEM_DEPS=ON -Wno-dev
cmake --build "$WORK_DIR/build" -j"$(nproc)"
DESTDIR="$STAGE_DIR" cmake --install "$WORK_DIR/build"
install -Dm644 "$SCRIPT_DIR/LICENSE" "$STAGE_DIR/usr/share/licenses/pulsar-uikit/LICENSE"
install -Dm644 "$SCRIPT_DIR/LICENSES/GPL-3.0.txt" "$STAGE_DIR/usr/share/licenses/pulsar-uikit/GPL-3.0.txt"
install -Dm644 "$SCRIPT_DIR/assets/fonts/Inter-LICENSE.txt" "$STAGE_DIR/usr/share/licenses/pulsar-uikit/INTER-LICENSE.txt"
install -Dm644 "$SCRIPT_DIR/third_party/mygo/LICENSE" "$STAGE_DIR/usr/share/licenses/pulsar-uikit/MYGO-LICENSE"
# Debian copyright file (also harmless on Arch)
install -d "$STAGE_DIR/usr/share/doc/pulsar-uikit"
cat > "$STAGE_DIR/usr/share/doc/pulsar-uikit/copyright" <<'EOC'
Format: https://www.debian.org/doc/packaging-manuals/copyright-format/1.0/
Upstream-Name: pulsar-uikit
Source: https://github.com/Inled-Pulsar-OS/pulsar-uikit

Files: *
Copyright: 2024-2026 Inled Group & Jaime Gonzalez Herraiz
License: LicenseRef-MIT-INLED
 MIT-INLED, full text in /usr/share/licenses/pulsar-uikit/LICENSE and https://license.inled.es

Files: third_party/ionicons/* src/widgets/ionicons_data.inc
Copyright: 2015-present Ionic
License: MIT
 See /usr/share/licenses/pulsar-uikit/IONICONS-LICENSE

Files: assets/fonts/*
Copyright: 2016 The Inter Project Authors
License: OFL-1.1
 See /usr/share/licenses/pulsar-uikit/INTER-LICENSE.txt

Comment: the toolkit started as a fork of Forma / Mayonnaise (GPL-3.0, /usr/share/licenses/pulsar-uikit/GPL-3.0.txt);
 see /usr/share/licenses/pulsar-uikit/NOTICE.
EOC
install -Dm644 "$SCRIPT_DIR/NOTICE" "$STAGE_DIR/usr/share/licenses/pulsar-uikit/NOTICE"
install -Dm644 "$SCRIPT_DIR/third_party/ionicons/LICENSE" "$STAGE_DIR/usr/share/licenses/pulsar-uikit/IONICONS-LICENSE"
echo "pulsar-uikit prepared in staging."
