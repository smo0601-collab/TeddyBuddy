# TeddyBuddy – Bären-Begleiter für ESP32-C3 SuperMini

<p align="center">
  <img src="docs/img/emotions.gif" alt="TeddyBuddy zeigt sein Bärengesicht mit verschiedenen Emotionen" width="430">
</p>

**TeddyBuddy** ist die Firmware für den 3D-gedruckten Bären mit Display im Gesicht und wechselbarer Bauchplatte.
Er zeigt ein animiertes **Bärengesicht** mit Augen, Nase, Mund und Bäckchen, reagiert auf Berührung, zeigt die Uhrzeit
(in 7 verspielten Designs), Wetter und Nachrichten, weckt dich, erinnert an Termine und lässt sich komplett über eine
Web-Oberfläche im Heimnetz steuern. Auch Firmware-Updates gehen per WLAN.

- **Board:** ESP32-C3 SuperMini
- **Display:** 1,3" OLED SH1106 (Standard im Bären) **oder** 0,96" OLED SSD1306 (128×64, I²C), wird automatisch erkannt
- **Sprache der Oberfläche:** Deutsch

TeddyBuddy ist ein **eigenständiges Projekt**, entstanden aus [PCBuddy](https://github.com/smo0601-collab/BUDDY) v1.14.1.
Er hat einen eigenen Gerätenamen (`teddybuddy.local`), ein eigenes Setup-WLAN (`TeddyBuddy-Setup`), einen eigenen
Einstellungsspeicher und eigene Firmware-Dateien. Beide Projekte stören sich nicht und werden getrennt weiterentwickelt.

---

## Inhalt

- [Das Bärengesicht](#das-bärengesicht)
- [Weitere Funktionen](#weitere-funktionen)
- [Teileliste](#teileliste)
- [Verdrahtung](#verdrahtung)
- [Installation](#installation)
- [Ersteinrichtung](#ersteinrichtung)
- [Bedienung am Gerät](#bedienung-am-gerät)
- [Web-Dashboard](#web-dashboard)
- [Firmware-Update per WLAN](#firmware-update-per-wlan)
- [Steuerung per HTTP-API und USB](#steuerung-per-http-api-und-usb)
- [Fehlersuche](#fehlersuche)
- [Projektaufbau](#projektaufbau)
- [Änderungen](#änderungen) · [Lizenz](#lizenz)

---

## Das Bärengesicht

<img src="docs/img/emotions.png" alt="Alle 21 Emotionen und das Schlafgesicht als Bär" width="760">

Das Gesicht ist auf das Sichtfenster des Bären abgestimmt:

- **Augen:** klein und oval, weiter auseinander, mit Blinzeln und Umherschauen
- **Nase und Mund:** jede Emotion hat ihren passenden Mund – „ω“-Lächeln, breites Lächeln, traurig, streng, Kussmund,
  offener Lachmund, Wellenmund. Die Schnauze bewegt sich beim Umherschauen leicht mit.
- **Bäckchen:** bei fröhlich, verliebt, Herzchen und Kuss
- **Schlafgesicht** und **Startbild** ebenfalls als Bär

Alle 21 Emotionen sind geblieben, auch ihre Namen in der API (`neutral`, `cute`, `laugh`, `love` …).
Die Bilder oben stammen aus der echten Firmware: Die Zeichenfunktionen wurden mit der U8g2-Bibliothek am PC gerendert,
Pixel für Pixel wie auf dem OLED.

---

## Weitere Funktionen

| Bereich | Was TeddyBuddy kann |
|---|---|
| **Auto-Wechsel** | Emotionen laufen von selbst durch, als Durchlauf oder ab und zu im Leerlauf. Welche dabei sind, ist wählbar. |
| **Besondere Tage** | eigene Gesichter zu Advent, Weihnachten, Silvester & Neujahr, Valentinstag, Karneval, Ostern, Muttertag, Halloween und zwei Geburtstagen; Zeiträume einstellbar |
| **Touch** | Tippen, Doppeltipp, 3× Tippen, langes Drücken (TTP223, oben im Kopf des Bären) |
| **Bewegung** (optional) | mit Neigungssensor: Schütteln macht ihn wütend, langsames Schaukeln gibt ein „Uh“-Gesicht |
| **8 Uhr-Designs** | Pac-Man, Fallende Blöcke, Schlange, Raumschiff, Katze, Klappzahlen, Tischtennis, Baustelle – oder jede Stunde ein anderes |
| **Wecker** | bis zu 8 Wecker mit Wochentagen, eigenem Gesicht, eigener Melodie, Vibration und Schlummern |
| **Termine** | bis zu 20 Termine, einmalig oder wiederholt (Geburtstage), Erinnerung vorher |
| **Info-Folien** | Wetter und 4-Tage-Vorhersage (Open-Meteo, ohne API-Key), Spritpreise E5/E10, Uhr, nächste Wecker & Termine, Spruch des Tages, WLAN, IP, Firmware |
| **Text** | Lauftext oder stehender Text, mit Umlauten, ß, €, ° |
| **Ruhemodus** | nach Zeitplan oder per 3× Tippen: gedimmt, ohne Ton, mit Schlafgesicht, Uhr oder Display aus |
| **Web-Dashboard** | alles einstellbar im Browser, fürs Handy optimiert |
| **Update per WLAN** | findet neue Versionen selbst und installiert sie auf Knopfdruck; auch `.bin`-Datei im Dashboard hochladen oder per Arduino IDE über das Netzwerk |
| **Live-Bild** | das Dashboard zeigt, was gerade auf dem Display zu sehen ist |
| **Bauchplatten** | Platte im Dashboard antippen, und TeddyBuddy zeigt im Leerlauf dazu passende Launen |
| **Sicherung** | Einstellungen, Sprüche, Wecker und Termine als Datei sichern und wiederherstellen |
| **API** | jede Aktion per HTTP oder USB-Seriell, z. B. für Skripte, Stream Deck oder Home Assistant |

<img src="docs/img/pacman-clock.gif" alt="Pac-Man-Uhr" width="300"> <img src="docs/img/uhr-katze.gif" alt="Katzen-Uhr" width="300"> <img src="docs/img/uhr-baustelle.gif" alt="Baustellen-Uhr" width="300">

---

## Teileliste

| Teil | Hinweis |
|---|---|
| ESP32-C3 SuperMini | mit USB-C, 4 MB Flash, Stiftleisten angelötet |
| OLED 128×64 I²C | **1,3" (SH1106), Platine 35,4 × 33,5 mm** – passt in den Bären. 0,96" (SSD1306) geht mit Adapter. |
| TTP223 Touch-Sensor | kleines Modul mit Digitalausgang |
| Dupont-Kabel | Buchse-Buchse, 7–10 cm, dazu 2 Y-Kabel für 3V3 und GND |
| optional | passiver Piezo-Buzzer, Vibrationsmotor (über Transistor), Neigungssensor SW-520D / SW-18010P |

Buzzer, Motor und Neigungssensor sind optional. Ohne sie läuft alles, nur eben ohne Ton, Vibration und Schütteln.
Fehlt ein Teil dauerhaft, kann der Pin in `config.h` auf `-1` gesetzt werden.

---

## Verdrahtung

<img src="docs/img/verdrahtung.svg" alt="Schaltplan" width="900">

| Bauteil | Pin am Bauteil | ESP32-C3 SuperMini |
|---|---|---|
| OLED (beide Typen) | VCC / GND | 3V3 / GND |
| | SDA | **GPIO 8** |
| | SCL | **GPIO 9** |
| Touch TTP223 | VCC / GND | 3V3 / GND |
| | I/O | **GPIO 7** |
| Passiver Buzzer (optional) | + / − | **GPIO 5** / GND |
| Vibrationsmotor (optional) | über NPN-Transistor | **GPIO 10** → 1 kΩ → Basis |
| Neigungssensor (optional) | Pin 1 / Pin 2 | **GPIO 1** / GND (interner Pull-up) |

> [!WARNING]
> - Immer nach dem **Aufdruck auf der Platine** stecken, nicht nach der Position. Bei manchen 1,3"-Modulen sind
>   **VCC und GND vertauscht**. Vor dem Anschließen prüfen und USB abziehen!
> - Den **Vibrationsmotor nie direkt** an einen GPIO hängen, sondern über einen Transistor mit Freilaufdiode.

Alle Pins und Zeiten lassen sich in [`TeddyBuddy/config.h`](TeddyBuddy/config.h) ändern.

---

## Installation

### Variante A: Fertige Firmware flashen (ohne Arduino IDE)

1. Aus dem [**neuesten Release**](../../releases/latest) die Datei **`TeddyBuddy_full_vX.Y.Z.bin`** herunterladen
2. Das [**ESP Web Tool**](https://espressif.github.io/esptool-js/) in Chrome oder Edge öffnen und den ESP32-C3 per USB-C anschließen
3. **Connect** → Port wählen → **Erase Flash** → bei *Flash Address* **`0x0`** eintragen, Datei wählen → **Program**
4. Fertig: Nach dem Neustart erscheint das WLAN **`TeddyBuddy-Setup`**

Die Firmware wird bei jeder neuen Version automatisch von GitHub Actions gebaut (siehe
[`.github/workflows/build.yml`](.github/workflows/build.yml)). Per Kommandozeile:
`esptool.py --chip esp32c3 write_flash 0x0 TeddyBuddy_full_vX.Y.Z.bin`.

> [!NOTE]
> War vorher **PCBuddy** auf dem Board, startet TeddyBuddy mit eigenen, leeren Einstellungen und richtet sich neu ein.
> Mit *Erase Flash* ist der alte Speicher ganz weg.

### Variante B: Selbst kompilieren mit der Arduino IDE (2.x)

1. **Boardverwalter:** „esp32“ von Espressif, Version **3.x** installieren
2. **Bibliotheksverwalter:** **U8g2** (von oliver) installieren
3. Dieses Repository herunterladen (*Code → Download ZIP*) und **`TeddyBuddy/TeddyBuddy.ino`** öffnen
4. Unter **Werkzeuge** einstellen:

   | Einstellung | Wert |
   |---|---|
   | Board | **ESP32C3 Dev Module** |
   | USB CDC On Boot | **Enabled** |
   | Partition Scheme | **Minimal SPIFFS (1.9MB APP with OTA/128KB SPIFFS)** |
   | Flash Size | 4MB |
   | Flash Mode | **DIO** |

5. Per USB hochladen. Klappt das nicht: **BOOT** gedrückt halten, kurz **RESET**, BOOT loslassen.

> [!IMPORTANT]
> Nimm als Board **„ESP32C3 Dev Module“**, nicht „Nologo ESP32C3 Super Mini“. Nur damit gibt es das Partitionsschema
> mit Update-Bereich, ohne das Updates per WLAN nicht funktionieren.

### Display-Größe

TeddyBuddy **erkennt selbst**, ob ein 1,3"-Display (SH1106) oder ein 0,96"-Display (SSD1306) angeschlossen ist.
Erkannt wird der Chip, nicht die Größe: Es gibt auch 1,3"-Displays mit SSD1306. Ob der Typ stimmt, zeigt *Anzeige → Testbild zeigen*:
Fehlt links oder rechts eine Rahmenlinie, den anderen Typ fest einstellen:

| Weg | So geht's |
|---|---|
| **Dashboard** | *Anzeige → Display-Typ* → Speichern |
| **Setup-Portal** | Feld *Display-Typ* |
| **USB, ohne WLAN** | im ESP Web Tool unter *Console* (115200 Baud): `oled 0.96`, `oled 1.3` oder `oled auto`. `oled` allein zeigt den Zustand. |

---

## Ersteinrichtung

1. Beim ersten Start öffnet TeddyBuddy das WLAN **`TeddyBuddy-Setup`**.
2. Mit dem Handy oder PC verbinden. Die Setup-Seite öffnet sich meist von selbst, sonst **http://192.168.4.1** aufrufen.
3. Heim-WLAN wählen, Passwort, Gerätename (z. B. `teddybuddy`) und **Display-Typ** eintragen (Standard: 1,3").
   Optional ein **Passwort fürs Dashboard** (Benutzer `admin`). Leer lassen = kein Passwort. → *Verbinden*.
4. TeddyBuddy startet neu und zeigt seine IP-Adresse. Das Dashboard ist dann erreichbar unter **http://teddybuddy.local**
   (oder unter der IP).

Später lässt sich das Setup jederzeit wieder öffnen: **5 Sekunden auf den Touch-Sensor halten**.

### Protokoll

Unter **System → Protokoll** stehen die letzten 64 Ereignisse, neueste zuerst: Start mit **Startgrund**
(Einschalten, Neustart/Update, Absturz, Watchdog, Spannungseinbruch), WLAN-Verbindungen und -Abbrüche, Uhrzeit-Sync,
Touch-Gesten und gefilterte Störimpulse, wodurch die Info-Folien geöffnet wurden, Ruhemodus, Wecker, Spruch des Tages,
Updates, gespeicherte Einstellungen und falsche Passwörter. Das Protokoll übersteht Neustarts und Abstürze (nicht aber
„Strom weg“), lässt sich als Textdatei **herunterladen** und **leeren**. Hilfreich, wenn sich TeddyBuddy „von selbst“ verhält.

### Fehlerprotokoll

Ebenfalls unter **System**: Alle **Warnungen** (⚠, z. B. WLAN-Abbruch, Display musste wiederbelebt werden,
Touch-Störimpulse, falsches Passwort) und **Fehler** (✖, z. B. Absturz, Watchdog, Spannungseinbruch, Display antwortet
nicht, Update fehlgeschlagen) werden zusätzlich im Flash gespeichert – sie bleiben also **auch ohne Strom** erhalten
(die letzten 30, gleiche Meldungen zusammengefasst). Darüber stehen Zähler für Abstürze, Watchdog, Spannungseinbrüche und
WLAN-Abbrüche. Jeder Eintrag nennt den Zustand dabei (Anzeige, Laufzeit, freier Speicher, Signal, Version) und eine kurze Erklärung.
Nach einem Absturz stehen außerdem die **letzten vier Meldungen** davor und der letzte Dashboard-Aufruf im Bericht. Auf der Startseite zeigt „Seit Start“, ob es seit dem letzten Start Warnungen oder Fehler gab.

### Dashboard-Passwort

Ist ein Passwort gesetzt, fragt der Browser beim Öffnen des Dashboards nach **Benutzer `admin`** und dem Passwort.
Geschützt sind alle Seiten, alle API-Aufrufe und das Firmware-Update. Ändern oder entfernen lässt es sich unter
**System → Zugang**.

- **Passwort vergessen?** 5 Sekunden auf den Touch halten → Setup-Portal → neues Passwort eintragen (oder *entfernen*).
  Wer am Gerät ist, darf das. Alternativ per USB-Seriell: `passwort NeuesPasswort` bzw. `passwort aus`.
- Skripte und Home Assistant brauchen dann die Anmeldung, z. B. `curl -u admin:PASSWORT "http://teddybuddy.local/api/notify?text=Hallo"`.
- Für Updates aus der Arduino IDE gilt dasselbe Passwort, solange kein eigenes Update-Passwort gesetzt ist.
- Die Anmeldung schützt vor fremdem Zugriff im Heimnetz, ist aber nicht verschlüsselt (das Gerät kann kein HTTPS).

---

## Bedienung am Gerät

| Geste | im Gesicht | auf Info-Folien | auf der Uhr / im Schlaf |
|---|---|---|---|
| **Tippen** | zufällige Reaktion | nächste Folie | Uhr: bleibt · Schlaf: aufwecken |
| **Doppeltipp** | Info-Folien öffnen | zurück zum Gesicht | zurück zum Gesicht |
| **3× tippen** | Ruhemodus an/aus | Ruhemodus an/aus | Ruhemodus an/aus |
| **Lang drücken** (0,65 s) | verliebt + Vibration | bleibt | Uhr: bleibt · Schlaf: aufwecken |
| **5 s halten** | WLAN-Setup-Portal | WLAN-Setup-Portal | WLAN-Setup-Portal |
| **Schütteln** | wütend, mehrfach: Feuer | wütend, dann zurück | wütend, dann zurück |
| **Langsam hin und her** | „Uh“, lange: schwindelig | „Uh“, dann zurück | „Uh“, dann zurück |

Info-Folien und Uhr **bleiben offen, bis du doppelt tippst**.

**Wenn ein Wecker klingelt:** **Tippen** oder **Schütteln** = schlummern, **2× tippen** oder **lang drücken** = aus.
Bei einer **Termin-Erinnerung** reicht einmal Tippen.

### Spritpreise
<img src="docs/img/spritpreise.png" alt="Info-Folie Spritpreise mit E5 und E10" width="760">

Die Info-Folie **Spritpreise** zeigt für **Super E5** und **Super E10** jeweils die günstigste *geöffnete* Tankstelle im
Umkreis – Preis im Tankstellen-Stil, Marke und Entfernung.

1. Kostenlosen API-Schlüssel holen: [creativecommons.tankerkoenig.de](https://creativecommons.tankerkoenig.de) → Reiter
   „API-Key“ → Formular ausfüllen, der Schlüssel kommt per E-Mail.
2. Im Dashboard unter **Ort & Zeit → Spritpreise** eintragen, Umkreis wählen (2–25 km, Standard 5 km), speichern.
3. Gesucht wird um den **Wetter-Standort**. Die Folie lässt sich unter *Anzeige → Info-Folien* abschalten.

Im Dashboard stehen zusätzlich die nächsten Tankstellen mit E5- und E10-Preis.

**Wann abgerufen wird:** nur, solange die Folie auf dem Display steht. Erscheint sie und sind die Preise älter als
5 Minuten, holt TeddyBuddy sofort neue. Bleibt die Folie dauerhaft stehen, kommen alle 15 Minuten neue Preise, leicht
zufällig versetzt (0–2 min). Nach einem Fehler wird es frühestens nach 2 Minuten erneut versucht. „Jetzt abrufen“
im Dashboard geht jederzeit. Ohne Anzeige der Folie gibt es keinen Abruf.
Daten: [Tankerkönig](https://creativecommons.tankerkoenig.de), Quelle Markttransparenzstelle für Kraftstoffe (MTS-K),
Lizenz CC BY 4.0. Nur für Deutschland, alle Angaben ohne Gewähr.

### Spruch des Tages
<img src="docs/img/spruch-des-tages.png" alt="Info-Folie Spruch des Tages und Lauftext" width="760">

Im Dashboard unter **Text → Spruch des Tages**. Nur vier Einstellungen:

| Einstellung | Standard |
|---|---|
| An/Aus | aus |
| Zeitfenster (von – bis) | 07:00 – 20:00 |
| Wie oft | jede Stunde (oder einmal am Tag, alle 15/30 min, alle 2 h) |
| Auswahl | passend zum Datum · zufällig, jeden Tag ein anderer · zufällig, bei jeder Anzeige neu |

- **Wann genau?** Zur Anfangszeit und dann im gewählten Abstand ab dort. Im Ruhemodus läuft er nicht; ist gerade etwas anderes los, wird er
  nachgeholt. Schläft TeddyBuddy, wacht er kurz dafür auf. Unter dem Spruch steht im Dashboard die nächste Zeit und was ihn gegebenenfalls aufhält.
- **Für jeden Tag im Jahr ist ein Spruch eingebaut** – an den alten Lostagen die passende Bauernregel
  (Lichtmess, Eisheilige, Siebenschläfer, Martini …), an Feiertagen ein Gruß, sonst Sprichwörter und Mutmacher.
  Alle 366 stehen in [docs/SPRUECHE.md](docs/SPRUECHE.md).
- **Zufällig:** Feiertage, Bauernregeln und deine Datumszeilen bleiben an ihrem Tag, alle anderen Sprüche kommen gemischt.
  „Jeden Tag ein anderer“ bleibt den Tag über gleich und wiederholt sich erst, wenn alle einmal dran waren;
  „bei jeder Anzeige neu“ zieht jedes Mal einen anderen (nie zweimal hintereinander denselben). Gilt auch für die eigene Liste.
- **Eigene Sprüche** (optional): ein Spruch pro Zeile, jeden Tag kommt der nächste. Eine Zeile mit Datum vorne gilt nur an
  diesem Tag, z. B. `24.12. Frohe Weihnachten, Familie!` oder `14.03.2027 Oma wird 70!` – das geht auch zusammen mit den
  eingebauten Sprüchen.
- Der Spruch läuft mit „Spruch des Tages:“ davor einmal durch, danach geht es zurück zu Gesicht, Uhr oder Info-Folie.
  Tippen beendet ihn. Nicht im Ruhemodus und nicht, während ein Wecker klingelt.
- Solange er eingeschaltet ist, gibt es eine Info-Folie „Spruch des Tages“ zum Nachlesen; im Dashboard zeigt eine Vorschau
  den heutigen Spruch, dazu **▶ Jetzt zeigen**.

### Wecker & Termine

Angelegt werden sie im Dashboard unter **Wecker & Termine**:

- **Wecker:** Uhrzeit, Name, Wochentage (Schnellwahl Mo–Fr, Wochenende, täglich oder *einmalig*), Gesicht, Melodie,
  Schlummerzeit (aus, 5, 10, 15 min) und Vibration. Ein einmaliger Wecker schaltet sich nach dem Klingeln selbst aus.
- **Termine:** Name, Datum, Uhrzeit, Wiederholung (einmalig, täglich, wöchentlich, monatlich, jährlich), Erinnerung
  (zur Uhrzeit oder 5 min bis 4 h vorher), Gesicht, Melodie und Vibration. Für Geburtstage einfach *jährlich* wählen,
  das Geburtsjahr darf als Datum drinstehen.
- **10 Melodien** zum Probehören (▶): Piep, Doppelpiep, Klassischer Wecker, Gong, Fanfare, Fröhlich, Sanft, Arcade,
  Happy Birthday, Für Elise.
- **Testen:** Jeder Eintrag in der Liste hat einen **▶ Test**-Knopf, der ihn sofort auslöst. Im Editor probiert
  **Testen** die gerade eingestellten Werte aus, auch bevor du speicherst. Auf dem Display steht dabei „TEST“.
  Ein Test ändert nichts, endet mit Tippen, mit „Test beenden“ oder nach 30 s von selbst.

Wecker klingeln **auch im Ruhemodus** und machen das Display dafür hell. Nach dem Ausschalten sagt TeddyBuddy
„Guten Morgen!“ und zeigt das Wetter. Ohne Reaktion hört er nach der eingestellten Klingeldauer (Standard 10 min) auf.
Termine zeigt er im Ruhemodus nur an, ohne Ton, außer du schaltest *Termine im Ruhemodus mit Ton* ein.
Wecker und Termine brauchen die Uhrzeit aus dem Internet (NTP); sie bleiben bei Updates und Neustarts erhalten.

### Emotionen

`neutral` · `cute` · `laugh` · `love` · `heartbeat` · `anime_love` · `mini_love` · `kissou` · `star` · `surprised` ·
`confused` · `dizzy` · `serious` · `angry` · `fire` · `sad` · `crying` · `sleepy` · `left` · `right` · `uh`

Unter *Gesicht → Automatischer Wechsel* stellst du ein, dass sie von selbst durchlaufen:
- **Modus:** *Durchlauf* (eine nach der anderen) oder *Im Leerlauf* (ab und zu eine, dazwischen neutral)
- **Reihenfolge:** der Reihe nach oder zufällig
- **Intervall:** 2–60 Sekunden
- **Auswahl:** jede Emotion einzeln an- oder abwählbar

### Ruhemodus

Läuft **nach Zeitplan** (z. B. 22:00–07:00, auch über Mitternacht) oder **manuell** per 3× Tippen. Dabei gilt eine eigene
Helligkeit, Ton und Vibration sind aus. Nach 20 s ohne Berührung zeigt er wahlweise das gedimmte Gesicht, ein
schlafendes Gesicht, die Uhr (im gewählten Design) oder schaltet das Display aus.

### Text

Lauftext (einmal oder endlos, Geschwindigkeit 1–10) oder stehender Text, der automatisch umgebrochen und in der
Schriftgröße angepasst wird. Umlaute, ß, €, °, µ, § werden angezeigt. „Typografische Anführungszeichen“, Gedankenstriche,
… und einfache Emojis werden automatisch umgewandelt.

---

## Web-Dashboard

<img src="docs/img/dashboard-start.png" alt="TeddyBuddy-Dashboard, Startseite" width="760">

<img src="docs/img/dashboard-mobil.png" alt="Dashboard und Einrichtung auf dem Handy" width="520">

Im Browser unter **http://teddybuddy.local**. Die Oberfläche läuft komplett auf dem Gerät und braucht kein Internet.

| Tab | Inhalt |
|---|---|
| **Start** | Status, Helligkeit (live), Ruhemodus, Schnellzugriff, Schnell-Text |
| **Gesicht** | alle Emotionen als Kacheln, automatischer Wechsel, Gesten simulieren, Aktionen |
| **Text** | Lauftext oder stehender Text, Geschwindigkeit, Benachrichtigung mit Ton, Spruch des Tages |
| **Wecker & Termine** | Wecker und Termine anlegen, bearbeiten, ein-/ausschalten, testen; Melodien probehören; Klingeldauer |
| **Anzeige** | Display-Typ, Helligkeit, Drehen, Info-Folien, Ton, Sensoren, Live-Sensor-Test |
| **Ruhemodus** | Zeitplan, Helligkeit, Anzeige, Ton/Vibration |
| **Ort & Zeit** | Ortssuche fürs Wetter, Zeitzone, Gerätename, Spritpreise (API-Schlüssel, Umkreis) |
| **WLAN** | Verbindung anzeigen, Netz wechseln |
| **System** | Fehlerprotokoll, Protokoll, Zugang (Dashboard-Passwort), Firmware-Update, Neustart, Setup-Portal, Werkseinstellungen, API-Beispiele |

Geänderte Einstellungen erkennt das Dashboard selbst und blendet eine *Speichern*-Leiste ein. Jeder Tab hat eine eigene
Adresse, z. B. `http://teddybuddy.local/#text`.

Klingelt gerade ein Wecker, erscheint oben auf jeder Seite eine Leiste mit *Schlummern* und *Ausschalten*.

---

## Firmware-Update per WLAN

**Online (ab v1.2.0):** Dashboard → **System → Firmware-Update per WLAN** → *Nach Update suchen* → *vX.Y.Z installieren*. TeddyBuddy lädt die Version
direkt von GitHub und startet neu. Einmal am Tag sucht er selbst; das lässt sich dort abschalten. Installiert wird nie ohne Bestätigung.
Eigener Fork? `UPDATE_REPO` in `config.h` anpassen.

**Von Hand:**

1. Die neueste **`TeddyBuddy_update_vX.Y.Z.bin`** aus den [**neuesten Release**](../../releases/latest) herunterladen
2. Dashboard → **System → Firmware-Update per WLAN** → Datei wählen → *Datei installieren*
3. Das Display zeigt einen Fortschrittsbalken. TeddyBuddy startet neu, alle Einstellungen bleiben erhalten.

**Alternativ** erscheint TeddyBuddy in der Arduino IDE unter *Werkzeuge → Port* als Netzwerk-Port. Dann einfach *Hochladen*.

- TeddyBuddy prüft jede Datei vorher. Angenommen wird nur echte App-Firmware für den ESP32-C3; Komplett-, Bootloader- und
  Partitionsdateien werden abgelehnt, damit man ihn nicht versehentlich lahmlegt.
- Unter *System* lässt sich ein **Update-Passwort** festlegen. Es gilt für Online-Update, Web-Upload und die Arduino IDE.
- Eine eigene Update-Datei erstellst du in der Arduino IDE mit *Sketch → Kompilierte Binärdatei exportieren*.
  Gebraucht wird `TeddyBuddy.ino.bin`, nicht `…merged.bin` oder `…bootloader.bin`.

---

## Steuerung per HTTP-API und USB

Jede Aktion geht auch per HTTP (GET oder POST). Die vollständige Liste steht in [**docs/API.md**](docs/API.md).

```bash
curl "http://teddybuddy.local/api/emotion?name=heartbeat&ms=5000"
curl "http://teddybuddy.local/api/notify?text=Build%20fertig"
curl "http://teddybuddy.local/api/text?mode=static&text=Bin%20gleich%20zur%C3%BCck"
curl "http://teddybuddy.local/api/quiet?state=on"
curl "http://teddybuddy.local/api/alarm/set?time=06:45&days=31&label=Aufstehen&snd=7"
```

```powershell
Invoke-RestMethod "http://teddybuddy.local/api/notify?text=Kaffee%20ist%20fertig"
```

Über **USB-Seriell (115200 Baud)** gehen dieselben Befehle als Text, z. B. `emotion laugh`, `text Hallo`,
`quiet on`, `help`.

---

## Fehlersuche

| Problem | Lösung |
|---|---|
| Nach dem Flashen kein Bild und kein Setup-WLAN | 1. USB abziehen und neu einstecken (nach BOOT + RESET wartet der ESP sonst auf ein weiteres Flashen). 2. Mit *Erase Flash* löschen und die aktuelle `full`-Datei an **0x0** flashen. 3. Per USB in der *Console* `status` eingeben. |
| Kein Bild, aber das Setup-WLAN ist da | Verkabelung prüfen: VCC an 3V3, GND an GND, SDA an GPIO 8, SCL an GPIO 9, nach Aufdruck. Das Dashboard zeigt an, ob das Display gefunden wurde, und unter *Start* das Bild, das zu sehen sein müsste. |
| Nach dem Einrichten öffnet sich wieder das Setup-WLAN | Passwort vertippt oder reines 5-GHz-Netz (der ESP32-C3 kann nur 2,4 GHz). Noch einmal eintragen oder per USB: `wlan Name;Passwort` |
| `U8g2lib.h: No such file or directory` | Bibliothek **U8g2** im Bibliotheksverwalter installieren |
| „Sketch too big“ | Partition Scheme **Minimal SPIFFS (1.9MB APP with OTA…)** wählen |
| Update: „Partition Could Not be Found“ / „Kein Update-Bereich“ | TeddyBuddy läuft noch mit „Huge APP“. Einmal per USB mit **ESP32C3 Dev Module** + **Minimal SPIFFS** flashen. |
| Board verbindet sich nicht mit dem WLAN | Viele SuperMini-Boards haben eine schwache Antenne. `WIFI_TXPOWER_FIX 1` in `config.h` (Standard) hilft meist. Auch Abstand zum Router prüfen. |
| WLAN geht nach einiger Zeit verloren | Der WLAN-Wächter verbindet automatisch neu. Hilft bei schwachem Signal: Dashboard → *WLAN* → **Sendeleistung** erhöhen. Unter *System* siehst du die Anzahl der Neuverbindungen und den letzten Abbruchgrund. |
| `teddybuddy.local` geht nicht | Die IP-Adresse aus dem Display oder der Info-Folie verwenden (manche Android-Geräte können kein `.local`) |
| 1,3"-Display geht beim Piepen aus | Die Firmware stellt es automatisch wieder her. Dauerhaft besser: 100 Ω vor den Buzzer, Kondensator ans Display, Display an 5V. |
| Neigungssensor reagiert falsch | *Anzeige → Sensor-Test (live)* ansehen. SW-520D senkrecht einbauen, Empfindlichkeit anpassen. |
| Etwas passiert „von selbst“ | *System → Protokoll* ansehen: dort steht, was wann ausgelöst hat (z. B. „2x getippt“, Störimpulse, Neustart mit Grund). |
| Info-Folie geht von selbst an | Ab v1.8.1 werden Touch-Störimpulse gefiltert. Passiert es weiter: im Sensor-Test (*Anzeige*) die Zahl der Störimpulse beobachten, das Touch-Kabel kurz halten und weg vom Motor führen, einen 100-nF-Kondensator an VCC/GND des TTP223 setzen. Notfalls *Info-Folien automatisch schließen* einstellen. |
| Keine serielle Ausgabe | **USB CDC On Boot: Enabled** einstellen |
| Wecker klingelt nicht | Im Dashboard unter *Wecker & Termine* prüfen, ob „nächster: …“ angezeigt wird. Steht oben ein Hinweis zur Uhrzeit, fehlt die Internet-Zeit (NTP). Mit *Testen* Ton und Gesicht prüfen. |

**WLAN-Wächter:** TeddyBuddy verbindet sich nach Abbrüchen selbst neu. Jeder 4. Versuch setzt den WLAN-Treiber zurück, eine
„tote“ Verbindung erkennt er per DNS-Test. Nach 20 Minuten ganz ohne Verbindung startet er neu.

---

## Projektaufbau

```
TeddyBuddy/
├── TeddyBuddy/              ← Arduino-Sketch (diesen Ordner in der IDE öffnen)
│   ├── TeddyBuddy.ino       Hauptprogramm
│   ├── config.h             Pins, Zeiten, Standardwerte
│   ├── web_ui.h             Setup-Portal + Dashboard (HTML/CSS/JS, läuft offline auf dem Gerät)
│   ├── faces.h              Bilder der 21 Gesichter fürs Dashboard
│   └── sprueche.h           366 eingebaute Sprüche (erzeugt mit tools/sprueche.py)
├── docs/
│   ├── API.md               alle HTTP- und Seriell-Befehle
│   ├── SPRUECHE.md          alle eingebauten Sprüche nach Datum
│   └── img/                 Bilder, Animationen, Schaltplan
├── tools/sprueche.py        erzeugt sprueche.h
├── tools/starttest.sh       startet die Firmware im ESP32-C3-Emulator (läuft bei jedem Push)
├── flasher/                 Flash-Seite für den Browser (GitHub Pages)
├── .github/workflows/       baut die Firmware und erstellt das Release
├── CHANGELOG.md             Versionsgeschichte
└── LICENSE
```

Der Code ist in Abschnitte gegliedert (Einstellungen, Ton, Display, Gesicht, Wetter, Uhr-Designs, Info-Folien, Text,
Gesten, Sensoren, Wecker & Termine, WLAN, Update, Web-Server, Seriell). Das Bärengesicht steckt im Abschnitt
*Gesicht / Emotionen*: `emoGeom()` (Augenform), `emoMouth()` (Mund), `drawMuzzle()` (Nase und Mund), `drawBlush()`.

---

## Änderungen

Siehe [**CHANGELOG.md**](CHANGELOG.md). Aktuelle Version: **v1.1.0**.

## Lizenz

[MIT](LICENSE). Verwenden, ändern und weitergeben ausdrücklich erlaubt.
TeddyBuddy basiert auf [PCBuddy](https://github.com/smo0601-collab/BUDDY) (MIT); dessen Copyright-Hinweis steht mit in der LICENSE.

Wetterdaten von [Open-Meteo](https://open-meteo.com) (kostenlos, ohne API-Key). Display-Ansteuerung mit
[U8g2](https://github.com/olikraus/u8g2).
