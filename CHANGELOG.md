# Changelog

Alle Versionen von TeddyBuddy. Die neueste steht oben.

## v1.5.0

- **Neues Uhr-Design „Baustelle“:** eine Segment-Uhr, an der kleine Bauarbeiter mit Leitern arbeiten. Vor dem Minutenwechsel nehmen sie die Segmente ab,
  die nicht mehr gebraucht werden, danach hängen sie die neuen auf. Abgenommene Segmente werden wiederverwendet, übrige tragen sie weg.
  Dazwischen fährt eine Schubkarre durch, und es gibt eine Kaffeepause.
- API: `style=8` bzw. `clock_style=8`; `7` bleibt „Wechselnd“.

## v1.4.1

**Spruch des Tages**
- Läuft jetzt genau zur eingestellten Anfangszeit und dann im gewählten Abstand ab dort (bisher: Abstand ab der letzten Anzeige).
- Behoben: Er fiel aus, wenn TeddyBuddy eingeschlafen war (*Schlaf nach …*) oder der automatische Emotions-Wechsel im Durchlauf lief.
- Behoben: Nach dem Ändern der Zeiten kam er am selben Tag oft nicht mehr, weil er schon als gezeigt galt.
- Das Dashboard zeigt, wann er das nächste Mal läuft und was ihn gerade aufhält (z. B. Ruhemodus). Ausgelassene Termine stehen mit Grund im Protokoll.
- Nach einem Neustart läuft er nicht mehr doppelt.

**Fehlerprotokoll**
- Zu jedem Eintrag: Zustand (Anzeige, Laufzeit, freier Speicher, WLAN-Signal, Firmware), bei Wiederholungen auch das erste Mal, und eine kurze Erklärung.
- Längere Meldungen; Netzfehler im Klartext; „wieder verbunden nach …“ steht mit dabei.
- Absturzbericht mit den letzten vier Meldungen und dem letzten Dashboard-Aufruf.
- Falsche Passwörter werden je Adresse gezählt. Neue Warnung, wenn die Uhrzeit fehlt.
- Vorhandene Einträge bleiben beim Update erhalten.

## v1.4.0

- **Gesichter für besondere Tage:** Weihnachten (Mütze und Schnee), Silvester & Neujahr (Feuerwerk, in der letzten Stunde Countdown, danach die Jahreszahl),
  Advent (Kerzen je nach Adventssonntag), Valentinstag, Karneval, Ostern, Muttertag, Halloween und zwei Geburtstage.
- Sie erscheinen nur im jeweiligen Zeitraum anstelle des Ruhegesichts. Unter *Gesicht → Besondere Tage* lassen sich Zeiträume ändern, Tage abschalten und
  alle Gesichter ansehen. Bewegliche Tage (Advent, Karneval, Ostern, Muttertag) berechnet TeddyBuddy selbst.
- API: `/api/fest`, Einstellungen `fest` und `fest_mode`, Status-Feld `fest`.

## v1.3.0

- **Wettervorhersage:** neue Info-Folie mit 4 Tagen (heute und die nächsten drei): Symbol, Höchst-/Tiefstwert und Regenwahrscheinlichkeit.
  Sie kommt beim Durchtippen direkt nach dem Wetter und lässt sich unter *Anzeige → Info-Folien* abschalten.
- Die Vorhersage steht auch auf der Startseite des Dashboards, mit einem Knopf, der sie direkt auf dem Display zeigt.
- API: `/api/forecast`, Status-Feld `forecast`, Einstellung `sl_forecast`; USB-Befehl `vorhersage`.

## v1.2.1

- **Display-Erkennung verbessert:** Manche 1,3"-Displays melden denselben Statuswert wie ein 0,96"-Display. TeddyBuddy prüft jetzt zusätzlich, ob sich der
  Bildspeicher zurücklesen lässt; das kann nur der SH1106 der meisten 1,3"-Displays.
- Bei automatischer Erkennung nennt das Dashboard den **Chip** und die dazu übliche Größe, denn die Größe selbst lässt sich nicht messen.
- **Testbild** unter *Anzeige*: Fehlt eine Rahmenlinie, ist der andere Display-Typ richtig.

## v1.2.0

- **Online-Update:** TeddyBuddy sucht selbst auf GitHub nach neuen Versionen (täglich, abschaltbar) und installiert sie im Dashboard unter
  **System → Firmware-Update per WLAN** auf Knopfdruck. Die Verbindung zu GitHub wird anhand der Zertifikate geprüft, und abgebrochene Downloads werden fortgesetzt.
- Auf der Startseite erscheint ein Hinweis, wenn es eine neue Version gibt.
- API: `/api/update/check`, `/api/update/online`; Status-Feld `new_fw`, Einstellung `upd_auto`.

## v1.1.2

- **Absturz behoben** (`assert failed: udp_new_ip_type`): Er konnte nach dem Verbinden oder nach einem WLAN-Abbruch auftreten, wenn der Wetter-, Sprit- oder
  Verbindungstest eine Adresse nachschlug, während gerade die Uhrzeit abgefragt wurde. Ursache ist ein Fehler im ESP32-Core; TeddyBuddy umgeht die
  betroffene Funktion jetzt. Betroffen waren alle Versionen bis v1.1.1.

## v1.1.1

**WLAN**
- **Sendeleistung einstellbar** (Dashboard → *WLAN*): niedrig wie bisher, mittel oder hoch. Klappt die Verbindung damit nicht, wird wieder niedrig gesendet.
- Bei mehreren Routern oder Repeatern mit gleichem Namen nimmt TeddyBuddy beim Verbinden den stärksten.
- Abbrüche stehen mit Grund in Klartext und letzter Signalstärke im Protokoll.
- Wetter: nach einem Aussetzer neuer Versuch nach 1 Minute statt nach 15; gemeldet wird erst der dritte Fehlschlag in Folge.

**Abstürze**
- Das Fehlerprotokoll nennt nach einem Absturz Task, Grund und Programmadressen. Mit der `debug`-Datei des Releases und `tools/absturz.sh`
  lassen sie sich in Quelltextzeilen übersetzen.
- Laufzeit und freier Speicher stimmen jetzt auch bei Abstürzen direkt nach dem Start (bisher stand dort 0).
- Vorsorglich mehr Stapelspeicher, und der erste Wetterabruf startet erst 5 s nach dem Verbinden.

**Sonstiges**
- Einstreuungen des eigenen Summers in den Touch-Sensor sind erwartet und stehen nicht mehr als Warnung im Protokoll.

## v1.1.0

**Start & Verbindung**
- Die Firmware wird im Flash-Modus **DIO** gebaut, der mit allen Boards funktioniert. (Hier stand zunächst, der alte Modus QIO sei die Ursache für
  dunkel bleibende Boards. Das hat sich nicht bestätigt: v1.0.2 lief auf dem betroffenen Board.)
- **Läuft auch ohne Display:** Ein loses oder falsch gestecktes Display bremst nicht mehr alles aus. WLAN und Dashboard starten trotzdem, und das
  Display wird erkannt, sobald es wieder da ist.
- **Display-Typ wird automatisch erkannt** (1,3" SH1106 / 0,96" SSD1306), weiterhin fest einstellbar. Die getrennte 0,96"-Datei entfällt.
- **Falsches WLAN-Passwort:** Klappen neue Zugangsdaten nicht, bleibt das Setup-WLAN mit Hinweis offen, statt offline zu gehen.
- USB-Befehle `wlan <Name>;<Passwort>` und `oled auto`; `status` zeigt auch Display und WLAN.

**Dashboard**
- **Live-Bild:** zeigt, was TeddyBuddy gerade auf dem Display hat.
- **Echte Bärengesichter** auf den Emotions-Kacheln statt Emojis.
- **Bauchplatten:** Platte antippen, und TeddyBuddy zeigt im Leerlauf dazu passende Launen.
- **Sichern & Wiederherstellen** von Einstellungen, Sprüchen, Weckern und Terminen.

**Sicherheit**
- Fremde Webseiten können TeddyBuddy nicht mehr über den Browser steuern oder auslesen (`WEB_CORS` in `config.h`).
- `/api/restart`, `/api/portal` und `/api/reset` nur noch per POST.

**Entwicklung**
- Jeder Push wird im ESP32-C3-Emulator gestartet und geprüft (`tools/starttest.sh`). Flash-Seite für GitHub Pages vorbereitet (`flasher/`).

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
