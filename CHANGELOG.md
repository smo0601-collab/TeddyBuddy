# Changelog

Alle Versionen von TeddyBuddy. Die neueste steht oben.

## v1.0.2

- **Neue Web-Oberfläche im Bären-Look:** helles Pastell-Design (Creme, Mint, Flieder) mit automatischem Nachtmodus,
  runde Schrift, weiche Karten, Navigation als Pillen mit Symbolen, Emotionen als große Kacheln.
- Bärenkopf als Logo (mit Blinzeln) und als Browser-Icon.
- Einrichtungsseite neu formuliert („Hallo, ich bin TeddyBuddy!“), Fußzeile mit Firmware-Version.
- Funktionen, Adressen und API sind unverändert.

## v1.0.1

- **Display-Größe ohne WLAN umschalten:** neuer USB-Befehl `oled 0.96` / `oled 1.3` (speichert und startet neu),
  `oled` zeigt den aktuellen Typ. Geht z. B. im ESP Web Tool unter *Console*.
- Zusätzliche Komplett-Firmware **`TeddyBuddy_full_v1.0.1_0.96zoll.bin`** mit 0,96" als Standard.
- Standard-Display beim ersten Start in `config.h` einstellbar (`DEFAULT_OLED`).
- README: Abschnitt „Display-Größe nachträglich ändern“.

## v1.0.0

Erste Version als eigenständiges Projekt, entstanden aus PCBuddy v1.14.1.

- **Bärengesicht:** kleine ovale Augen mit größerem Abstand, Bärennase und ein Mund passend zu jeder Emotion
  („ω“-Lächeln, breites Lächeln, traurig, streng, Kussmund, Lachmund, Wellenmund). Die Schnauze bewegt sich beim
  Umherschauen leicht mit.
- **Bäckchen** bei fröhlich, verliebt, Herzchen und Kuss.
- Schlafgesicht und Startbild als Bär. Alle 21 Emotionen und ihre API-Namen sind geblieben.
- **Eigenständig:** Gerätename `teddybuddy.local`, Setup-WLAN `TeddyBuddy-Setup`, eigener Einstellungsspeicher
  (`teddybuddy`, `teddyerr`) und eigene Firmware-Dateien `TeddyBuddy_full_…` / `TeddyBuddy_update_…`.
  Läuft unabhängig von PCBuddy; ein Board mit PCBuddy startet nach dem Flashen mit frischen Einstellungen.
- **1,3"-Display ist Standard**, weil der Bär dafür gebaut ist. 0,96" lässt sich im Setup wählen.
- Dashboard im Bären-Look (Logo mit Ohren, Mint als Akzentfarbe).
- Firmware wird von GitHub Actions gebaut; das Release mit Komplett- und Update-Datei entsteht automatisch.
