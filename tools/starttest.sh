#!/usr/bin/env bash
# Starttest: bootet eine Firmware (Komplett-Datei, gebaut mit -DSTARTTEST und Meldungen über UART) im ESP32-C3-Emulator von Espressif.
# Aufruf: tools/starttest.sh firmware.bin
set -u
FW=$1; DIR=${QEMU_DIR:-/tmp/qemu-esp}; TAG=esp-develop-9.2.2-20250817; VER=esp_develop_9.2.2_20250817
if [ ! -x "$DIR/qemu/bin/qemu-system-riscv32" ]; then
  mkdir -p "$DIR"
  curl -fsSL "https://github.com/espressif/qemu/releases/download/$TAG/qemu-riscv32-softmmu-${VER}-x86_64-linux-gnu.tar.xz" | tar xJ -C "$DIR"
fi
# Der Emulator meldet gelegentlich einen "Interrupt wdt timeout", auch bei einem leeren Sketch und umso öfter, je mehr der Rechner
# zu tun hat. Passiert das vor dem absichtlichen Absturz, wird wiederholt (höchstens 5 Versuche); alle anderen Fehler zählen sofort.
for try in 1 2 3 4 5; do
cp "$FW" /tmp/starttest.bin
timeout 60 "$DIR/qemu/bin/qemu-system-riscv32" -nographic -machine esp32c3 \
  -drive file=/tmp/starttest.bin,if=mtd,format=raw -serial mon:stdio 2>&1 </dev/null | tr -d '\r' | grep -av '^$' > /tmp/starttest.full || true
sed '/^\[Test\] Absturz ausloesen/,$d' /tmp/starttest.full | grep -aq 'Interrupt wdt timeout' || break
echo "Versuch $try: Emulator-Aussetzer (Interrupt wdt), wiederhole"
done
# Am Ende stürzt die Testfirmware absichtlich ab: davor muss alles sauber laufen, danach muss die Absturzstelle im Protokoll stehen
sed '/^\[Test\] Absturz ausloesen/,$d' /tmp/starttest.full | head -400 > /tmp/starttest.log
sed -n '/^\[Test\] Absturz ausloesen/,$p' /tmp/starttest.full | head -120 > /tmp/starttest.crash
head -60 /tmp/starttest.log | cut -c1-200
fail=0
need() { grep -aqF "$1" /tmp/starttest.log && echo "OK      $1" || { echo "FEHLT   $1"; fail=1; }; }
bad()  { grep -aqE "$1" /tmp/starttest.log && { echo "FEHLER  $1"; fail=1; }; }
need "[Start] TeddyBuddy"
need "[OLED] kein Display gefunden"          # im Emulator hängt keins dran: muss trotzdem weiterlaufen
n=$(sed -n 's/^\[Test\] \([0-9]*\) Durch.*/\1/p' /tmp/starttest.log | sort -n | head -1)
if [ "${n:-0}" -ge 200 ]; then echo "OK      Hauptschleife läuft flüssig (mind. $n Durchläufe je 5 s, ohne Display)"; else echo "FEHLT   Hauptschleife hängt (${n:-0})"; fail=1; fi
[ "$(grep -ac '^\[Test\]' /tmp/starttest.log)" -ge 6 ] || { echo "FEHLT   Dauerlauf"; fail=1; }
bad "assert failed|Guru Meditation|abort\(\)|stack overflow"
echo "--- nach dem absichtlichen Absturz ---"; cut -c1-160 /tmp/starttest.crash | head -70
grep -aqE '\[Absturz\] (Stelle|früherer) in loopTask' /tmp/starttest.crash && grep -aq '\[Absturz\] A 4' /tmp/starttest.crash && echo "OK      Absturzstelle wird gemeldet" || { echo "FEHLT   Absturzstelle"; fail=1; }
grep -aqE '\[Absturz\] .* davor: ' /tmp/starttest.crash && echo "OK      Meldungen vor dem Absturz im Bericht" || { echo "FEHLT   Meldungen vor dem Absturz"; fail=1; }
# Absturz? Adressen in Zeilennummern übersetzen (ELF als 2. Parameter)
A2L=$(find ~/.arduino15 -name 'riscv32-esp-elf-addr2line' 2>/dev/null | head -1)
if [ $fail = 1 ] && [ -n "${2:-}" ] && [ -n "$A2L" ]; then
  echo "--- Aufrufkette (Näherung aus dem Stapel) ---"
  grep -aoE '0x4(2|0)[0-9a-f]{6}' /tmp/starttest.full | head -120 | awk '!s[$0]++' | head -60 | xargs "$A2L" -pfaCe "$2" | grep -v '??' | cut -c1-190
fi
exit $fail
