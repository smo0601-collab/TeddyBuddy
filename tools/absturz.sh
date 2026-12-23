#!/usr/bin/env bash
# Übersetzt Absturzadressen aus dem Fehlerprotokoll ("[Absturz] A 42012345 ...") in Datei und Zeile.
# Aufruf: tools/absturz.sh TeddyBuddy_debug_vX.Y.Z.elf 42012345 4201abcd ...
# Die .elf-Datei muss zur Firmware passen: "Bau" im Protokoll = Anfang ihrer SHA-256-Summe.
set -eu
ELF=$1; shift
echo "Bau: $(sha256sum "$ELF" | cut -c1-8)"
A2L=$(find ~/.arduino15 -name 'riscv32-esp-elf-addr2line' 2>/dev/null | head -1)
[ -n "$A2L" ] || { echo "riscv32-esp-elf-addr2line fehlt (ESP32-Core mit arduino-cli installieren)"; exit 1; }
for a in "$@"; do "$A2L" -pfiaCe "$ELF" "0x${a#0x}"; done
