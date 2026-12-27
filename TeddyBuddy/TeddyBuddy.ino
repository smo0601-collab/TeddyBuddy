/*
  =====================================================================
   TeddyBuddy v1.1 – Bären-Begleiter mit Web-UI
   Board : ESP32-C3 SuperMini (Arduino-ESP32 Core 3.x)
   Display: 1,3" OLED I2C SH1106 128x64 (Standard im Bären)  ODER  0,96" SSD1306
   Lib   : U8g2 (Bibliotheksverwalter: "U8g2" von oliver)

   Abgeleitet von PCBuddy v1.14.1 (MIT), als eigenständiges Projekt:
   eigener Gerätename, eigenes Setup-WLAN, eigener Einstellungsspeicher.

   Funktionen
   - Bärengesicht: ovale Augen, Bärennase, Mund und Bäckchen, 21 Emotionen,
     Blinzeln, Umherschauen, automatischer Durchlauf
   - Touch-Gesten: Tippen, Doppeltipp (Info), 3x (Ruhemodus), lang (Love), 5 s (Setup)
   - optional Neigungssensor: Schütteln macht TeddyBuddy wütend (weiter schütteln = Feuer),
     langsames Hin- und Herneigen gibt ein "Uh"-Gesicht (lange schaukeln = schwindelig)
   - Info-Folien: Wetter (Open-Meteo), 7 Uhr-Designs (NTP), Spritpreise, WLAN, IP, Firmware
   - Lauftext & stehender Text, Spruch des Tages
   - Dimmen, Ruhemodus nach Zeitplan, Nachtuhr, Display aus
   - Wecker und Termine mit eigenem Gesicht und eigener Melodie
   - WLAN-Setup-Portal, mDNS (name.local), Web-Dashboard, HTTP-API, USB-Seriell, Update per WLAN
  =====================================================================
*/
#include "config.h"
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <Wire.h>
#include <U8g2lib.h>
#include <lwip/netdb.h>
#include <time.h>
#include <sys/time.h>
#include <math.h>
#include <Update.h>
#include <ArduinoOTA.h>
#include <esp_ota_ops.h>
#include "esp_core_dump.h"
#include "esp_http_client.h"
#include "esp_crt_bundle.h"
#include "faces.h"
#include "web_ui.h"
#include "sprueche.h"

// =====================================================================
//  Typen & globale Zustände
// =====================================================================
struct Settings {
  String ssid, pass, host, tz, city;
  String updPw;                      // optionales Passwort für Updates per WLAN
  String webPw;                      // Dashboard-Passwort für Benutzer "admin" (leer = kein Login)
  bool    oledAuto = true;       // Display-Typ beim Start selbst erkennen
  bool    wifiProven = false;    // hat mit diesen Zugangsdaten schon einmal geklappt
  bool updAuto = true;         // einmal am Tag auf GitHub nach einer neuen Version schauen
  uint8_t txPow = 0;           // WLAN-Sendeleistung: 0 niedrig, 1 mittel, 2 hoch
  uint8_t oled = DEFAULT_OLED;   // 0 = 0,96" SSD1306, 1 = 1,3" SH1106
  bool    flip = false;
  uint8_t bright = 80;       // Helligkeit 1..100 %
  // Ruhemodus
  bool     quietOn = false;          // nach Zeitplan
  uint16_t quietFrom = 22 * 60;      // Minuten ab 0:00
  uint16_t quietTo = 7 * 60;
  uint8_t  quietBright = 5;          // %
  bool     quietMute = true, quietNoVibe = true;
  uint8_t  quietDisp = 1;            // 0 Gesicht gedimmt, 1 schlafendes Gesicht, 2 Pac-Man-Uhr, 3 Display aus
  float   lat = DEFAULT_LAT, lon = DEFAULT_LON;
  uint8_t festMode = 2;        // Gesichter an besonderen Tagen: 0 aus, 1 ab und zu, 2 immer als Ruhegesicht
  bool slForecast = true;      // Info-Folie "Vorhersage"
  bool slWeather = true, slClock = true, slWifi = true, slIp = true, slFw = true;
  bool lockInfo = false;
  uint8_t infoAuto = 0;              // Info-Folien nach so vielen Minuten schließen (0 = nie)
  bool sound = true, vibe = true;
  bool pacSound = false;             // Uhr-Geräusche zur vollen Stunde (Waka-Waka, Miau …)
  uint8_t clockStyle = 0;            // Uhr-Design (CS_…), CS_AUTO = jede Stunde wechselnd
  bool shakeOn = true;               // Schütteln macht wütend
  uint8_t shakeSens = 3;             // Empfindlichkeit 1 (wenig) .. 5 (sehr)
  // Automatischer Emotions-Wechsel
  uint8_t  cycleMode = 0;            // 0 aus, 1 Durchlauf, 2 gelegentlich im Leerlauf
  uint8_t  cycleOrder = 0;           // 0 der Reihe nach, 1 zufällig
  uint8_t  cycleSec = 6;             // Sekunden pro Emotion bzw. Pause im Leerlauf
  uint32_t emoMask = 0xFFFFFFFF;     // welche Emotionen mitmachen (Bit = Emotion)
  uint8_t mqSpeed = 5;               // Lauftext 1..10
  uint8_t sleepMin = 0;              // 0 = nie
  // Wecker & Termine
  uint8_t alarmMax = 10;             // Wecker klingelt höchstens so viele Minuten
  bool    evQuiet = false;           // Termine im Ruhemodus mit Ton
  bool    slEvents = true;           // Info-Folie "Wecker & Termine"
  // Spruch des Tages
  bool    spOn = false;
  uint16_t spFrom = 7 * 60, spTo = 20 * 60;   // Zeitfenster (Minuten ab 0:00)
  uint8_t spEvery = 60;              // alle … Minuten wiederholen (0 = einmal am Tag)
  uint8_t spMode = 0;
  bool    slSpruch = true;           // Info-Folie "Spruch des Tages" (nur wenn Spruch an)
  // Spritpreise (Tankerkönig / MTS-K)
  String  fuelKey;                   // persönlicher API-Schlüssel (leer = aus)
  float   fuelRad = 5;               // Umkreis in km (1–25)
  bool    slFuel = true;             // Info-Folie "Spritpreise" (nur mit Schlüssel)                // Auswahl: 0 passend zum Datum, 1 zufällig je Tag, 2 zufällig bei jeder Anzeige
  String  spList;                    // eigene Sprüche, einer pro Zeile ("24.12. Text" = nur an dem Tag)
};

enum Mode : uint8_t { M_FACE, M_INFO, M_MARQUEE, M_SLEEP, M_PORTAL, M_MSG, M_TEXT, M_CLOCK, M_OFF, M_UPDATE,
                      M_ALARM, M_EVENT };
const char* const MODE_NAMES[] = {"Gesicht", "Info", "Lauftext", "Schlaf", "Setup-Portal", "Meldung",
                                  "Text", "Uhr", "Display aus", "Update", "Wecker", "Termin"};

enum Emotion : uint8_t {
  E_NEUTRAL, E_SERIOUS, E_SLEEPY, E_CRYING, E_SAD, E_CUTE, E_KISS, E_MINILOVE,
  E_ANIMELOVE, E_FIRE, E_ANGRY, E_LEFT, E_RIGHT, E_LOVE,
  E_HEART, E_SURPRISED, E_DIZZY, E_LAUGH, E_STAR, E_CONFUSED, E_UH, E_COUNT
};
const char* const EMO_NAMES[E_COUNT] = {
  "neutral", "serious", "sleepy", "crying", "sad", "cute", "kissou", "mini_love",
  "anime_love", "fire", "angry", "left", "right", "love",
  "heartbeat", "surprised", "dizzy", "laugh", "star", "confused", "uh"
};

enum Slide : uint8_t { S_WEATHER, S_FORECAST, S_FUEL, S_CLOCK, S_EVENTS, S_SPRUCH, S_WIFI, S_IP, S_FW, S_COUNT };

struct Particle { float x, y, vx, vy; int16_t life; uint8_t type; }; // 0 Herz, 1 z, 2 Funkeln
struct Note { uint16_t f, ms; };
struct PacWP { int16_t x, y; bool eat; };
enum ClockStyle : uint8_t { CS_PAC, CS_BLOCKS, CS_SNAKE, CS_SPACE, CS_CAT, CS_FLIP, CS_PONG, CS_AUTO, CS_BUILD, CS_COUNT };
// CS_AUTO = jede Stunde wechselnd. Die Nummern stehen in gespeicherten Einstellungen: neue Designs nur hinten anhängen.
enum PacState : uint8_t { PAC_ROAM, PAC_EAT };

// ---- Wecker & Termine (werden als Block im NVS gespeichert – Aufbau nicht ändern!) ----
#define MAX_ALARMS 8
#define MAX_EVENTS 20
struct AlarmEntry {
  uint8_t en, h, m;
  uint8_t days;          // Bit 0 = Mo … Bit 6 = So, 0 = einmalig (nächstes Mal, danach aus)
  uint8_t emo, snd, vibe;
  uint8_t snooze;        // Schlummern in Minuten (0 = kein Schlummern)
  char    label[24];
};
struct EventEntry {
  uint16_t y;
  uint8_t  mo, day, h, mi;
  uint8_t  rep;          // 0 einmalig, 1 täglich, 2 wöchentlich, 3 monatlich, 4 jährlich
  uint8_t  lead;         // so viele Minuten vorher erinnern (0 = zur Uhrzeit)
  uint8_t  emo, snd, vibe, en;
  char     label[34];
};
struct Melody { const char* name; const Note* n; uint8_t len; };
// ---- Protokoll (Ringpuffer im RTC-Speicher) ----
#define LOG_N   64
#define LOG_LEN 72
#define LOG_INFO 0
#define LOG_WARN 1
#define LOG_ERR  2
struct LogEntry { uint32_t t; uint32_t up; uint16_t boot; uint8_t lvl; char m[LOG_LEN]; };   // t = Unix-Zeit (0 = noch unbekannt)
struct LogBuf   { uint32_t magic; uint16_t head, count, boot; LogEntry e[LOG_N]; };
// Fehlerprotokoll: Warnungen + Fehler, im Flash (übersteht auch Strom weg)
#define ERR_N   30
#define ERR_LEN 120
// t0/t = erstes/letztes Mal (Unix-Zeit, 0 = unbekannt), dazu der Zustand beim letzten Mal: Anzeige, Signal, freier Speicher, Firmware
struct ErrMeta  { uint32_t t0, t, up0, up; uint16_t boot, count, heapKB; uint8_t lvl, mode; int8_t rssi; char fw[9]; };
struct ErrEntry : ErrMeta { char m[ERR_LEN]; };
struct ErrOld      { uint32_t t; uint32_t up; uint16_t boot; uint16_t count; uint8_t lvl; char m[64]; };             // Format bis v1.4.0
struct ErrStoreOld { uint16_t ver, head, count, pad; uint32_t crash, wdt, brown, wifi; ErrOld e[ERR_N]; };
struct ErrStore { uint16_t ver, head, count, pad; uint32_t crash, wdt, brown, wifi; ErrEntry e[ERR_N]; };
// ---- Spritpreise ----
#define FUEL_MAX_ST 12
struct FuelStation { char name[28]; float dist, e5, e10; bool open; };   // Preis 0 = nicht verfügbar
struct FuelBest    { float price, dist; char name[28]; };
struct FuelData    { bool valid; uint32_t at; uint8_t total, open, n; FuelBest e5, e10; FuelStation st[FUEL_MAX_ST]; char err[64]; };
struct CrashCtx { uint32_t magic, up, heapMin, heapNow; uint8_t mode; int8_t rssi; uint8_t inWeb; char uri[32]; };   // was zuletzt los war (RTC)

Settings    cfg;
Preferences prefs;
WebServer   server(80);
DNSServer   dns;
U8G2*       d = nullptr;

Mode     mode = M_FACE;
bool     portalActive = false;
uint32_t portalSince = 0;
bool     mdnsStarted = false;
uint32_t restartAt = 0;
uint32_t lastActivity = 0;

// ---- Gesicht ----
Emotion  emo = E_NEUTRAL;
uint32_t emoUntil = 0, emoStart = 0;
Mode     emoReturn = M_FACE;        // nach Ablauf der Emotion hierhin zurück (z. B. Info/Uhr)
uint32_t cycleLast = 0;
int8_t   cycleIdx = -1;
bool     cycleSet = false;          // aktuelle Emotion stammt vom Durchlauf (nicht manuell gewählt)

// ---- Neigungssensor (Schütteln) ----
bool     tiltState = false;
uint32_t tiltEdges[16];
uint8_t  tiltPos = 0;
uint32_t tiltLastEdge = 0, lastShake = 0;
uint8_t  shakeCombo = 0;
uint32_t rockEvents[8];           // langsame Kipp-Wechsel (für das "Uh"-Gesicht)
uint8_t  rockPos = 0, rockCombo = 0;
uint32_t lastRock = 0;
float    curW = 20, curH = 26, curY = 0, offX = 0, offY = 0, tgtX = 0, tgtY = 0;
uint32_t nextBlink = 0, blinkStart = 0, nextGlance = 0, nextSpawn = 0;
Particle parts[12];

// ---- Info-Folien ----
uint8_t  slides[S_COUNT];
uint8_t  slideCount = 0, slideIdx = 0;

// ---- Meldung ----
String   msgL1, msgL2, msgL3;
uint32_t msgUntil = 0;
Mode     msgReturn = M_FACE;   // wohin nach der Meldung (Info/Uhr bleiben erhalten)

// ---- Lauftext ----
String   mqText;
int8_t   mqReturn = -1;                 // nach dem Lauftext zurück zu dieser Anzeige (-1 = Gesicht)
bool     mqLoop = false;
float    mqPos = 128;
int      mqW = 0;
uint32_t mqLast = 0;

// ---- Statischer Text ----
#define TXT_MAX_LINES 6
String   txtBuf[TXT_MAX_LINES];
uint8_t  txtCount = 0, txtFont = 0;
uint32_t txtUntil = 0;

// ---- Wetter (wird von eigenem Task geschrieben) ----
volatile bool  wxValid = false, wxForce = true;
volatile float wxTemp = 0, wxWind = 0;
volatile int   wxCode = -1, wxHum = -1;
volatile uint32_t wxLast = 0;
#define FC_DAYS 5                             // abgerufen; gezeigt werden 4 (einer Reserve für den Tageswechsel)
struct FcDay { int32_t day; int8_t code, hi, lo, rain; };   // day = Tage seit 1970; code/rain -1 = unbekannt
FcDay        fcDays[FC_DAYS];
uint8_t      fcCount = 0;
portMUX_TYPE fcMux = portMUX_INITIALIZER_UNLOCKED;

// ---- Touch ----
bool     tState = false, longFired = false, setupFired = false;
uint32_t tChange = 0, tPressAt = 0, tReleaseAt = 0;
uint8_t  tapCount = 0;
bool     tRawLast = false, tIgnore = false;   // tIgnore: Berührung begann während Motor/Summer -> nicht werten
uint32_t tRawSince = 0;
uint32_t touchQuietUntil = 0;               // so lange gelten neue Berührungen als Störung
uint32_t touchGlitches = 0;                 // gefilterte Störimpulse (Diagnose)
uint32_t infoOpenedAt = 0;
const char* infoSource = "";                // wodurch die Info-Folien zuletzt geöffnet wurden
#define TOUCH_STABLE_MS 25                  // Pegel muss so lange stabil sein
#define TAP_MIN_MS      40                  // kürzere "Berührungen" sind Störimpulse

// ---- Ton & Vibration ----
Note     nq[10];
uint8_t  nqLen = 0, nqPos = 0;
uint32_t nqNext = 0, vibeOff = 0;

// ---- Helligkeit & Ruhemodus ----
int8_t   quietOverride = -1;   // -1 = Zeitplan, 0 = erzwungen aus, 1 = erzwungen an
bool     quietLastSched = false, quietNow = false, quietScreen = false;
int      panelLevel = -1;
bool     deepDim = false;

// ---- Pac-Man-Uhr ----
int8_t   pcShown[4] = {-1, -1, -1, -1};   // angezeigte Ziffern
uint8_t  pcMask[4][7];                    // sichtbare Pellets je Zeile
bool     pcChanged[4];
int8_t   pcNew[4];
uint32_t pcLastDraw = 0, pcLastStep = 0, pcLastWaka = 0;
bool     pcWakaHi = false;
bool     pcWait = false;          // gefressen, warte auf den Minutenwechsel
int8_t   pcNow[4];                // aktuelle Ziffern (für den Aufbau-Zeitpunkt)
uint32_t pcWaitSince = 0;

// ---- Seriell ----
String   serBuf;

// ---- Wecker & Termine ----
AlarmEntry alarms[MAX_ALARMS + 1];   // letzter Platz = Probelauf aus dem Editor (wird nicht gespeichert)
EventEntry events[MAX_EVENTS + 1];
#define TEST_ALARM MAX_ALARMS
#define TEST_EVENT MAX_EVENTS
uint8_t  alarmCount = 0, eventCount = 0;
uint8_t  ringKind = 0;              // 0 nichts, 1 Wecker, 2 Termin
int8_t   ringIdx = -1;
bool     ringTest = false;          // per "Testen" ausgelöst
uint32_t ringStart = 0, ringLastVibe = 0;
Mode     ringReturn = M_FACE;
bool     ringWasQuiet = false;      // vorher Nachtanzeige (Schlaf/Uhr/aus)
bool     ringSound = false, ringVibe = false;
String   ringLabel;
char     ringWhen[24] = "";         // Termin: "in 15 min · 14:00"
String   ringLines[3];
uint8_t  ringLineCnt = 0, ringFont = 2;
int8_t   snoozeIdx = -1;            // geschlummerter Wecker
time_t   snoozeAt = 0;
uint8_t  snoozeCount = 0;
int8_t   pendingEvent = -1;         // Termin, der während des Weckers fällig wurde
uint32_t planMinKey = 0;            // zuletzt geprüfte Minute
uint32_t planCacheAt = 0;           // Info-Folie: Liste der nächsten Einträge
bool     planDirty = true;

// =====================================================================
//  Hilfsfunktionen
// =====================================================================
String jsonEsc(const String& s) {
  String o; o.reserve(s.length() + 8);
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { o += '\\'; o += c; }
    else if ((uint8_t)c < 0x20) { char b[8]; snprintf(b, sizeof(b), "\\u%04x", c); o += b; }
    else o += c;
  }
  return o;
}

String sanitizeHost(String h) {
  h.toLowerCase();
  if (h.endsWith(".local")) h.remove(h.length() - 6);
  String o;
  for (size_t i = 0; i < h.length() && o.length() < 24; i++) {
    char c = h[i];
    if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-') o += c;
  }
  while (o.startsWith("-")) o.remove(0, 1);
  while (o.endsWith("-")) o.remove(o.length() - 1);
  return o.length() ? o : String(DEFAULT_HOST);
}

// Vergangene Zeit seit t – robust, auch wenn t minimal in der "Zukunft" liegt
uint32_t since(uint32_t t) { int32_t dd = (int32_t)(millis() - t); return dd < 0 ? 0 : (uint32_t)dd; }

// Ersetzt Zeichen, die die Display-Schriften nicht haben, durch passende Alternativen
String normalizeText(const String& in) {
  String s = in;
  struct R { const char* from; const char* to; };
  static const R REP[] = {
    {"\xE2\x80\x9E", "\""}, {"\xE2\x80\x9C", "\""}, {"\xE2\x80\x9D", "\""}, {"\xC2\xAB", "\""}, {"\xC2\xBB", "\""},
    {"\xE2\x80\x9A", "'"}, {"\xE2\x80\x98", "'"}, {"\xE2\x80\x99", "'"}, {"\xC2\xB4", "'"}, {"`", "'"},
    {"\xE2\x80\x93", "-"}, {"\xE2\x80\x94", "-"}, {"\xE2\x88\x92", "-"}, {"\xE2\x80\xA6", "..."},
    {"\xE2\x80\xA2", "*"}, {"\xE2\x84\xA2", "TM"}, {"\xE2\x86\x92", "->"}, {"\xE2\x86\x90", "<-"},
    {"\xE2\x9D\xA4\xEF\xB8\x8F", "<3"}, {"\xE2\x9D\xA4", "<3"}, {"\xE2\x99\xA5", "<3"},
    {"\xF0\x9F\x99\x82", ":)"}, {"\xF0\x9F\x98\x8A", ":)"}, {"\xF0\x9F\x98\x80", ":D"}, {"\xF0\x9F\x98\x82", ":'D"},
    {"\xF0\x9F\x98\x89", ";)"}, {"\xF0\x9F\x98\xA2", ":'("}, {"\xF0\x9F\x99\x81", ":("}, {"\xF0\x9F\x91\x8D", "(y)"},
    {"\xEF\xB8\x8F", ""}, {"\xC2\xA0", " "}, {"\t", " "}, {"\r", ""}, {"\n", " "},
  };
  for (auto& r : REP) s.replace(r.from, r.to);
  String o; o.reserve(s.length());
  for (size_t i = 0; i < s.length();) {           // übrige Emojis (4-Byte-UTF-8) entfernen
    uint8_t c = s[i];
    if (c >= 0xF0) { i += 4; continue; }
    o += (char)c; i++;
  }
  return o;
}

bool timeValid() { return time(nullptr) > 1700000000; }
bool wifiOk()    { return WiFi.status() == WL_CONNECTED; }
void touchActivity() { lastActivity = millis(); }

// =====================================================================
//  Protokoll + Fehlerprotokoll
//  - Protokoll: Ringpuffer der letzten LOG_N Ereignisse im RTC-Speicher (übersteht Neustarts/Abstürze).
//  - Fehlerprotokoll: Warnungen und Fehler zusätzlich im Flash (NVS, übersteht auch "Strom weg"),
//    gleiche Meldungen werden zusammengefasst, gespeichert wird höchstens alle 30 s.
//  - Absturz-Umgebung: was zuletzt los war (Anzeige, Laufzeit, Speicher, letzte Meldung) im RTC-Speicher.
// =====================================================================
RTC_NOINIT_ATTR LogBuf   logRing;
RTC_NOINIT_ATTR CrashCtx crashCtx;
portMUX_TYPE logMux = portMUX_INITIALIZER_UNLOCKED;
#define LOG_MAGIC   0x50424C32
#define CRASH_MAGIC 0x43524154
ErrStore errs;
bool     errDirty = false;
uint32_t errSavedAt = 0;
uint16_t bootWarn = 0, bootErr = 0;      // seit diesem Start
bool     errMerge = false;               // gleiche Meldungen zusammenfassen (beim Absturzbericht aus)
extern int8_t wifiLastRssi;

// Im Flash gepackt gespeichert (nur so viele Zeichen, wie die Meldungen lang sind), damit es in eine Flash-Seite passt.
#define ERR_PACK_MAX 3900
struct ErrHead { uint16_t ver, count; uint32_t crash, wdt, brown, wifi; };

size_t errPack(const ErrStore& st, uint8_t* out, size_t maxLen) {
  size_t need = sizeof(ErrHead); int n = 0;
  for (int k = 0; k < st.count; k++) {                   // vom neuesten rückwärts: was passt noch hinein?
    size_t l = sizeof(ErrMeta) + 1 + strnlen(st.e[(st.head + ERR_N - 1 - k) % ERR_N].m, ERR_LEN - 1);
    if (need + l > maxLen) break;
    need += l; n++;
  }
  ErrHead h = {2, (uint16_t)n, st.crash, st.wdt, st.brown, st.wifi};
  memcpy(out, &h, sizeof(h));
  size_t o = sizeof(h);
  for (int k = n - 1; k >= 0; k--) {                     // ältester zuerst
    const ErrEntry& e = st.e[(st.head + ERR_N - 1 - k) % ERR_N];
    uint8_t l = strnlen(e.m, ERR_LEN - 1);
    memcpy(out + o, static_cast<const ErrMeta*>(&e), sizeof(ErrMeta)); o += sizeof(ErrMeta);
    out[o++] = l; memcpy(out + o, e.m, l); o += l;
  }
  return o;
}
bool errUnpack(ErrStore& st, const uint8_t* in, size_t len) {
  memset(&st, 0, sizeof(st)); st.ver = 2;
  ErrHead h;
  if (len < sizeof(h)) return false;
  memcpy(&h, in, sizeof(h));
  if (h.ver != 2 || h.count > ERR_N) return false;
  st.crash = h.crash; st.wdt = h.wdt; st.brown = h.brown; st.wifi = h.wifi;
  size_t o = sizeof(h);
  for (int i = 0; i < h.count; i++) {
    if (o + sizeof(ErrMeta) + 1 > len) break;
    ErrEntry& e = st.e[i];
    memcpy(static_cast<ErrMeta*>(&e), in + o, sizeof(ErrMeta)); o += sizeof(ErrMeta);
    uint8_t l = in[o++];
    if (l >= ERR_LEN || o + l > len) { memset(&e, 0, sizeof(e)); break; }
    memcpy(e.m, in + o, l); e.m[l] = 0; o += l;
    e.fw[sizeof(e.fw) - 1] = 0;
    st.count = i + 1;
  }
  st.head = st.count % ERR_N;
  return true;
}
void errFromOld(ErrStore& st, const ErrStoreOld& a) {    // Einträge aus v1.4.0 und älter übernehmen
  memset(&st, 0, sizeof(st)); st.ver = 2;
  if (a.ver != 1 || a.head >= ERR_N || a.count > ERR_N) return;
  st.crash = a.crash; st.wdt = a.wdt; st.brown = a.brown; st.wifi = a.wifi;
  for (int k = a.count - 1; k >= 0; k--) {
    const ErrOld& x = a.e[(a.head + ERR_N - 1 - k) % ERR_N];
    ErrEntry& e = st.e[st.count++];
    e.t0 = e.t = x.t; e.up0 = e.up = x.up; e.boot = x.boot; e.count = x.count; e.lvl = x.lvl; e.mode = 255;
    memcpy(e.m, x.m, sizeof(x.m)); e.m[sizeof(x.m) - 1] = 0;
  }
  st.head = st.count % ERR_N;
}
// ---- Ende Speicherformat ----

void errLoad() {
  Preferences p;
  memset(&errs, 0, sizeof(errs)); errs.ver = 2;
  if (!p.begin("teddyerr", false)) return;
  size_t n = p.getBytesLength("st2");
  if (n >= sizeof(ErrHead) && n <= ERR_PACK_MAX) {
    uint8_t* b = (uint8_t*)malloc(n);
    if (b) { p.getBytes("st2", b, n); errUnpack(errs, b, n); free(b); }
  } else if (p.getBytesLength("st") == sizeof(ErrStoreOld)) {
    ErrStoreOld* a = (ErrStoreOld*)malloc(sizeof(ErrStoreOld));
    if (a) { p.getBytes("st", a, sizeof(*a)); errFromOld(errs, *a); free(a); errDirty = true; }
  }
  p.end();
}

void errSave() {
  uint8_t* b = (uint8_t*)malloc(ERR_PACK_MAX);
  errSavedAt = millis();
  if (!b) return;
  portENTER_CRITICAL(&logMux); size_t n = errPack(errs, b, ERR_PACK_MAX); errDirty = false; portEXIT_CRITICAL(&logMux);
  Preferences p;
  if (p.begin("teddyerr", false)) {
    if (p.isKey("st")) p.remove("st");                   // altes Format
    if (p.putBytes("st2", b, n) != n) Serial.println("[Protokoll] Fehlerprotokoll nicht gespeichert (Flash voll?)");
    p.end();
  }
  free(b);
}

void logInit() {
  if (logRing.magic != LOG_MAGIC || logRing.head >= LOG_N || logRing.count > LOG_N) {
    memset(&logRing, 0, sizeof(logRing));
    logRing.magic = LOG_MAGIC;
  }
  logRing.boot++;
  errLoad();
}

// Vergleich ohne Ziffern: "[Touch] 5 Störimpulse" und "[Touch] 12 Störimpulse" gelten als gleich.
// Beim Zugang zählt jede Adresse für sich.
bool errSame(const char* a, const char* b) {
  if (!strncmp(a, "[Zugang]", 8)) return !strcmp(a, b);
  while (*a || *b) {
    while (isDigit(*a)) a++;
    while (isDigit(*b)) b++;
    if (*a != *b) return false;
    if (!*a) return true;
    a++; b++;
  }
  return true;
}

// Neuer Eintrag; steht dieselbe Meldung schon unter den letzten 4 (z. B. WLAN weg / wieder da im Wechsel), wird sie hochgezählt
void errInsert(ErrStore& st, const ErrEntry& n, bool merge) {
  if (merge) for (int k = 0; k < 4 && k < st.count; k++) {
    int i = (st.head + ERR_N - 1 - k) % ERR_N;
    if (st.e[i].boot != n.boot || !errSame(st.e[i].m, n.m)) continue;
    ErrEntry x = st.e[i];
    for (; k > 0; k--) { int j = (i + 1) % ERR_N; st.e[i] = st.e[j]; i = j; }   // nach vorn holen
    uint16_t c = x.count < 65535 ? x.count + 1 : x.count;
    uint32_t t0 = x.t0, up0 = x.up0; uint8_t lvl = max(x.lvl, n.lvl);
    x = n; x.count = c; x.t0 = t0; x.up0 = up0; x.lvl = lvl;
    st.e[i] = x;
    return;
  }
  st.e[st.head] = n;
  st.head = (st.head + 1) % ERR_N;
  if (st.count < ERR_N) st.count++;
}
// ---- Ende Zusammenfassen ----

void errAdd(uint8_t lvl, const char* msg, uint32_t t) {
  ErrEntry n; memset(&n, 0, sizeof(n));
  n.t0 = n.t = t; n.up0 = n.up = millis(); n.boot = logRing.boot; n.count = 1; n.lvl = lvl;
  n.mode = (uint8_t)mode; n.rssi = wifiLastRssi; n.heapKB = ESP.getFreeHeap() / 1024;
  strncpy(n.fw, FW_VERSION, sizeof(n.fw) - 1);
  size_t l = strlen(msg);
  if (l > ERR_LEN - 1) { l = ERR_LEN - 1; while (l > 0 && ((uint8_t)msg[l] & 0xC0) == 0x80) l--; }
  memcpy(n.m, msg, l);
  portENTER_CRITICAL(&logMux);
  errInsert(errs, n, errMerge);
  errDirty = true;
  portEXIT_CRITICAL(&logMux);
}

void logAdd(uint8_t lvl, const char* msg, bool keep = false) {
  uint32_t t = time(nullptr) > 1700000000 ? (uint32_t)time(nullptr) : 0;
  portENTER_CRITICAL(&logMux);
  LogEntry& e = logRing.e[logRing.head];
  e.t = t; e.up = millis(); e.boot = logRing.boot; e.lvl = lvl;
  size_t n = strlen(msg);
  if (n > LOG_LEN - 1) {                               // UTF-8-sicher kürzen
    n = LOG_LEN - 1;
    while (n > 0 && ((uint8_t)msg[n] & 0xC0) == 0x80) n--;
  }
  memcpy(e.m, msg, n); e.m[n] = 0;
  logRing.head = (logRing.head + 1) % LOG_N;
  if (logRing.count < LOG_N) logRing.count++;
  if (lvl == LOG_WARN) bootWarn++;
  if (lvl == LOG_ERR) bootErr++;
  portEXIT_CRITICAL(&logMux);
  if (lvl >= LOG_WARN || keep) errAdd(lvl, msg, t);
}

void vplog(uint8_t lvl, const char* fmt, va_list ap, bool keep = false) {
  char b[160];
  vsnprintf(b, sizeof(b), fmt, ap);
  size_t n = strlen(b);
  while (n && (b[n - 1] == '\n' || b[n - 1] == '\r')) b[--n] = 0;
  Serial.printf("%s%s\n", lvl == LOG_ERR ? "FEHLER " : lvl == LOG_WARN ? "WARNUNG " : "", b);
  logAdd(lvl, b, keep);
  crashCtx.up = millis(); crashCtx.heapNow = ESP.getFreeHeap(); crashCtx.heapMin = ESP.getMinFreeHeap();   // auch schon beim Start
}
// wie Serial.printf, schreibt zusätzlich ins Protokoll (pwarn/perr auch ins Fehlerprotokoll)
void plog(const char* fmt, ...)  { va_list ap; va_start(ap, fmt); vplog(LOG_INFO, fmt, ap); va_end(ap); }
void pwarn(const char* fmt, ...) { va_list ap; va_start(ap, fmt); vplog(LOG_WARN, fmt, ap); va_end(ap); }
// normale Meldung, die auch ins Fehlerprotokoll soll (z. B. "wieder verbunden")
void pnote(const char* fmt, ...) { va_list ap; va_start(ap, fmt); vplog(LOG_INFO, fmt, ap, true); va_end(ap); }
void perr(const char* fmt, ...)  { va_list ap; va_start(ap, fmt); vplog(LOG_ERR, fmt, ap); va_end(ap); }

const char* resetReasonText() {
  switch (esp_reset_reason()) {
    case ESP_RST_POWERON:   return "Einschalten";
    case ESP_RST_SW:        return "Neustart (Software/Update)";
    case ESP_RST_PANIC:     return "Absturz";
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT:       return "Watchdog";
    case ESP_RST_BROWNOUT:  return "Spannungseinbruch (Brownout)";
    case ESP_RST_DEEPSLEEP: return "Aufwachen";
    case ESP_RST_EXT:       return "Reset-Taste";
    default:                return "unbekannt";
  }
}

String durText(uint32_t sec) {
  char b[24];
  if (sec < 120) snprintf(b, sizeof(b), "%lu s", (unsigned long)sec);
  else if (sec < 7200) snprintf(b, sizeof(b), "%lu min", (unsigned long)(sec / 60));
  else if (sec < 172800) snprintf(b, sizeof(b), "%lu h", (unsigned long)(sec / 3600));
  else snprintf(b, sizeof(b), "%lu Tage", (unsigned long)(sec / 86400));
  return b;
}

// Nach einem Absturz liegt ein Speicherabbild im Flash. Daraus die Stelle ins Protokoll schreiben;
// mit der .elf-Datei des Releases lässt sie sich in Datei und Zeile übersetzen (tools/absturz.sh).
// Zeilen bewusst kurz: das Fehlerprotokoll speichert 63 Zeichen je Eintrag.
void logCrashSpot(bool now) {
#if CONFIG_ESP_COREDUMP_ENABLE_TO_FLASH && CONFIG_ESP_COREDUMP_DATA_FORMAT_ELF
  if (esp_core_dump_image_check() != ESP_OK) return;
  esp_core_dump_summary_t* c = (esp_core_dump_summary_t*)calloc(1, sizeof(esp_core_dump_summary_t));
  if (!c) return;
  if (esp_core_dump_get_summary(c) == ESP_OK) {
    perr("[Absturz] %s in %.15s, Bau %.8s", now ? "Stelle" : "früherer", c->exc_task, (const char*)c->app_elf_sha256);
    char reason[100] = "";
    if (esp_core_dump_get_panic_reason(reason, sizeof(reason)) == ESP_OK && reason[0]) perr("[Absturz] Grund: %s", reason);
    // Programmadresse, Rücksprung und mögliche Rücksprünge aus dem Stapel, je 5 pro Zeile
    uint32_t a[15]; int n = 0;
    a[n++] = c->exc_pc; a[n++] = c->ex_info.ra;
    uint32_t words = min<uint32_t>(c->exc_bt_info.dump_size, sizeof(c->exc_bt_info.stackdump)) / 4;
    for (uint32_t i = 0; i < words && n < 15; i++) {
      uint32_t v; memcpy(&v, (const uint8_t*)c->exc_bt_info.stackdump + i * 4, 4);
      if ((v >= 0x42000000 && v < 0x42200000) || (v >= 0x40380000 && v < 0x403A0000)) a[n++] = v;
    }
    for (int k = 0; k < n; k += 5) {
      char l[56]; int len = 0;
      for (int i = k; i < n && i < k + 5; i++) len += snprintf(l + len, sizeof(l) - len, " %08lx", (unsigned long)a[i]);
      perr("[Absturz] %c%s", "ABC"[k / 5], l);
    }
  }
  free(c);
  esp_core_dump_image_erase();                          // nur einmal melden
#endif
}

// beim Start: Startgrund protokollieren, bei Absturz/Watchdog/Brownout mit Umgebung als Fehler
void logBoot() {
  esp_reset_reason_t r = esp_reset_reason();
  bool bad = r == ESP_RST_PANIC || r == ESP_RST_INT_WDT || r == ESP_RST_TASK_WDT || r == ESP_RST_WDT || r == ESP_RST_BROWNOUT;
  if (r == ESP_RST_PANIC) errs.crash++;
  else if (r == ESP_RST_BROWNOUT) errs.brown++;
  else if (bad) errs.wdt++;
  CrashCtx before = crashCtx;                           // sichern, bevor neue Meldungen "last" überschreiben
  before.uri[sizeof(before.uri) - 1] = 0;
  int prev[4], np = 0;                                  // letzte Meldungen vor dem Absturz (stehen noch im RTC-Speicher)
  for (int k = 0; k < logRing.count && np < 4; k++) {
    int i = (logRing.head + LOG_N - 1 - k) % LOG_N;
    if (logRing.e[i].boot == (uint16_t)(logRing.boot - 1)) prev[np++] = i; else break;
  }
  if (!bad) plog("[Start] TeddyBuddy v" FW_VERSION " - %s", resetReasonText());
  else {
    perr("[Start] TeddyBuddy v" FW_VERSION " - %s", resetReasonText());
    if (before.magic == CRASH_MAGIC) {
      uint8_t m = before.mode < (sizeof(MODE_NAMES) / sizeof(MODE_NAMES[0])) ? before.mode : 0;
      char sig[24] = "";
      if (before.rssi < 0) snprintf(sig, sizeof(sig), ", Signal %d dBm", before.rssi);
      perr("[Absturz] zuvor: %s, Laufzeit %s, frei %lu KB (min. %lu KB)%s", MODE_NAMES[m], durText(before.up / 1000).c_str(),
           (unsigned long)(before.heapNow / 1024), (unsigned long)(before.heapMin / 1024), sig);
      if (before.uri[0]) perr("[Absturz] %s Dashboard-Aufruf: %s", before.inWeb ? "mitten im" : "letzter", before.uri);
      for (int k = np - 1; k >= 0; k--) {
        LogEntry e = logRing.e[prev[k]]; e.m[LOG_LEN - 1] = 0;
        perr("[Absturz] %s davor: %s", durText(before.up > e.up ? (before.up - e.up) / 1000 : 0).c_str(), e.m);
      }
    }
  }
  logCrashSpot(bad);
  memset(&crashCtx, 0, sizeof(crashCtx));
  crashCtx.magic = CRASH_MAGIC;
  errMerge = true;
  if (bad || errDirty) errSave();                                   // sofort sichern – falls gleich wieder etwas passiert
}

// Neustart mit vorher gesichertem Fehlerprotokoll
void safeRestart() {
  if (errDirty) errSave();
  delay(20);
  ESP.restart();
}

// im loop(): Absturz-Umgebung mitschreiben, Speicher überwachen, Fehlerprotokoll sichern, Zeiten nachtragen
void logLoop() {
  static uint32_t lastCtx = 0, lastHeap = 0;
  static bool heapWarned = false, timesFixed = false;
  if (since(lastCtx) >= 1000) {
    lastCtx = millis();
    crashCtx.up = millis(); crashCtx.mode = (uint8_t)mode; crashCtx.rssi = wifiLastRssi;
    crashCtx.heapNow = ESP.getFreeHeap(); crashCtx.heapMin = ESP.getMinFreeHeap();
  }
  if (since(lastHeap) >= 10000) {
    lastHeap = millis();
    uint32_t fr = ESP.getFreeHeap();
    if (!heapWarned && fr < 25000) { heapWarned = true; pwarn("[Speicher] nur noch %lu KB frei", (unsigned long)(fr / 1024)); }
    if (heapWarned && fr > 40000) heapWarned = false;
  }
  if (!timesFixed && timeValid()) {                    // Einträge vor dem Uhrzeit-Abgleich bekommen ihre Uhrzeit
    timesFixed = true;
    uint32_t now = (uint32_t)time(nullptr), ms = millis();
    portENTER_CRITICAL(&logMux);
    for (int i = 0; i < LOG_N; i++) { LogEntry& e = logRing.e[i]; if (e.boot == logRing.boot && !e.t) e.t = now - (ms - e.up) / 1000; }
    for (int i = 0; i < ERR_N; i++) { ErrEntry& e = errs.e[i]; if (e.boot == logRing.boot && e.count && (!e.t || !e.t0)) { if (!e.t) e.t = now - (ms - e.up) / 1000; if (!e.t0) e.t0 = now - (ms - e.up0) / 1000; errDirty = true; } }
    portEXIT_CRITICAL(&logMux);
  }
  static bool noTime = false;                          // ohne Uhrzeit stehen Wecker, Sprüche und besondere Tage still
  if (!noTime && !timeValid() && millis() > 300000UL && WiFi.status() == WL_CONNECTED) {
    noTime = true; pwarn("[Zeit] seit 5 min keine Uhrzeit vom Zeitserver - Wecker, Sprüche und besondere Tage warten");
  }
  if (noTime && timeValid()) { noTime = false; pnote("[Zeit] Uhrzeit ist jetzt da"); }
  if (errDirty && (!errSavedAt || since(errSavedAt) > 30000)) errSave();
}

String logTimeT(uint32_t t, uint32_t up) {
  char b[32];
  if (t) { time_t tt = t; struct tm lt; localtime_r(&tt, &lt); strftime(b, sizeof(b), "%d.%m. %H:%M:%S", &lt); }
  else snprintf(b, sizeof(b), "Start+%lus", (unsigned long)(up / 1000));
  return b;
}
String logTime(const LogEntry& e) { return logTimeT(e.t, e.up); }

void sendJson(const String& s, int code = 200);
void sendOk();
// /api/log: Protokoll (neueste zuerst) · ?err=1 Fehlerprotokoll · ?txt=1 als Textdatei · ?clear=1 leeren
void handleLog() {
  bool err = server.hasArg("err"), txt = server.hasArg("txt");
  if (server.hasArg("clear")) {
    if (err) {
      portENTER_CRITICAL(&logMux); memset(&errs, 0, sizeof(errs)); errs.ver = 2; portEXIT_CRITICAL(&logMux);
      errSave();
      plog("[Fehlerprotokoll] geleert");
    } else {
      portENTER_CRITICAL(&logMux); logRing.head = 0; logRing.count = 0; portEXIT_CRITICAL(&logMux);
      plog("[Protokoll] geleert");
    }
    sendOk(); return;
  }
  static const char* const LVL[3] = {"", "WARNUNG ", "FEHLER  "};
  String o; o.reserve(err ? 10000 : txt ? 5200 : 6400);
  if (err) {
    if (!txt) {
      o = "{\"ok\":true,\"boot\":" + String(logRing.boot) + ",\"crash\":" + String(errs.crash) + ",\"wdt\":" + String(errs.wdt) +
          ",\"brown\":" + String(errs.brown) + ",\"wifi\":" + String(errs.wifi) + ",\"entries\":[";
    } else {
      o = "TeddyBuddy " FW_VERSION " - Fehlerprotokoll (" + cfg.host + ")\r\nAbstürze " + String(errs.crash) + ", Watchdog " + String(errs.wdt) +
          ", Spannungseinbrüche " + String(errs.brown) + ", WLAN-Abbrüche " + String(errs.wifi) + "\r\n\r\n";
    }
    for (int k = 0; k < errs.count; k++) {
      int i = (errs.head - 1 - k + ERR_N) % ERR_N;
      ErrEntry e; portENTER_CRITICAL(&logMux); e = errs.e[i]; portEXIT_CRITICAL(&logMux);
      String cnt = e.count > 1 ? String(" (") + e.count + "x)" : String("");
      String ctx;                                        // Zustand beim (letzten) Auftreten
      if (e.mode < sizeof(MODE_NAMES) / sizeof(MODE_NAMES[0])) {
        ctx = String("Anzeige ") + MODE_NAMES[e.mode] + ", läuft seit " + durText(e.up / 1000) + ", " + String(e.heapKB) + " KB frei";
        if (e.rssi < 0) ctx += ", Signal " + String(e.rssi) + " dBm";
        ctx += String(", v") + e.fw;
      }
      String first = e.count > 1 && (e.t0 != e.t || !e.t) ? logTimeT(e.t0, e.up0) : String("");
      if (txt) {
        o += logTimeT(e.t, e.up) + "  " + LVL[min<uint8_t>(e.lvl, 2)] + e.m + cnt + "\r\n";
        if (first.length()) o += "                  zuerst " + first + "\r\n";
        if (ctx.length()) o += "                  " + ctx + "\r\n";
        continue;
      }
      if (k) o += ",";
      o += "{\"t\":\"" + logTimeT(e.t, e.up) + "\",\"t0\":\"" + first + "\",\"c\":\"" + ctx + "\",\"b\":" + String(e.boot) + ",\"l\":" + String(e.lvl) + ",\"n\":" + String(e.count) +
           ",\"m\":\"" + jsonEsc(e.m) + "\"}";
    }
  } else {
    if (!txt) o = "{\"ok\":true,\"boot\":" + String(logRing.boot) + ",\"entries\":[";
    else o = "TeddyBuddy " FW_VERSION " - Protokoll (" + cfg.host + ")\r\n";
    for (int k = 0; k < logRing.count; k++) {
      int i = (logRing.head - 1 - k + LOG_N) % LOG_N;
      LogEntry e; portENTER_CRITICAL(&logMux); e = logRing.e[i]; portEXIT_CRITICAL(&logMux);
      if (txt) { o += logTime(e) + "  " + LVL[min<uint8_t>(e.lvl, 2)] + String(e.m) + "\r\n"; continue; }
      if (k) o += ",";
      o += "{\"t\":\"" + logTime(e) + "\",\"b\":" + String(e.boot) + ",\"l\":" + String(e.lvl) + ",\"m\":\"" + jsonEsc(e.m) + "\"}";
    }
  }
  if (txt) {
    server.sendHeader("Content-Disposition", err ? "attachment; filename=\"teddybuddy-fehlerprotokoll.txt\"" : "attachment; filename=\"teddybuddy-protokoll.txt\"");
    server.send(200, "text/plain; charset=utf-8", o);
  } else { o += "]}"; sendJson(o); }
}

// =====================================================================
//  Einstellungen (NVS / Preferences)
// =====================================================================
// Besondere Tage: siehe festtage.h
void   festDefaults();
bool   festParse(const String& s);
String festString();

void loadSettings() {
  prefs.begin("teddybuddy", false);
  cfg.ssid        = prefs.getString("ssid", "");
  cfg.pass        = prefs.getString("pass", "");
  cfg.host        = sanitizeHost(prefs.getString("host", DEFAULT_HOST));
  cfg.tz          = prefs.getString("tz", DEFAULT_TZ);
  cfg.city        = prefs.getString("city", DEFAULT_CITY);
  cfg.updPw       = prefs.getString("updPw", "");
  cfg.webPw       = prefs.getString("webPw", "");
  cfg.oled        = prefs.getUChar("oled", DEFAULT_OLED);
  // Update von einer Version ohne Erkennung: den dort eingestellten Typ unverändert lassen
  cfg.oledAuto    = prefs.getBool("oledAuto", !prefs.isKey("oled"));
  cfg.wifiProven  = prefs.getBool("wifiOk", prefs.isKey("ssid"));
  cfg.updAuto     = prefs.getBool("updAuto", true);
  cfg.txPow       = min<uint8_t>(prefs.getUChar("txPow", 0), 2);
  cfg.flip        = prefs.getBool("flip", false);
  cfg.bright      = constrain(prefs.getUChar("bright", 80), 1, 100);
  cfg.quietOn     = prefs.getBool("qOn", false);
  cfg.quietFrom   = prefs.getUShort("qFrom", 22 * 60) % 1440;
  cfg.quietTo     = prefs.getUShort("qTo", 7 * 60) % 1440;
  cfg.quietBright = constrain(prefs.getUChar("qBright", 5), 1, 100);
  cfg.quietMute   = prefs.getBool("qMute", true);
  cfg.quietNoVibe = prefs.getBool("qNoVibe", true);
  cfg.quietDisp   = min<uint8_t>(prefs.getUChar("qDisp", 1), 3);
  cfg.lat         = prefs.getFloat("lat", DEFAULT_LAT);
  cfg.lon         = prefs.getFloat("lon", DEFAULT_LON);
  cfg.slWeather   = prefs.getBool("slWx", true);
  cfg.festMode    = min<uint8_t>(prefs.getUChar("festMode", 2), 2);
  festDefaults(); festParse(prefs.getString("fest", ""));
  cfg.slForecast  = prefs.getBool("slFc", true);
  cfg.slClock     = prefs.getBool("slClk", true);
  cfg.slWifi      = prefs.getBool("slWifi", true);
  cfg.slIp        = prefs.getBool("slIp", true);
  cfg.slFw        = prefs.getBool("slFw", true);
  cfg.lockInfo    = prefs.getBool("lockInfo", false);
  cfg.infoAuto    = prefs.getUChar("infoAuto", 0);
  cfg.sound       = prefs.getBool("sound", true);
  cfg.vibe        = prefs.getBool("vibe", true);
  cfg.pacSound    = prefs.getBool("pacSound", false);
  cfg.clockStyle  = min<uint8_t>(prefs.getUChar("clkStyle", 0), CS_COUNT - 1);
  cfg.shakeOn     = prefs.getBool("shakeOn", true);
  cfg.shakeSens   = constrain(prefs.getUChar("shakeSens", 3), 1, 5);
  cfg.cycleMode   = min<uint8_t>(prefs.getUChar("cycMode", 0), 2);
  cfg.cycleOrder  = prefs.getUChar("cycOrder", 0) ? 1 : 0;
  cfg.cycleSec    = constrain(prefs.getUChar("cycSec", 6), 2, 60);
  cfg.emoMask     = prefs.getUInt("emoMask", 0xFFFFFFFF);
  cfg.mqSpeed     = constrain(prefs.getUChar("mqSpeed", 5), 1, 10);
  cfg.sleepMin    = prefs.getUChar("sleepMin", 0);
  cfg.alarmMax    = constrain(prefs.getUChar("alMax", 10), 1, 60);
  cfg.evQuiet     = prefs.getBool("evQuiet", false);
  cfg.slEvents    = prefs.getBool("slEv", true);
  cfg.spOn        = prefs.getBool("spOn", false);
  cfg.spFrom      = prefs.getUShort("spFrom", 7 * 60) % 1440;
  cfg.spTo        = prefs.getUShort("spTo", 20 * 60) % 1440;
  cfg.spEvery     = prefs.getUChar("spEvery", 60);
  cfg.spMode      = min<uint8_t>(prefs.getUChar("spMode", 0), 2);
  cfg.slSpruch    = prefs.getBool("slSp", true);
  cfg.fuelKey     = prefs.getString("fuelKey", "");
  cfg.fuelRad     = constrain(prefs.getFloat("fuelRad", 5), 1.0f, 25.0f);
  cfg.slFuel      = prefs.getBool("slFuel", true);
  cfg.spList      = prefs.getString("spList", "");
  prefs.end();
}

void saveSettings() {
  prefs.begin("teddybuddy", false);
  prefs.putString("ssid", cfg.ssid);
  prefs.putString("pass", cfg.pass);
  prefs.putString("host", cfg.host);
  prefs.putString("tz", cfg.tz);
  prefs.putString("city", cfg.city);
  prefs.putString("updPw", cfg.updPw);
  prefs.putString("webPw", cfg.webPw);
  prefs.putUChar("oled", cfg.oled);
  prefs.putBool("oledAuto", cfg.oledAuto);
  prefs.putBool("wifiOk", cfg.wifiProven);
  prefs.putUChar("txPow", cfg.txPow);
  prefs.putBool("updAuto", cfg.updAuto);
  prefs.putBool("flip", cfg.flip);
  prefs.putUChar("bright", cfg.bright);
  prefs.putBool("qOn", cfg.quietOn);
  prefs.putUShort("qFrom", cfg.quietFrom);
  prefs.putUShort("qTo", cfg.quietTo);
  prefs.putUChar("qBright", cfg.quietBright);
  prefs.putBool("qMute", cfg.quietMute);
  prefs.putBool("qNoVibe", cfg.quietNoVibe);
  prefs.putUChar("qDisp", cfg.quietDisp);
  prefs.putFloat("lat", cfg.lat);
  prefs.putFloat("lon", cfg.lon);
  prefs.putBool("slWx", cfg.slWeather);
  prefs.putBool("slFc", cfg.slForecast);
  prefs.putUChar("festMode", cfg.festMode);
  prefs.putString("fest", festString());
  prefs.putBool("slClk", cfg.slClock);
  prefs.putBool("slWifi", cfg.slWifi);
  prefs.putBool("slIp", cfg.slIp);
  prefs.putBool("slFw", cfg.slFw);
  prefs.putBool("lockInfo", cfg.lockInfo);
  prefs.putUChar("infoAuto", cfg.infoAuto);
  prefs.putBool("sound", cfg.sound);
  prefs.putBool("vibe", cfg.vibe);
  prefs.putBool("pacSound", cfg.pacSound);
  prefs.putUChar("clkStyle", cfg.clockStyle);
  prefs.putBool("shakeOn", cfg.shakeOn);
  prefs.putUChar("shakeSens", cfg.shakeSens);
  prefs.putUChar("cycMode", cfg.cycleMode);
  prefs.putUChar("cycOrder", cfg.cycleOrder);
  prefs.putUChar("cycSec", cfg.cycleSec);
  prefs.putUInt("emoMask", cfg.emoMask);
  prefs.putUChar("mqSpeed", cfg.mqSpeed);
  prefs.putUChar("sleepMin", cfg.sleepMin);
  prefs.putUChar("alMax", cfg.alarmMax);
  prefs.putBool("evQuiet", cfg.evQuiet);
  prefs.putBool("slEv", cfg.slEvents);
  prefs.putBool("spOn", cfg.spOn);
  prefs.putUShort("spFrom", cfg.spFrom);
  prefs.putUShort("spTo", cfg.spTo);
  prefs.putUChar("spEvery", cfg.spEvery);
  prefs.putUChar("spMode", cfg.spMode);
  prefs.putBool("slSp", cfg.slSpruch);
  prefs.putString("fuelKey", cfg.fuelKey);
  prefs.putFloat("fuelRad", cfg.fuelRad);
  prefs.putBool("slFuel", cfg.slFuel);
  prefs.putString("spList", cfg.spList);
  prefs.end();
}

void factoryReset() {
  prefs.begin("teddybuddy", false);
  prefs.clear();
  prefs.end();
  Preferences p;                                        // Fehlerprotokoll gehört auch zu den Daten
  if (p.begin("teddyerr", false)) { p.clear(); p.end(); }
  portENTER_CRITICAL(&logMux); memset(&errs, 0, sizeof(errs)); errs.ver = 2; errDirty = false; portEXIT_CRITICAL(&logMux);
}

// =====================================================================
//  Ton & Vibration
// =====================================================================
bool soundOn() { return cfg.sound && !(quietNow && cfg.quietMute); }
bool vibeOn()  { return cfg.vibe && !(quietNow && cfg.quietNoVibe); }

void scheduleHeal(uint32_t inMs);

void beep(uint16_t f, uint16_t ms) {
  if (PIN_BUZZER < 0 || !soundOn() || f == 0) return;
  tone(PIN_BUZZER, f, ms);
  scheduleHeal(ms + 40);
}

void playNotes(const Note* n, uint8_t len) {
  if (PIN_BUZZER < 0 || !soundOn() || ringing()) return;
  nqLen = min<uint8_t>(len, 10);
  for (uint8_t i = 0; i < nqLen; i++) nq[i] = n[i];
  nqPos = 0; nqNext = 0;
}

const Note SND_HAPPY[]  = {{1568, 60}, {2093, 90}};
const Note SND_LOVE[]   = {{1319, 90}, {1568, 90}, {2093, 160}};
const Note SND_NOTIFY[] = {{2093, 80}, {0, 60}, {2637, 120}};
const Note SND_WAKE[]   = {{1047, 60}, {1319, 60}, {1568, 80}};
const Note SND_BOOT[]   = {{1319, 70}, {1760, 110}};
const Note SND_ANGRY[]  = {{220, 90}, {175, 110}, {147, 220}};   // Knurren
const Note SND_UH[]     = {{494, 140}, {440, 140}, {392, 260}};   // "uhhh"

void soundLoop() {
  if (nqPos < nqLen && (int32_t)(millis() - nqNext) >= 0) {
    Note n = nq[nqPos++];
    if (n.f) { tone(PIN_BUZZER, n.f, n.ms); scheduleHeal(n.ms + 40); }
    nqNext = millis() + n.ms + 15;
  }
}

// ---- Melodien für Wecker & Termine ----
// Alle Melodien sind eigene Tonfolgen bzw. gemeinfrei (Happy Birthday, Für Elise).
#define N_C4 262
#define N_E4 330
#define N_F4 349
#define N_G4 392
#define N_GS4 415
#define N_A4 440
#define N_B4 494
#define N_C5 523
#define N_D5 587
#define N_DS5 622
#define N_E5 659
#define N_F5 698
#define N_G5 784
#define N_C6 1047
#define N_E6 1319
#define N_G6 1568
#define N_C7 2093
const Note MEL_BEEP[]    = {{2800, 150}, {0, 850}};
const Note MEL_DOUBLE[]  = {{2800, 100}, {0, 80}, {2800, 100}, {0, 720}};
const Note MEL_CLASSIC[] = {{2400, 70}, {0, 40}, {2400, 70}, {0, 40}, {2400, 70}, {0, 40}, {2400, 70}, {0, 500}};
const Note MEL_GONG[]    = {{N_E5, 500}, {N_C5, 800}, {0, 700}};
const Note MEL_FANFARE[] = {{N_G4, 150}, {N_C5, 150}, {N_E5, 150}, {N_G5, 300}, {N_E5, 150}, {N_G5, 500}, {0, 700}};
const Note MEL_HAPPY[]   = {{N_C5, 120}, {N_E5, 120}, {N_G5, 120}, {N_C6, 240}, {N_G5, 120}, {N_C6, 360}, {0, 600}};
const Note MEL_SOFT[]    = {{N_C5, 300}, {N_E5, 300}, {N_G5, 300}, {N_C6, 600}, {0, 1200}};
const Note MEL_BDAY[]    = {
  {N_G4, 300}, {N_G4, 100}, {N_A4, 400}, {N_G4, 400}, {N_C5, 400}, {N_B4, 800},
  {N_G4, 300}, {N_G4, 100}, {N_A4, 400}, {N_G4, 400}, {N_D5, 400}, {N_C5, 800},
  {N_G4, 300}, {N_G4, 100}, {N_G5, 400}, {N_E5, 400}, {N_C5, 400}, {N_B4, 400}, {N_A4, 800},
  {N_F5, 300}, {N_F5, 100}, {N_E5, 400}, {N_C5, 400}, {N_D5, 400}, {N_C5, 900}, {0, 900}};
const Note MEL_ELISE[]   = {
  {N_E5, 150}, {N_DS5, 150}, {N_E5, 150}, {N_DS5, 150}, {N_E5, 150}, {N_B4, 150}, {N_D5, 150}, {N_C5, 150},
  {N_A4, 300}, {0, 150}, {N_C4, 150}, {N_E4, 150}, {N_A4, 150}, {N_B4, 300}, {0, 150},
  {N_E4, 150}, {N_GS4, 150}, {N_B4, 150}, {N_C5, 300}, {0, 150},
  {N_E4, 150}, {N_E5, 150}, {N_DS5, 150}, {N_E5, 150}, {N_DS5, 150}, {N_E5, 150}, {N_B4, 150}, {N_D5, 150},
  {N_C5, 150}, {N_A4, 450}, {0, 900}};
const Note MEL_ARCADE[]  = {{N_C6, 70}, {N_E6, 70}, {N_G6, 70}, {N_C7, 140}, {0, 60}, {N_G6, 70}, {N_C7, 70}, {2637, 200}, {0, 700}};
#define MEL(a) a, (uint8_t)(sizeof(a) / sizeof(Note))
const Melody MELODIES[] = {
  {"Aus", nullptr, 0},
  {"Piep", MEL(MEL_BEEP)},
  {"Doppelpiep", MEL(MEL_DOUBLE)},
  {"Klassischer Wecker", MEL(MEL_CLASSIC)},
  {"Gong", MEL(MEL_GONG)},
  {"Fanfare", MEL(MEL_FANFARE)},
  {"Fröhlich", MEL(MEL_HAPPY)},
  {"Sanft", MEL(MEL_SOFT)},
  {"Happy Birthday", MEL(MEL_BDAY)},
  {"Für Elise", MEL(MEL_ELISE)},
  {"Arcade", MEL(MEL_ARCADE)},
};
const uint8_t MELODY_COUNT = sizeof(MELODIES) / sizeof(Melody);

const Note* melN = nullptr;
uint8_t  melLen = 0, melPos = 0;
int16_t  melLoops = 0;                 // < 0 = endlos
uint32_t melNext = 0;

// loops: wie oft (‑1 = bis stopMelody). Spielt unabhängig von Ton aus/Ruhemodus –
// ob gespielt werden darf, entscheidet der Aufrufer.
void playMelody(uint8_t id, int16_t loops) {
  if (PIN_BUZZER < 0 || id >= MELODY_COUNT || !MELODIES[id].n) { melN = nullptr; return; }
  nqLen = nqPos = 0;                   // laufende kurze Töne abbrechen
  melN = MELODIES[id].n; melLen = MELODIES[id].len; melPos = 0;
  melLoops = loops ? loops : 1; melNext = millis();
}

void stopMelody() {
  if (melN && PIN_BUZZER >= 0) noTone(PIN_BUZZER);
  melN = nullptr;
}

void melodyLoop() {
  if (!melN || (int32_t)(millis() - melNext) < 0) return;
  if (melPos >= melLen) {
    if (melLoops > 0 && --melLoops == 0) { melN = nullptr; return; }
    melPos = 0;
  }
  Note n = melN[melPos++];
  if (n.f) {
    uint16_t on = n.ms - min<uint16_t>(n.ms / 8, 30);   // kurze Pause zwischen gleichen Tönen
    tone(PIN_BUZZER, n.f, on);
    scheduleHeal(on + 40);
  }
  melNext = millis() + n.ms;
}

extern uint32_t vibeQuietUntil;
void vibrate(uint16_t ms) {
  if (PIN_VIBRO < 0 || !vibeOn()) return;
  digitalWrite(PIN_VIBRO, HIGH);
  vibeOff = millis() + ms;
  vibeQuietUntil = vibeOff + 300;                       // Motor schüttelt den Neigungssensor mit
  if ((int32_t)(vibeOff + 200 - touchQuietUntil) > 0) touchQuietUntil = vibeOff + 200;   // … und stört den Touch
}

void vibeRaw(uint16_t ms) {        // Vibration ohne Ruhemodus-Prüfung (Wecker)
  if (PIN_VIBRO < 0) return;
  digitalWrite(PIN_VIBRO, HIGH);
  vibeOff = millis() + ms;
  vibeQuietUntil = vibeOff + 300;
  if ((int32_t)(vibeOff + 200 - touchQuietUntil) > 0) touchQuietUntil = vibeOff + 200;
}

void vibeLoop() {
  if (vibeOff && (int32_t)(millis() - vibeOff) >= 0) { digitalWrite(PIN_VIBRO, LOW); vibeOff = 0; scheduleHeal(40); }
}

// =====================================================================
//  Display, Helligkeit, Ruhemodus
// =====================================================================
uint8_t probeOled(bool start = true) {
  if (start) Wire.begin(PIN_SDA, PIN_SCL);
  const uint8_t cand[] = {OLED_ADDR, 0x3C, 0x3D};
  for (uint8_t i = 0; i < 3; i++) {
    if (i && cand[i] == cand[0]) continue;
    Wire.beginTransmission(cand[i]);
    if (Wire.endTransmission() == 0) return cand[i];
  }
  return 0;
}

uint8_t  oledAddr = OLED_ADDR;
bool     panelOff = false;          // Display per Power-Save aus (Ruhemodus "Display aus")
uint8_t  dimMask = 0;               // Software-Dimmung (nur 1,3"): 0 aus, 1 = 50 %, 2 = 25 % der Pixel
uint32_t healAt = 0, lastReinit = 0, lastI2CCheck = 0;

// Fehlt das Display (lose, falsch gesteckt, defekt), dauert jede I2C-Übertragung bis zu 50 ms. Ein Bild
// bräuchte dann Sekunden, und WLAN, Dashboard und Touch kämen kaum an die Reihe. Darum werden die Daten
// in dem Fall gar nicht erst gesendet: TeddyBuddy läuft ohne Bild normal weiter.
bool oledFound = false;
u8x8_msg_cb oledByteCb = nullptr;
uint8_t oledNoSend(u8x8_t*, uint8_t, uint8_t, void*) { return 1; }
void oledGate(bool found) {
  oledFound = found;
  d->getU8x8()->byte_cb = found ? oledByteCb : oledNoSend;
}

// Welcher Chip steckt im Display? Zwei Merkmale, das erste ist eindeutig:
//  1. Der SH1106 lässt seinen Bildspeicher über I2C zurücklesen, der SSD1306 nicht (dort kommt nur das Statusbyte).
//  2. Statusbyte, untere 4 Bit (Verfahren wie bei Meshtastic). Manche 1,3"-Displays melden hier denselben Wert wie ein SSD1306.
// Die Größe selbst lässt sich nicht messen: 1,3" hat meist den SH1106, 0,96" den SSD1306, es gibt aber auch 1,3" mit SSD1306.
bool oledCmd3(uint8_t addr, uint8_t a, uint8_t b, uint8_t c) {
  Wire.beginTransmission(addr);
  Wire.write(0x00); Wire.write(a); Wire.write(b); Wire.write(c);
  return Wire.endTransmission() == 0;
}
bool oledRamReadable(uint8_t addr) {
  static const uint8_t PAT[2][4] = {{0xA5, 0x3C, 0x96, 0x0F}, {0x5A, 0xC3, 0x69, 0xF0}};
  bool ok = true;
  for (uint8_t k = 0; k < 2 && ok; k++) {
    ok = oledCmd3(addr, 0xB3, 0x08, 0x12);                 // Seite 3, Spalte 40
    Wire.beginTransmission(addr);
    Wire.write(0x40); Wire.write(PAT[k], 4);
    ok = ok && Wire.endTransmission() == 0 && oledCmd3(addr, 0xB3, 0x08, 0x12);
    Wire.beginTransmission(addr);
    Wire.write(0x40);                                      // ab jetzt Daten statt Status
    if (!ok || Wire.endTransmission(false) != 0 || Wire.requestFrom((int)addr, 5) != 5) { ok = false; break; }
    uint8_t v[5]; for (uint8_t i = 0; i < 5; i++) v[i] = Wire.read();
    ok = !memcmp(v + 1, PAT[k], 4) || !memcmp(v, PAT[k], 4);   // das erste Byte ist laut Datenblatt ein Leerbyte
  }
  oledCmd3(addr, 0xB3, 0x08, 0x12);                        // Prüfmuster wieder löschen
  Wire.beginTransmission(addr);
  Wire.write(0x40); for (uint8_t i = 0; i < 4; i++) Wire.write(0x00);
  Wire.endTransmission();
  return ok;
}

// 1 = SH1106, 0 = SSD1306, -1 = nicht eindeutig
int detectOled(uint8_t addr) {
  int prev = -1, res = -1, st = -1;
  for (uint8_t k = 0; k < 5; k++) {
    Wire.beginTransmission(addr);
    Wire.write(0x00);
    if (Wire.endTransmission() != 0 || Wire.requestFrom((int)addr, 1) != 1) break;
    st = Wire.read();
    int v = st & 0x0F;
    if (v == prev) { res = (v == 0x08 || v == 0x00) ? 1 : (v >= 0x03 && v <= 0x07) ? 0 : -1; break; }
    prev = v;
    delay(2);
  }
  bool ram = oledRamReadable(addr);
  if (ram) res = 1;
  plog("[OLED] Erkennung: %s (Status 0x%02X, Speicher %s)", res < 0 ? "unklar" : res ? "SH1106" : "SSD1306", st & 0xFF, ram ? "lesbar" : "nicht lesbar");
  return res;
}

// Beschriftung: Selbst erkannt ist nur der Chip, die Größe ist dann eine Vermutung
const char* oledName() {
  if (cfg.oledAuto) return cfg.oled ? "SH1106 (meist 1,3\")" : "SSD1306 (meist 0,96\")";
  return cfg.oled ? "1,3\" SH1106" : "0,96\" SSD1306";
}

// Helligkeit in % setzen.
//  0,96" SSD1306: unter ~15 % zusätzlich Precharge/VCOMH absenken (funktioniert dort gut).
//  1,3"  SH1106 : KEINE Register-Eingriffe (die schalten ihn praktisch ab) – nur Kontrast und
//                 bei niedrigen Stufen Software-Dimmung (es leuchtet nur jedes 2./4. Pixel).
void setPanelLevel(int pct) {
  pct = constrain(pct, 1, 100);
  if (pct == panelLevel) return;
  panelLevel = pct;
  if (cfg.oled == 1) {
    dimMask = pct < 5 ? 2 : pct < 12 ? 1 : 0;
    d->setContrast(map(pct, 1, 100, 1, 255));
    return;
  }
  dimMask = 0;
  bool deep = pct <= 15;
  uint8_t contrast = deep ? map(pct, 1, 15, 0, 60) : map(pct, 16, 100, 20, 255);
  if (deep != deepDim) {
    deepDim = deep;
    d->sendF("ca", 0xD9, deep ? 0x11 : 0xF1);
    d->sendF("ca", 0xDB, deep ? 0x00 : 0x40);
  }
  d->setContrast(contrast);
}

void applyDimMask() {
  if (!dimMask) return;
  uint8_t* buf = d->getBufferPtr();
  static const uint8_t M25[4] = {0x11, 0x88, 0x44, 0x22};
  for (int x = 0; x < 128; x++) {
    uint8_t m = dimMask == 1 ? ((x & 1) ? 0xAA : 0x55) : M25[x & 3];
    for (int page = 0; page < 8; page++) buf[page * 128 + x] &= m;
  }
}

// ---- Selbstheilung (vor allem für 1,3"-SH1106) ----
// Ein Piepen oder der Vibrationsmotor kann die Versorgung kurz einbrechen lassen bzw. die
// I2C-Leitungen stören. Der SH1106 verliert dann seine Einstellungen und geht aus.
// Deshalb: nach Ton/Vibration und regelmäßig die Original-Initialisierung neu senden.
void scheduleHeal(uint32_t inMs) {
  uint32_t t = millis() + inMs;
  if ((int32_t)(t + 60 - touchQuietUntil) > 0) touchQuietUntil = t + 60;   // Summer kann den Touch-Sensor stören
  if (!healAt || (int32_t)(t - healAt) > 0) healAt = t;
}

void displayReinit() {
  d->initDisplay();                                   // komplette Init-Sequenz des Controllers
  d->setFlipMode(cfg.flip ? 1 : 0);
  d->setPowerSave(panelOff ? 1 : 0);
  int lv = panelLevel; panelLevel = -1; deepDim = false;
  setPanelLevel(lv);
  lastReinit = millis();
}

// Sanft wiederbeleben (SH1106): dieselben Register wie die Init-Sequenz, aber OHNE "Display aus"
// und gleich mit der aktuellen Helligkeit, danach sofort das aktuelle Bild senden.
// Hat der Controller durch einen Spannungseinbruch seine Einstellungen verloren, ist er danach wieder da –
// war alles in Ordnung, sieht man nichts (kein Aufblitzen, kein Helligkeitssprung).
void displayHeal() {
  if (!d || !oledFound) return;
  uint8_t contrast = map(max(panelLevel, 1), 1, 100, 1, 255);
  d->sendF("cacacaccacacacacacccc", 0xD5, 0x80, 0xA8, 0x3F, 0xD3, 0x00, 0x40, 0x20, 0x00,
           0xDA, 0x12, 0x81, contrast, 0xD9, 0xF1, 0xDB, 0x40, 0x2E, 0xA4, 0xA6, panelOff ? 0xAE : 0xAF);
  d->setFlipMode(cfg.flip ? 1 : 0);
  if (!panelOff) d->sendBuffer();                       // Bildspeicher sofort wieder füllen
  lastReinit = millis();
}

// SH1106-Statusbyte lesen (Bit 6 = Display aus). Lesen ändert am Bild nichts.
// -1 = keine Antwort vom Display.
int oledStatus() {
  Wire.beginTransmission(oledAddr);
  Wire.write(0x00);                                     // Steuerbyte: Befehl/Status
  if (Wire.endTransmission(false) != 0) return -1;
  if (Wire.requestFrom((int)oledAddr, 1) != 1) return -1;
  return Wire.read();
}

uint32_t oledHeals = 0;          // wie oft das Display wiederbelebt werden musste (Status/Protokoll)
uint8_t  oledStatusMode = 0;     // 0 = noch unklar, 1 = Statusbyte zuverlässig, 2 = nicht lesbar -> nur nach Tönen

// Prüfen, ob der SH1106 noch an ist – und nur dann eingreifen, wenn er wirklich ausgefallen ist.
void sh1106Check(const char* why) {
  if (panelOff) return;
  int st = oledStatus();
  if (st < 0) return;                                   // keine Antwort: das erledigt die I2C-Prüfung
  if (oledStatusMode == 2) {                            // Status nicht nutzbar: nach Tönen blind (sanft) setzen
    if (*why) displayHeal();
    return;
  }
  if (!(st & 0x40)) return;                             // läuft
  delay(2);
  st = oledStatus();
  if (st < 0 || !(st & 0x40)) return;                   // Fehlmessung
  displayHeal();                                        // war wirklich aus -> wiederbeleben
  oledHeals++;
  delay(2);
  int st2 = oledStatus();
  if (st2 >= 0 && (st2 & 0x40)) {                       // meldet weiter "aus", obwohl sichtbar an -> Status unbrauchbar
    oledStatusMode = 2;
    plog("[OLED] Statusbyte nicht nutzbar - Schutz nur noch nach Tönen");
    return;
  }
  oledStatusMode = 1;
  static uint32_t lastLog = 0;
  if (!lastLog || since(lastLog) > 60000) { lastLog = millis(); pwarn("[OLED] Display war aus%s - wieder an (%lu x)", why, (unsigned long)oledHeals); }
}

void oledStart();
void displayHealth() {
  if (mode == M_UPDATE || !d) return;
  if (healAt && (int32_t)(millis() - healAt) >= 0) {   // nach Ton/Vibration
    healAt = 0;
    if (cfg.oled == 1 && oledFound) sh1106Check(" (nach Ton/Vibration)");
  }
  if (since(lastI2CCheck) > (oledFound ? 2000 : 5000)) {   // antwortet das Display noch / wieder?
    lastI2CCheck = millis();
    uint8_t a = probeOled(false);
    if (!a && oledFound) {                             // Bus kann hängen: einmal neu starten
      Wire.end();
      a = probeOled();
      if (!a) {
        perr("[OLED] keine Antwort - laufe ohne Bild weiter, Verkabelung prüfen");
        oledGate(false);
        return;
      }
      oledHeals++;
      oledStart();
    } else if (a && !oledFound) {                      // (wieder) da
      oledAddr = a;
      int t = cfg.oledAuto ? detectOled(a) : -1;
      if (t >= 0 && t != cfg.oled) {
        cfg.oled = t; saveSettings();
        plog("[OLED] anderes Display erkannt - Neustart");
        delay(100); safeRestart();
      }
      plog("[OLED] gefunden (0x%02X)", a);
      oledStart();
    } else if (a && cfg.oled == 1 && since(lastReinit) > 3000) {
      lastReinit = millis();
      sh1106Check("");                                 // regelmäßig nur nachsehen – kein Senden, kein Flackern
    }
  }
}

// Display (neu) starten: Übertragung freigeben, Controller einrichten, aktuelles Bild senden
void oledStart() {
  oledGate(true);
  d->setI2CAddress(oledAddr * 2);
  uint8_t keep[1024]; memcpy(keep, d->getBufferPtr(), sizeof(keep));   // begin() leert den Bildspeicher
  d->begin();
  displayReinit();
  memcpy(d->getBufferPtr(), keep, sizeof(keep));
  if (!panelOff) d->sendBuffer();
}

void initDisplay() {
  uint8_t addr = probeOled();
  bool found = addr != 0;
  if (!found) addr = OLED_ADDR;
  if (found && cfg.oledAuto) {
    int t = detectOled(addr);
    if (t >= 0) cfg.oled = t;
  }
  if (found) plog("[OLED] Typ: %s, I2C-Adresse: 0x%02X", oledName(), addr);
  else perr("[OLED] kein Display gefunden (SDA=GPIO%d, SCL=GPIO%d) - laufe ohne Bild weiter", PIN_SDA, PIN_SCL);
  oledAddr = addr;
  if (cfg.oled == 1) d = new U8G2_SH1106_128X64_NONAME_F_HW_I2C(U8G2_R0, U8X8_PIN_NONE, PIN_SCL, PIN_SDA);
  else               d = new U8G2_SSD1306_128X64_NONAME_F_HW_I2C(U8G2_R0, U8X8_PIN_NONE, PIN_SCL, PIN_SDA);
  oledByteCb = d->getU8x8()->byte_cb;
  oledGate(found);
  d->setI2CAddress(addr * 2);
  d->setBusClock(OLED_I2C_HZ);
  d->begin();
  if (cfg.oled == 1 && found) {                                  // kann das Display seinen Status melden? (einmal beim Start testen)
    d->setPowerSave(1); delay(5); int off = oledStatus();
    d->setPowerSave(0); delay(5); int on = oledStatus();
    oledStatusMode = (off >= 0 && on >= 0 && (off & 0x40) && !(on & 0x40)) ? 1 : 2;
    plog("[OLED] Statusabfrage %s (aus=%d an=%d)", oledStatusMode == 1 ? "funktioniert" : "nicht möglich - Schutz nur nach Tönen",
         off < 0 ? -1 : (off >> 6) & 1, on < 0 ? -1 : (on >> 6) & 1);
  }
  d->setFlipMode(cfg.flip ? 1 : 0);
  d->setFontMode(1);
  setPanelLevel(cfg.bright);
}

bool quietScheduled() {
  if (!cfg.quietOn || !timeValid() || cfg.quietFrom == cfg.quietTo) return false;
  time_t t = time(nullptr); struct tm tm; localtime_r(&t, &tm);
  uint16_t m = tm.tm_hour * 60 + tm.tm_min;
  if (cfg.quietFrom < cfg.quietTo) return m >= cfg.quietFrom && m < cfg.quietTo;
  return m >= cfg.quietFrom || m < cfg.quietTo;   // über Mitternacht
}

void updateQuiet() {
  bool sched = quietScheduled();
  if (sched != quietLastSched) { quietLastSched = sched; quietOverride = -1; }  // Zeitplanwechsel hebt manuelle Wahl auf
  bool was = quietNow;
  quietNow = quietOverride >= 0 ? (quietOverride == 1) : sched;
  if (was != quietNow) plog("[Ruhemodus] %s%s", quietNow ? "an" : "aus", quietOverride >= 0 ? " (manuell)" : " (Zeitplan)");
}

void updateBrightness() {
  int pct = quietNow ? cfg.quietBright : cfg.bright;
  if (mode == M_SLEEP) pct = min(pct, max(1, cfg.bright / 8));
  if (mode == M_ALARM) pct = max<int>(cfg.bright, 60);          // Wecker: hell, auch im Ruhemodus
  if (mode == M_EVENT) pct = max(pct, 25);
  setPanelLevel(pct);
}

void drawCentered(const char* s, int y) {
  int w = d->getUTF8Width(s);
  d->drawUTF8((128 - w) / 2, y, s);
}

void showMsg(const String& a, const String& b, const String& c, uint32_t ms) {
  msgL1 = a; msgL2 = b; msgL3 = c;
  msgUntil = millis() + ms;
  msgReturn = (mode == M_INFO || (mode == M_CLOCK && !quietScreen)) ? mode : M_FACE;
  mode = M_MSG;
}

// ---- Grundformen ----
void drawHeart(float cx, float cy, float s) {          // s = halbe Breite
  int r = max(1, (int)(s * 0.5f + 0.5f));
  int x = (int)cx, y = (int)cy;
  d->drawDisc(x - r, y - r / 2, r);
  d->drawDisc(x + r, y - r / 2, r);
  d->drawTriangle(x - 2 * r, y - r / 2 + 1, x + 2 * r + 1, y - r / 2 + 1, x, y + 2 * r);
}

void drawSparkle(int x, int y, int s) {
  d->drawHLine(x - s, y, 2 * s + 1);
  d->drawVLine(x, y - s, 2 * s + 1);
}

void drawStar(float cx, float cy, float R, float rot) {   // gefüllter 5-zackiger Stern
  float px[10], py[10];
  for (int i = 0; i < 10; i++) {
    float a = rot - PI / 2 + i * PI / 5;
    float r = (i % 2) ? R * 0.45f : R;
    px[i] = cx + cosf(a) * r; py[i] = cy + sinf(a) * r;
  }
  for (int i = 0; i < 10; i++) {
    int j = (i + 1) % 10;
    d->drawTriangle((int)cx, (int)cy, (int)px[i], (int)py[i], (int)px[j], (int)py[j]);
  }
}

void drawEyeBox(float cx, float cy, float w, float h) {
  int iw = max(2, (int)(w + 0.5f)), ih = max(2, (int)(h + 0.5f));
  int x = (int)(cx - iw / 2.0f), y = (int)(cy - ih / 2.0f);
  int r = min(10, (min(iw, ih) - 1) / 2);
  if (r < 1) d->drawBox(x, y, iw, ih);
  else d->drawRBox(x, y, iw, ih, r);
}

// ---- Bärengesicht: Nase, Mund, Bäckchen ----
// Der Bär hat eine eigene Schnauze unter den Augen. Die Lage hängt an der Blickrichtung,
// damit sich das ganze Gesicht mitbewegt.
#define FACE_GAP   56      // Abstand der Augenmitten
#define FACE_EYE_Y 24      // Augenhöhe (Mitte)
#define FACE_NOSE_Y 43     // Nasenmitte
enum Mouth : uint8_t { MO_NONE, MO_SMILE, MO_BIG, MO_SAD, MO_FLAT };

void drawArc2(int x, int y, int r, uint8_t opt) {    // 2 Pixel dicker Bogen
  d->drawCircle(x, y, r, opt);
  d->drawCircle(x, y + 1, r, opt);
}

void drawNose(int mx, int ny) {
  d->drawRBox(mx - 5, ny - 3, 11, 5, 2);
  d->drawTriangle(mx - 4, ny + 1, mx + 5, ny + 1, mx, ny + 4);
}

void drawWave(int mx, int y) {                          // Wellen-Mund
  for (int x = -10; x < 10; x++) {
    int y1 = y + (int)(2 * sinf(x * 0.6f)), y2 = y + (int)(2 * sinf((x + 1) * 0.6f));
    d->drawLine(mx + x, y1, mx + x + 1, y2);
    d->drawLine(mx + x, y1 + 1, mx + x + 1, y2 + 1);
  }
}

// Nase + Mund. mx/ny = Nasenmitte
void drawMuzzle(float fx, float fy, uint8_t mouth) {
  int mx = (int)lroundf(fx), ny = (int)lroundf(fy);
  const uint8_t LO = U8G2_DRAW_LOWER_LEFT | U8G2_DRAW_LOWER_RIGHT;
  const uint8_t UP = U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_UPPER_RIGHT;
  drawNose(mx, ny);
  switch (mouth) {
    case MO_SMILE: d->drawVLine(mx, ny + 4, 3); drawArc2(mx - 4, ny + 5, 4, LO); drawArc2(mx + 4, ny + 5, 4, LO); break;
    case MO_BIG:   d->drawVLine(mx, ny + 4, 3); drawArc2(mx - 5, ny + 5, 5, LO); drawArc2(mx + 5, ny + 5, 5, LO); break;
    case MO_SAD:   d->drawVLine(mx, ny + 4, 4); drawArc2(mx - 5, ny + 12, 5, UP); drawArc2(mx + 5, ny + 12, 5, UP); break;
    case MO_FLAT:  d->drawVLine(mx, ny + 4, 4); d->drawBox(mx - 7, ny + 8, 15, 2); break;
    default: break;
  }
}

void drawBlush(int cx, int cy) {                        // gepunktete Bäckchen
  for (int dy = -2; dy <= 2; dy++)
    for (int dx = -7; dx <= 7; dx++)
      if (dx * dx * 6 + dy * dy * 49 <= 330 && ((cx + dx + cy + dy) & 1)) d->drawPixel(cx + dx, cy + dy);
}

// =====================================================================
//  Gesicht / Emotionen
// =====================================================================
int parseEmotion(String n) {
  n.trim(); n.toLowerCase();
  for (int i = 0; i < E_COUNT; i++) if (n == EMO_NAMES[i]) return i;
  if (n == "kiss" || n == "kuss") return E_KISS;
  if (n == "calm" || n == "tired" || n == "muede") return E_SLEEPY;
  if (n == "happy" || n == "smile") return E_CUTE;
  if (n == "heart" || n == "hearts" || n == "minilove") return E_MINILOVE;
  if (n == "animelove") return E_ANIMELOVE;
  if (n == "cry") return E_CRYING;
  if (n == "herz" || n == "beat" || n == "pulse") return E_HEART;
  if (n == "wow" || n == "shock" || n == "surprise") return E_SURPRISED;
  if (n == "lachen" || n == "lol") return E_LAUGH;
  if (n == "stars" || n == "excited") return E_STAR;
  if (n == "huh" || n == "question") return E_CONFUSED;
  if (n == "woozy" || n == "queasy" || n == "uhh" || n == "wackelig" || n == "seasick") return E_UH;
  return -1;
}

void spawn(uint8_t type, float x, float y, float vx, float vy, int16_t life) {
  for (auto& p : parts) if (p.life <= 0) { p = {x, y, vx, vy, life, type}; return; }
}

void clearParticles() { for (auto& p : parts) p.life = 0; }

void setEmotion(Emotion e, uint32_t ms, bool activity = true) {
  emoReturn = M_FACE;
  cycleSet = false;
  quietScreen = false;
  emo = e;
  emoStart = millis();
  emoUntil = ms ? millis() + ms : 0;
  clearParticles();
  nextSpawn = 0;
  mode = M_FACE;
  if (activity) touchActivity();
}

bool emoSpecial(Emotion e) {   // Emotionen ohne normale Augenrechtecke
  return e == E_LOVE || e == E_ANIMELOVE || e == E_HEART || e == E_SURPRISED || e == E_DIZZY ||
         e == E_LAUGH || e == E_STAR;
}

void emoGeom(Emotion e, float& w, float& h, float& y) {   // Bärenaugen: klein und oval
  w = 20; h = 26; y = 0;
  switch (e) {
    case E_SERIOUS:  w = 22; h = 18; y = 3; break;
    case E_SLEEPY:   w = 22; h = 5;  y = 6; break;
    case E_SAD:
    case E_CRYING:   w = 20; h = 22; y = 3; break;
    case E_ANGRY:    w = 22; h = 20; y = 3; break;
    case E_FIRE:     w = 22; h = 18; y = 6; break;
    case E_CUTE:
    case E_MINILOVE: w = 22; h = 22; y = 0; break;
    case E_KISS:     w = 20; h = 20; y = 0; break;
    case E_LEFT:
    case E_RIGHT:    w = 18; h = 24; y = 0; break;
    case E_CONFUSED: w = 20; h = 22; y = 1; break;
    case E_UH:       w = 22; h = 18; y = 1; break;
    default: break;
  }
}

// Welcher Mund passt zur Emotion (Sonderformen zeichnen ihren Mund selbst)
uint8_t emoMouth(Emotion e) {
  switch (e) {
    case E_SERIOUS: case E_ANGRY: case E_FIRE: return MO_FLAT;
    case E_SAD: case E_CRYING:                return MO_SAD;
    case E_CUTE: case E_MINILOVE:             return MO_BIG;
    case E_KISS: case E_CONFUSED: case E_UH:  return MO_NONE;
    default:                                  return MO_SMILE;
  }
}

bool emoBlush(Emotion e) {
  return e == E_CUTE || e == E_MINILOVE || e == E_KISS || e == E_LOVE || e == E_ANIMELOVE;
}

float blinkScale(uint32_t now) {
  if (blinkStart == 0) return 1.0f;
  uint32_t t = now - blinkStart;
  if (t > 170) { blinkStart = 0; return 1.0f; }
  return max(0.06f, fabsf(cosf((float)t / 170.0f * PI)));
}

void updateFace(uint32_t now) {
  if (emoUntil && (int32_t)(now - emoUntil) > 0) {
    emo = E_NEUTRAL; emoUntil = 0; clearParticles();
    if (emoReturn != M_FACE) { mode = emoReturn; emoReturn = M_FACE; return; }   // z. B. zurück zur Uhr
  }

  float w, h, y;
  if (mode == M_SLEEP) { w = 22; h = 3; y = 8; }
  else emoGeom(emo, w, h, y);
  curW += (w - curW) * 0.3f;
  curH += (h - curH) * 0.3f;
  curY += (y - curY) * 0.3f;

  // Blinzeln
  bool canBlink = (mode == M_FACE) && emo != E_SLEEPY && !emoSpecial(emo);
  if (canBlink && (int32_t)(now - nextBlink) > 0) {
    blinkStart = now;
    nextBlink = now + random(2200, 6500);
    if (random(5) == 0) nextBlink = now + 260;   // Doppel-Blinzeln
  }

  // Blickrichtung / Kopfbewegung
  float t = now / 1000.0f;
  if (mode != M_FACE) { tgtX = 0; tgtY = 0; }
  else switch (emo) {
    case E_LEFT:     tgtX = -22; tgtY = 0; break;
    case E_RIGHT:    tgtX = 22;  tgtY = 0; break;
    case E_DIZZY:    tgtX = 7 * sinf(t * 4.0f); tgtY = 3 * cosf(t * 4.0f); break;
    case E_LAUGH:    tgtX = 0; tgtY = 2.5f * sinf(t * 14.0f); break;
    case E_CONFUSED: tgtX = 9 * sinf(t * 1.6f); tgtY = 0; break;
    case E_UH:       tgtX = 7 * sinf(t * 2.4f); tgtY = 2 + 1.5f * sinf(t * 4.8f); break;   // schwankt mit
    case E_SAD: case E_CRYING: tgtX = 0; tgtY = 3; break;
    case E_NEUTRAL: case E_CUTE:
      if ((int32_t)(now - nextGlance) > 0) {
        nextGlance = now + random(1400, 4800);
        if (random(3) == 0) { tgtX = 0; tgtY = 0; }
        else { tgtX = random(-14, 15); tgtY = random(-6, 7); }
      }
      break;
    default: tgtX = 0; tgtY = 0;
  }
  float k = (emo == E_DIZZY || emo == E_LAUGH) ? 0.5f : 0.25f;
  offX += (tgtX - offX) * k;
  offY += (tgtY - offY) * k;

  // Partikel erzeugen
  if ((int32_t)(now - nextSpawn) > 0) {
    nextSpawn = now + 500;
    if (mode == M_SLEEP || emo == E_SLEEPY) {
      spawn(1, 104 + offX, 18, 0.25f, -0.35f, 60); nextSpawn = now + 1100;
    } else if (mode == M_FACE) switch (emo) {
      case E_MINILOVE:  spawn(0, random(6, 122), 66, random(-3, 4) * 0.1f, -0.9f, 70); nextSpawn = now + 380; break;
      case E_KISS:      spawn(0, 72 + offX, 52, 0.45f, -0.6f, 55); nextSpawn = now + 900; break;
      case E_ANIMELOVE: spawn(2, random(4, 124), random(4, 60), 0, 0, 7); nextSpawn = now + 120; break;
      case E_STAR:      spawn(2, random(4, 124), random(2, 62), 0, 0, 6); nextSpawn = now + 160; break;
      case E_HEART:     spawn(0, random(2) ? random(4, 30) : random(98, 124), 66, 0, -0.7f, 80); nextSpawn = now + 650; break;
      default: break;
    }
  }
  for (auto& p : parts) if (p.life > 0) { p.x += p.vx; p.y += p.vy; p.life--; }
}

// Lidschnitt: inner=true -> zur Gesichtsmitte hin abfallend (wütend), sonst nach außen (traurig)
void cutSlant(float cx, float cy, float w, float h, bool leftEye, bool inner, float depth) {
  int x0 = (int)(cx - w / 2) - 1, x1 = (int)(cx + w / 2) + 1, top = (int)(cy - h / 2) - 1;
  int dep = (int)(h * depth);
  bool dropRight = (leftEye == inner);
  d->setDrawColor(0);
  if (dropRight) d->drawTriangle(x0, top, x1 + 1, top, x1 + 1, top + dep);
  else           d->drawTriangle(x0 - 1, top, x1, top, x0 - 1, top + dep);
  d->setDrawColor(1);
}

void cutHappy(float cx, float cy, float w, float h) {
  d->setDrawColor(0);
  d->drawFilledEllipse((int)cx, (int)(cy + h * 0.55f), (int)(w * 0.68f), (int)(h * 0.62f));
  d->setDrawColor(1);
}

void drawChevron(float cx, float cy) {     // "^"-Auge (geschlossen, fröhlich)
  for (int t = 0; t < 3; t++) {
    d->drawLine(cx - 13, cy + 3 + t, cx, cy - 4 + t);
    d->drawLine(cx, cy - 4 + t, cx + 13, cy + 3 + t);
  }
}

void drawTear(int x, int y) {
  d->drawDisc(x, y, 2);
  d->drawTriangle(x - 2, y, x + 3, y, x, y - 5);
}

void drawFlames(float cx, int base, uint32_t now, int seed) {
  for (int i = -1; i <= 1; i++) {
    float fh = 11 + 3 * sinf(now / 70.0f + i * 1.7f + seed) + (i == 0 ? 5 : 0);
    int bx = (int)cx + i * 10;
    int tip = bx + (int)(2.5f * sinf(now / 85.0f + i * 2 + seed));
    d->drawTriangle(bx - 7, base + 1, bx + 7, base + 1, tip, base - (int)fh);
    d->drawDisc(bx, base - 1, 4, U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_UPPER_RIGHT);
  }
}

void drawSpiral(float cx, float cy, float rot) {
  float px = cx, py = cy;
  for (float a = 0.3f; a < 4.2f * PI; a += 0.28f) {
    float r = 1.0f + a * 0.95f;
    float x = cx + cosf(a + rot) * r, y = cy + sinf(a + rot) * r;
    d->drawLine((int)px, (int)py, (int)x, (int)y);
    d->drawLine((int)px + 1, (int)py, (int)x + 1, (int)y);
    px = x; py = y;
  }
}

// Pochendes Herz: Doppelschlag "ba-bumm"
float heartPulse(uint32_t now) {
  int t = (now - emoStart) % 900;
  auto p = [](int dt, int len) { return (dt < 0 || dt > len) ? 0.0f : sinf((float)dt / len * PI); };
  return 0.26f * p(t, 140) + 0.16f * p(t - 210, 150);
}

// Zeichnet Emotionen mit Sonderform. true = erledigt
bool drawSpecial(uint32_t now, float lx, float rx, float cy) {
  switch (emo) {
    case E_LOVE:
    case E_ANIMELOVE: {
      float s = (emo == E_ANIMELOVE) ? 15.0f * (1.0f + 0.16f * sinf(now / 110.0f))
                                     : 15.0f * (1.0f + 0.05f * sinf(now / 260.0f));
      drawHeart(lx, cy - 2, s * 0.85f);
      drawHeart(rx, cy - 2, s * 0.85f);
      drawMuzzle(64 + offX * 0.6f, FACE_NOSE_Y + offY * 0.5f, emo == E_ANIMELOVE ? MO_BIG : MO_SMILE);
      return true;
    }
    case E_HEART: {
      float pulse = heartPulse(now);
      drawHeart(64 + offX * 0.3f, 28, 19.0f * (1.0f + pulse));
      if (pulse > 0.15f) {                       // Schlag-Linien
        for (int sgn = -1; sgn <= 1; sgn += 2) {
          d->drawLine(64 + sgn * 30, 14, 64 + sgn * 36, 9);
          d->drawLine(64 + sgn * 33, 26, 64 + sgn * 41, 25);
          d->drawLine(64 + sgn * 30, 38, 64 + sgn * 36, 43);
        }
      }
      return true;
    }
    case E_SURPRISED: {
      float pop = 1.0f - min(1.0f, since(emoStart) / 300.0f);
      int r = 10 + (int)(3 * pop);
      int ey = (int)cy - 1;
      d->drawDisc((int)lx, ey, r);
      d->drawDisc((int)rx, ey, r);
      d->setDrawColor(0);
      int jx = (int)(1.5f * sinf(now / 45.0f));
      d->drawDisc((int)lx + jx, ey, 3);
      d->drawDisc((int)rx + jx, ey, 3);
      d->setDrawColor(1);
      int mx = 64 + (int)offX, ny = FACE_NOSE_Y - 2;
      drawNose(mx, ny);
      d->drawDisc(mx, ny + 11, 5);
      d->setDrawColor(0); d->drawDisc(mx, ny + 11, 3); d->setDrawColor(1);
      return true;
    }
    case E_DIZZY: {
      drawSpiral(lx, cy, now / 140.0f);
      drawSpiral(rx, cy, -(now / 140.0f) + PI);
      for (int i = 0; i < 3; i++) {             // kreisende Sternchen
        float a = now / 300.0f + i * 2.094f;
        drawSparkle(64 + (int)(34 * cosf(a)), 4 + (int)(3 * sinf(a)), 2);
      }
      drawMuzzle(64 + offX * 0.6f, FACE_NOSE_Y, MO_NONE);
      drawWave(64 + (int)(offX * 0.6f), FACE_NOSE_Y + 9);
      return true;
    }
    case E_LAUGH: {
      drawChevron(lx, cy - 6);
      drawChevron(rx, cy - 6);
      int mx = 64 + (int)offX, my = 42 + (int)offY;
      drawNose(mx, my - 5);
      d->drawFilledEllipse(mx, my, 16, 14, U8G2_DRAW_LOWER_LEFT | U8G2_DRAW_LOWER_RIGHT);
      d->setDrawColor(0);
      d->drawFilledEllipse(mx, my + 2, 13, 10, U8G2_DRAW_LOWER_LEFT | U8G2_DRAW_LOWER_RIGHT);
      d->setDrawColor(1);
      d->drawFilledEllipse(mx, my + 10, 6, 2);    // Zunge
      return true;
    }
    case E_STAR: {
      float R = 13.0f + 2.0f * sinf(now / 140.0f);
      drawStar(lx, cy - 1, R, now / 900.0f);
      drawStar(rx, cy - 1, R, -now / 900.0f);
      drawMuzzle(64 + offX * 0.6f, FACE_NOSE_Y + offY * 0.5f, MO_BIG);
      return true;
    }
    default: return false;
  }
}

#include "festtage.h"

void drawFace(uint32_t now) {
  if (mode == M_FACE && emo == E_NEUTRAL) {
    int f = festFace(now);
    if (f >= 0) { drawFest(now, f); return; }
  }
  const float GAP = FACE_GAP;
  float lx = 64 - GAP / 2 + offX, rx = 64 + GAP / 2 + offX;
  float cy = FACE_EYE_Y + offY + curY;
  float nx = 64 + offX * 0.6f, ny = FACE_NOSE_Y + offY * 0.5f + curY * 0.3f;   // Nase
  float bl = blinkScale(now);

  if (!(mode == M_FACE && drawSpecial(now, lx, rx, cy))) {
    float w = curW, h = max(2.0f, curH * bl);
    float wl = w, wr = w, hl = h, hr = h, cyl = cy, cyr = cy;
    if (mode == M_FACE && emo == E_LEFT)  { wr = w * 0.82f; hr = h * 0.9f; }
    if (mode == M_FACE && emo == E_RIGHT) { wl = w * 0.82f; hl = h * 0.9f; }
    if (mode == M_FACE && emo == E_CONFUSED) { wr = w * 0.7f; hr = h * 0.62f; cyr = cy - 5; }

    if (mode == M_FACE && emo == E_KISS) {
      drawChevron(lx, cy);
      drawEyeBox(rx, cy, wr, hr);
      if (bl > 0.5f) cutHappy(rx, cy, wr, hr);
    } else {
      drawEyeBox(lx, cyl, wl, hl);
      drawEyeBox(rx, cyr, wr, hr);
    }

    if (mode == M_FACE && bl > 0.5f) {
      switch (emo) {
        case E_ANGRY:
        case E_FIRE:
          cutSlant(lx, cy, wl, hl, true, true, 0.6f);
          cutSlant(rx, cy, wr, hr, false, true, 0.6f);
          break;
        case E_SAD:
        case E_CRYING:
          cutSlant(lx, cy, wl, hl, true, false, 0.5f);
          cutSlant(rx, cy, wr, hr, false, false, 0.5f);
          break;
        case E_SERIOUS:
          d->setDrawColor(0);
          d->drawBox((int)(lx - wl / 2) - 1, (int)(cy - hl / 2) - 1, (int)wl + 2, (int)(hl * 0.32f) + 1);
          d->drawBox((int)(rx - wr / 2) - 1, (int)(cy - hr / 2) - 1, (int)wr + 2, (int)(hr * 0.32f) + 1);
          d->setDrawColor(1);
          break;
        case E_CUTE:
        case E_MINILOVE:
          cutHappy(lx, cy, wl, hl);
          cutHappy(rx, cy, wr, hr);
          break;
        case E_CONFUSED:
          cutSlant(lx, cyl, wl, hl, true, false, 0.35f);
          break;
        default: break;
      }
    }

    if (mode == M_FACE) {
      drawMuzzle(nx, ny, emoMouth(emo));
      if (emo == E_CRYING) {
        for (int k = 0; k < 2; k++) {
          int ph = (int)((now / 14 + k * 17) % 34);
          drawTear((int)(lx - wl / 2 + 5), (int)(cy + hl / 2) + 2 + ph);
          drawTear((int)(rx + wr / 2 - 5), (int)(cy + hr / 2) + 2 + ((ph + 11) % 34));
        }
      }
      if (emo == E_FIRE) {
        drawFlames(lx, (int)(cy - hl / 2) - 2, now, 0);
        drawFlames(rx, (int)(cy - hr / 2) - 2, now, 3);
      }
      if (emo == E_KISS) {
        int mx = (int)nx, my = (int)ny;
        for (int k = 0; k < 2; k++) {
          d->drawCircle(mx + k, my + 8, 3, U8G2_DRAW_UPPER_RIGHT | U8G2_DRAW_LOWER_RIGHT);
          d->drawCircle(mx + k, my + 14, 3, U8G2_DRAW_UPPER_RIGHT | U8G2_DRAW_LOWER_RIGHT);
        }
      }
      if (emo == E_UH) {                              // "Uh": schwere Lider, kleiner Mund, Schweißtropfen
        float tilt = sinf(now / 1000.0f * 2.4f);
        int lidL = (int)(hl * (0.42f + 0.12f * tilt)), lidR = (int)(hr * (0.42f - 0.12f * tilt));
        d->setDrawColor(0);
        d->drawBox((int)(lx - wl / 2) - 1, (int)(cy - hl / 2) - 1, (int)wl + 2, lidL + 1);
        d->drawBox((int)(rx - wr / 2) - 1, (int)(cy - hr / 2) - 1, (int)wr + 2, lidR + 1);
        d->setDrawColor(1);
        int mx = (int)nx, my = (int)ny + 10;
        d->drawEllipse(mx, my, 6, 3); d->drawEllipse(mx, my, 5, 2);
        int sx = min(122, (int)(rx + wr / 2) + 5);
        drawTear(sx, (int)(cy - hr / 2) + 2 + (int)((now / 120) % 4));
      }
      if (emo == E_CONFUSED) {
        d->setFont(u8g2_font_helvB14_tf);
        int qy = 16 + (int)(2 * sinf(now / 250.0f));
        d->drawStr(min(118, (int)(rx + wr / 2) + 4), qy, "?");
        drawWave((int)nx, (int)ny + 9);
      }
    }
  }

  if (mode == M_SLEEP) drawMuzzle(nx, ny, MO_SMILE);
  if (mode == M_FACE && emoBlush(emo)) {
    drawBlush((int)lx, (int)(cy + 17));
    drawBlush((int)rx, (int)(cy + 17));
  }

  d->setFont(u8g2_font_6x10_tf);
  for (auto& p : parts) {
    if (p.life <= 0) continue;
    if (p.type == 0) drawHeart(p.x, p.y, 4);
    else if (p.type == 1) d->drawStr((int)p.x, (int)p.y, p.life > 30 ? "z" : "Z");
    else drawSparkle((int)p.x, (int)p.y, p.life > 3 ? 3 : 1);
  }
}

// =====================================================================
//  Wetter
// =====================================================================
float jnum(const String& s, const char* key) {
  String k = String("\"") + key + "\":";
  int p = s.indexOf(k);
  if (p < 0) return NAN;
  return s.substring(p + k.length(), p + k.length() + 12).toFloat();
}

// Eigene Namensauflösung statt WiFi.hostByName(): Der ESP32-Core 3.2.0 (auch noch 3.3.0) leert darin nach jedem Verbindungswechsel den
// DNS-Speicher ohne die nötige Sperre. Fragt gleichzeitig die Uhrzeit-Synchronisierung an, stürzt das Gerät ab
// ("assert failed: udp_new_ip_type", v1.0.2 bis v1.1.1). lwip_getaddrinfo() sperrt richtig.
bool resolveHost(const char* host, IPAddress& ip) {
  struct addrinfo hints; memset(&hints, 0, sizeof(hints));
  hints.ai_family = AF_INET; hints.ai_socktype = SOCK_STREAM;
  struct addrinfo* res = nullptr;
  if (lwip_getaddrinfo(host, nullptr, &hints, &res) != 0 || !res) return false;
  ip = IPAddress(((struct sockaddr_in*)res->ai_addr)->sin_addr.s_addr);
  lwip_freeaddrinfo(res);
  return ip != IPAddress(0, 0, 0, 0);
}

// HTTPS-Client, der diese Auflösung benutzt (HTTPClient ruft genau dieses connect auf)
class SafeClient : public WiFiClientSecure {
 public:
  using WiFiClientSecure::connect;
  int connect(const char* host, uint16_t port, int32_t timeout) override {
    IPAddress ip;
    if (!resolveHost(host, ip)) return 0;
    _timeout = timeout;
    return WiFiClientSecure::connect(ip, port, host, nullptr, nullptr, nullptr);
  }
};

// Fehlercode eines Abrufs in Klartext
String httpErrText(int code) {
  switch (code) {
    case -1:  return "keine Verbindung zum Server (-1)";
    case -2: case -3: return "Anfrage nicht gesendet (" + String(code) + ")";
    case -4: case -5: return "Verbindung abgebrochen (" + String(code) + ")";
    case -11: return "Zeitüberschreitung (-11)";
    case 429: return "zu viele Anfragen (HTTP 429)";
  }
  if (code >= 500) return "Störung beim Dienst (HTTP " + String(code) + ")";
  return (code < 0 ? "Fehler " : "HTTP-Fehler ") + String(code);
}

// ---- Vorhersage ----
int32_t dayNumber(int y, int m, int dd) {                 // Tage seit 1.1.1970 (gregorianisch)
  y -= m <= 2;
  int era = y / 400, yoe = y - era * 400, doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + dd - 1;
  return era * 146097 + yoe * 365 + yoe / 4 - yoe / 100 + doy - 719468;
}

// n-tes Element eines JSON-Felds ("key":[a,b,c]); leer = fehlt oder null
String fcItem(const String& s, const char* key, int n) {
  String k = String("\"") + key + "\":[";
  int p = s.indexOf(k);
  if (p < 0) return "";
  p += k.length();
  int end = s.indexOf(']', p);
  for (; n > 0; n--) { p = s.indexOf(',', p); if (p < 0 || p > end) return ""; p++; }
  int e = s.indexOf(',', p);
  if (e < 0 || e > end) e = end;
  if (e < 0) return "";
  String v = s.substring(p, e); v.replace("\"", ""); v.trim();
  return v == "null" ? String("") : v;
}

void parseForecast(const String& body) {
  int p = body.indexOf("\"daily\":{");
  if (p < 0) return;
  String s = body.substring(p);
  FcDay n[FC_DAYS]; uint8_t c = 0;
  for (int i = 0; i < FC_DAYS; i++) {
    int y, m, dd;
    String hi = fcItem(s, "temperature_2m_max", i), lo = fcItem(s, "temperature_2m_min", i);
    if (sscanf(fcItem(s, "time", i).c_str(), "%d-%d-%d", &y, &m, &dd) != 3 || !hi.length() || !lo.length()) break;
    String wc = fcItem(s, "weather_code", i), ra = fcItem(s, "precipitation_probability_max", i);
    n[c].day = dayNumber(y, m, dd);
    n[c].hi = (int8_t)lroundf(hi.toFloat()); n[c].lo = (int8_t)lroundf(lo.toFloat());
    n[c].code = wc.length() ? (int8_t)wc.toInt() : -1;
    n[c].rain = ra.length() ? (int8_t)constrain((int)ra.toInt(), 0, 100) : -1;
    c++;
  }
  if (!c) return;
  portENTER_CRITICAL(&fcMux); memcpy(fcDays, n, sizeof(n)); fcCount = c; portEXIT_CRITICAL(&fcMux);
}

// Heutige und kommende Tage kopieren (vergangene fallen nach Mitternacht weg). Rückgabe: Anzahl
int32_t fcToday() {
  if (!timeValid()) return 0;
  time_t t = time(nullptr); struct tm tm; localtime_r(&t, &tm);
  return dayNumber(tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}
int fcGet(FcDay* out, int maxN) {
  int32_t today = fcToday(); int n = 0;
  portENTER_CRITICAL(&fcMux);
  for (int i = 0; i < fcCount && n < maxN; i++) if (fcDays[i].day >= today) out[n++] = fcDays[i];
  portEXIT_CRITICAL(&fcMux);
  return n;
}
const char* fcDayName(int32_t day) {
  static const char* const N[7] = {"Do", "Fr", "Sa", "So", "Mo", "Di", "Mi"};   // 1.1.1970 war ein Donnerstag
  return day == fcToday() ? "Heute" : N[day % 7];
}
// ---- Ende Vorhersage-Daten ----

uint8_t wxFails = 0;                                      // Fehlversuche in Folge
bool wxRetry = false;                                     // letzter Abruf fehlgeschlagen: nach 1 min erneut
void fetchWeather() {
  wxRetry = false;
  SafeClient cl;
  cl.setInsecure();
  HTTPClient http;
  http.setTimeout(9000);
  char url[360];
  snprintf(url, sizeof(url),
           "https://api.open-meteo.com/v1/forecast?latitude=%.4f&longitude=%.4f"
           "&daily=weather_code,temperature_2m_max,temperature_2m_min,precipitation_probability_max&forecast_days=5"
           "&current=temperature_2m,relative_humidity_2m,weather_code,wind_speed_10m&timezone=auto",
           cfg.lat, cfg.lon);
  if (!http.begin(cl, url)) return;
  int code = http.GET();
  if (code == 200) {
    if (wxFails >= 3) pnote("[Wetter] Abruf klappt wieder (nach %u Fehlversuchen)", wxFails);
    wxFails = 0;
    String b = http.getString();
    parseForecast(b);
    int p = b.indexOf("\"current\":{");
    if (p >= 0) {
      String c = b.substring(p);
      float t = jnum(c, "temperature_2m");
      if (!isnan(t)) {
        wxTemp = t;
        wxHum  = (int)jnum(c, "relative_humidity_2m");
        wxCode = (int)jnum(c, "weather_code");
        wxWind = jnum(c, "wind_speed_10m");
        wxValid = true;
        Serial.printf("[Wetter] %.1f C, Code %d\n", t, wxCode);   // nur seriell (alle 15 min)
      }
    }
  } else {
    // ein einzelner Aussetzer ist normal, wird in 1 min wiederholt
    if (wxFails < 250) wxFails++;
    wxRetry = true;
    if (wxFails == 3) pwarn("[Wetter] 3x nicht abrufbar: %s", httpErrText(code).c_str());
    else Serial.printf("[Wetter] Abruf fehlgeschlagen (%d)\n", code);
    http.end();
    return;
  }
  http.end();
}

// =====================================================================
//  Spritpreise – Tankerkönig-API (Daten: MTS-K, Lizenz CC BY 4.0)
//  Umkreissuche um den Wetter-Standort; gezeigt wird je Sorte die günstigste geöffnete Tankstelle.
//  Abgerufen wird nur, solange die Spritpreis-Folie auf dem Display steht:
//   - erscheint sie und sind die Preise älter als 5 min (oder fehlen) -> sofort abrufen
//   - bleibt sie stehen -> alle 15 min + zufälliger Versatz (0–120 s)
//   - nach einem Fehler frühestens nach 2 min erneut; "Jetzt abrufen" im Dashboard geht immer (min. 60 s Abstand)
//  So wie es die Nutzungsbedingungen wünschen (nicht öfter als alle 5 min, zufällig versetzt).
// =====================================================================
FuelData fuel;                               // letzter Stand (gelesen im loop, geschrieben in weatherTask)
portMUX_TYPE fuelMux = portMUX_INITIALIZER_UNLOCKED;
volatile bool fuelForce = false;            // "Jetzt abrufen" aus dem Dashboard
volatile bool fuelVisible = false;          // Folie steht gerade auf dem Display (gesetzt im loop)
volatile bool fuelBusy = false;             // Abruf läuft
uint32_t fuelLast = 0;                       // letzter Abrufversuch (0 = noch keiner seit Start/Reset)
uint32_t fuelNextGap = 900000;               // Abstand bei dauerhaft angezeigter Folie
#define FUEL_FRESH_MS   300000UL             // beim Erscheinen: abrufen, wenn älter als 5 min
#define FUEL_RETRY_MS   120000UL             // nach Fehler
#define FUEL_STAY_MS    900000UL             // dauerhaft angezeigt: alle 15 min ...
#define FUEL_JITTER_MS  120000UL             // ... + 0–120 s Zufall

void fuelReset() { portENTER_CRITICAL(&fuelMux); memset(&fuel, 0, sizeof(fuel)); portEXIT_CRITICAL(&fuelMux); fuelLast = 0; }

FuelData fuelGet() { FuelData f; portENTER_CRITICAL(&fuelMux); f = fuel; portEXIT_CRITICAL(&fuelMux); return f; }

// Wert hinter "key": aus einem flachen JSON-Objekt; Zahl oder false/null (-> 0)
float fjNum(const char* obj, const char* key) {
  char k[24]; snprintf(k, sizeof(k), "\"%s\":", key);
  const char* p = strstr(obj, k);
  if (!p) return 0;
  p += strlen(k);
  while (*p == ' ') p++;
  if (*p == 'f' || *p == 'n' || *p == 't') return *p == 't' ? 1 : 0;
  return atof(p);
}

void fjStr(const char* obj, const char* key, char* out, size_t cap) {
  out[0] = 0;
  char k[24]; snprintf(k, sizeof(k), "\"%s\":", key);
  const char* p = strstr(obj, k);
  if (!p) return;
  p += strlen(k);
  while (*p == ' ') p++;
  if (*p != '"') return;
  p++;
  size_t n = 0;
  while (*p && *p != '"' && n + 1 < cap) {
    if (*p == '\\' && p[1]) {                          // \uXXXX (Umlaute) -> UTF-8, sonst Zeichen übernehmen
      if (p[1] == 'u' && strlen(p) >= 6) {
        char h[5] = {p[2], p[3], p[4], p[5], 0}; unsigned cp = strtoul(h, nullptr, 16);
        if (cp < 0x80) out[n++] = cp;
        else if (cp < 0x800 && n + 2 < cap) { out[n++] = 0xC0 | (cp >> 6); out[n++] = 0x80 | (cp & 0x3F); }
        p += 6; continue;
      }
      p++;
    }
    out[n++] = *p++;
  }
  while (n && ((uint8_t)out[n - 1] & 0xC0) == 0xC0) n--;   // kein halbes UTF-8-Zeichen am Ende
  out[n] = 0;
}

// Name für die Anzeige: Marke, sonst Name; Großbuchstaben-Namen hübscher ("ARAL" -> "Aral")
void fuelNice(const char* brand, const char* name, char* out, size_t cap) {
  const char* src = brand[0] ? brand : name;
  size_t n = strlen(src);
  if (n > cap - 1) { n = cap - 1; while (n > 0 && ((uint8_t)src[n] & 0xC0) == 0x80) n--; }   // UTF-8-sicher kürzen
  memcpy(out, src, n); out[n] = 0;
  bool allUpper = true; int letters = 0;
  for (const char* c = out; *c; c++) if (isalpha((uint8_t)*c)) { letters++; if (islower((uint8_t)*c)) allUpper = false; }
  if (allUpper && letters > 3) {
    bool first = true;
    for (char* c = out; *c; c++) {
      if (isalpha((uint8_t)*c)) { if (!first) *c = tolower(*c); first = false; }
      else if (*c == ' ' || *c == '-') first = true;
    }
  }
  for (int i = strlen(out) - 1; i >= 0 && out[i] == ' '; i--) out[i] = 0;
}

// Antwort wird beim Empfang Objekt für Objekt ausgewertet – es wird nie die ganze Antwort gespeichert.
class FuelParser : public Stream {
 public:
  FuelData r;
  char obj[720]; size_t len = 0;
  bool inStations = false, inStr = false, esc = false, inObj = false, skip = false, okSeen = false, okVal = false;
  char head[96]; size_t hlen = 0;              // Anfang der Antwort (für "ok"/"message")
  String msg;
  FuelParser() { memset(&r, 0, sizeof(r)); }
  int available() override { return 0; }
  int read() override { return -1; }
  int peek() override { return -1; }
  void flush() override {}
  size_t write(const uint8_t* b, size_t n) override { for (size_t i = 0; i < n; i++) feed(b[i]); return n; }
  size_t write(uint8_t c) override { feed(c); return 1; }
  void station() {
    obj[len] = 0;
    char name[40], brand[40];
    fjStr(obj, "name", name, sizeof(name));
    fjStr(obj, "brand", brand, sizeof(brand));
    FuelStation s;
    fuelNice(brand, name, s.name, sizeof(s.name));
    s.dist = fjNum(obj, "dist"); s.e5 = fjNum(obj, "e5"); s.e10 = fjNum(obj, "e10");
    s.open = fjNum(obj, "isOpen") > 0.5f;
    r.total++;
    if (s.open) r.open++;
    if (r.n < FUEL_MAX_ST) r.st[r.n++] = s;
    auto best = [&](FuelBest& b, float p) {
      if (!s.open || p < 0.5f || p > 5) return;
      if (!b.price || p < b.price - 0.0005f || (fabsf(p - b.price) < 0.0005f && s.dist < b.dist)) {
        b.price = p; b.dist = s.dist; strncpy(b.name, s.name, sizeof(b.name));
      }
    };
    best(r.e5, s.e5); best(r.e10, s.e10);
  }
  void feed(char c) {
    if (!inStations) {
      if (hlen < sizeof(head) - 1) head[hlen++] = c;
      static const char KEY[] = "\"stations\"";
      static uint8_t m = 0;
      if (hlen == 1) m = 0;
      m = (c == KEY[m]) ? m + 1 : (c == KEY[0] ? 1 : 0);
      if (m == sizeof(KEY) - 1) { inStations = true; m = 0; }
      return;
    }
    if (!inObj) { if (c == '{') { inObj = true; len = 0; skip = false; inStr = false; esc = false; obj[len++] = c; } return; }
    if (!skip) { if (len < sizeof(obj) - 1) obj[len++] = c; else skip = true; }
    if (inStr) { if (esc) esc = false; else if (c == '\\') esc = true; else if (c == '"') inStr = false; return; }
    if (c == '"') { inStr = true; return; }
    if (c == '}') { inObj = false; if (!skip) station(); }
  }
};

void fetchFuel() {
  if (!cfg.fuelKey.length()) return;
  SafeClient cl;
  cl.setInsecure();
  HTTPClient http;
  http.setTimeout(12000);
  char url[260];
  snprintf(url, sizeof(url), "https://creativecommons.tankerkoenig.de/json/list.php?lat=%.4f&lng=%.4f&rad=%.0f&sort=dist&type=all&apikey=%s",
           cfg.lat, cfg.lon, cfg.fuelRad, cfg.fuelKey.c_str());
  FuelParser* fp = new FuelParser();                    // ~1 KB, nicht auf den Task-Stack
  if (!fp) return;
  if (!http.begin(cl, url)) { delete fp; return; }
  int code = http.GET();
  FuelData res; memset(&res, 0, sizeof(res));
  if (code == 200) {
    http.writeToStream(fp);
    fp->head[fp->hlen] = 0;
    bool ok = strstr(fp->head, "\"ok\":true") || strstr(fp->head, "\"ok\": true");
    if (ok || fp->inStations) {
      res = fp->r; res.valid = true; res.at = millis();
      Serial.printf("[Sprit] %u Tankstellen (%u offen), E5 %.3f, E10 %.3f\n", res.total, res.open, res.e5.price, res.e10.price);
    } else {
      char m[60]; fjStr(fp->head, "message", m, sizeof(m));
      snprintf(res.err, sizeof(res.err), "%s", m[0] ? m : "unerwartete Antwort");
      pwarn("[Sprit] Tankerkönig: %s", res.err);
    }
  } else {
    snprintf(res.err, sizeof(res.err), code == 403 || code == 401 ? "API-Schlüssel ungültig (HTTP %d)" : "HTTP-Fehler %d", code);
    pwarn("[Sprit] %s", code == 403 || code == 401 ? res.err : httpErrText(code).c_str());
  }
  http.end();
  delete fp;
  if (!res.valid) {                                      // bei Fehler die alten Preise behalten, nur Fehler merken
    portENTER_CRITICAL(&fuelMux); strncpy(fuel.err, res.err, sizeof(fuel.err)); portEXIT_CRITICAL(&fuelMux);
  } else { portENTER_CRITICAL(&fuelMux); fuel = res; portEXIT_CRITICAL(&fuelMux); }
}

// aus weatherTask: fällig?
// Entscheidung als reine Funktion (testbar): soll jetzt abgerufen werden?
//  vis      Folie steht gerade auf dem Display
//  appeared Folie ist seit dem letzten Aufruf neu erschienen
//  stayDue  wird beim Erscheinen festgelegt: true = Preise frisch genug, erst nach FUEL_STAY_MS wieder
bool fuelDue(uint32_t now, bool force, bool vis, bool valid, uint32_t last, uint32_t gap) {
  uint32_t age = now - last;
  if (last && age < 60000) return false;                // nie öfter als 1x pro Minute
  if (force) return true;
  if (!vis) return false;                               // nur abrufen, wenn die Folie zu sehen ist
  if (!last) return true;                               // noch nie abgerufen
  if (!valid) return age >= FUEL_RETRY_MS;              // Fehler/keine Daten: nach 2 min erneut
  return age >= gap;
}

void fuelTick(uint32_t now) {
  static bool wasVis = false;
  if (!cfg.fuelKey.length() || !cfg.slFuel) { wasVis = false; return; }
  bool vis = fuelVisible;
  if (vis && !wasVis) {
    // neu erschienen: sind die Preise älter als 5 min, gleich abrufen, sonst 15 min nach dem letzten Abruf
    fuelNextGap = FUEL_FRESH_MS;
    if (fuelLast && now - fuelLast < FUEL_FRESH_MS) fuelNextGap = FUEL_STAY_MS + esp_random() % FUEL_JITTER_MS;
  }
  wasVis = vis;
  if (!fuelDue(now, fuelForce, vis, fuelGet().valid, fuelLast, fuelNextGap)) return;
  bool forced = fuelForce;
  fuelForce = false;
  fuelBusy = true;
  plog("[Sprit] Abruf (%s)", forced ? "Dashboard" : !fuelLast ? "Folie angezeigt" : wasVis && fuelNextGap > FUEL_FRESH_MS ? "Folie dauerhaft angezeigt" : "Folie angezeigt");
  fetchFuel();
  fuelBusy = false;
  fuelLast = millis(); if (!fuelLast) fuelLast = 1;
  fuelNextGap = FUEL_STAY_MS + esp_random() % FUEL_JITTER_MS;   // bleibt die Folie stehen: 15 min + Zufall
}

// Preis im Tankstellen-Stil: "1,72" groß + "9" hochgestellt
void drawFuelPrice(int x, int base, float p) {
  char a[8], b[2];
  int milli = (int)lroundf(p * 1000);
  snprintf(a, sizeof(a), "%d,%02d", milli / 1000, (milli / 10) % 100);
  b[0] = '0' + milli % 10; b[1] = 0;
  d->setFont(u8g2_font_helvB14_tf);
  d->drawStr(x, base, a);
  int w = d->getStrWidth(a);
  d->setFont(u8g2_font_helvB08_tf);
  d->drawStr(x + w + 1, base - 6, b);
}

void drawFuelRow(int y, const char* sort, const FuelBest& b) {
  d->setFont(u8g2_font_helvB08_tf);
  d->drawStr(0, y + 13, sort);
  if (!b.price) { d->setFont(u8g2_font_helvR08_tf); d->drawUTF8(24, y + 13, "keine offen"); return; }
  drawFuelPrice(22, y + 16, b.price);
  d->setFont(u8g2_font_helvR08_tf);
  String n = b.name;
  while (n.length() > 1 && d->getUTF8Width(n.c_str()) > 128 - 70) {
    size_t cut = n.length() - 1; while (cut > 0 && ((uint8_t)n[cut] & 0xC0) == 0x80) cut--; n = n.substring(0, cut);
  }
  d->drawUTF8(70, y + 8, n.c_str());
  char km[16]; snprintf(km, sizeof(km), "%.1f km", b.dist);
  for (char* c = km; *c; c++) if (*c == '.') *c = ',';
  d->drawStr(70, y + 18, km);
}

void drawFuelSlide() {
  FuelData f = fuelGet();
  char r[12]; snprintf(r, sizeof(r), "%.0f km", cfg.fuelRad);
  slideHeader("Spritpreise");
  if (!f.valid) {
    d->setFont(u8g2_font_helvR08_tf);
    if (f.err[0]) { drawCentered("Abruf fehlgeschlagen:", 32); String e = f.err; drawCentered(e.substring(0, 26).c_str(), 46); }
    else drawCentered(wifiOk() ? "Preise werden geladen ..." : "kein WLAN", 38);
    return;
  }
  drawFuelRow(13, "E5", f.e5);
  d->drawHLine(0, 37, 128);
  drawFuelRow(39, "E10", f.e10);
}

void handleFuel() {
  if (server.hasArg("refresh")) fuelForce = true;
  FuelData f = fuelGet();
  String j; j.reserve(1400);
  auto best = [](const FuelBest& b) -> String {
    if (!b.price) return String("null");
    return "{\"p\":" + String(b.price, 3) + ",\"dist\":" + String(b.dist, 1) + ",\"name\":\"" + jsonEsc(b.name) + "\"}";
  };
  j = "{\"ok\":true,\"key\":" + String(cfg.fuelKey.length() ? "true" : "false") + ",\"valid\":" + String(f.valid ? "true" : "false");
  j += ",\"busy\":" + String(fuelBusy || fuelForce ? "true" : "false") + ",\"shown\":" + String(fuelVisible ? "true" : "false");
  j += ",\"age\":" + String(f.valid ? (millis() - f.at) / 1000 : 0) + ",\"rad\":" + String(cfg.fuelRad, 0);
  j += ",\"total\":" + String(f.total) + ",\"open\":" + String(f.open) + ",\"err\":\"" + jsonEsc(f.err) + "\"";
  j += ",\"e5\":" + best(f.e5) + ",\"e10\":" + best(f.e10) + ",\"stations\":[";
  for (int i = 0; i < f.n; i++) {
    const FuelStation& s = f.st[i];
    if (i) j += ",";
    j += "{\"name\":\"" + jsonEsc(s.name) + "\",\"dist\":" + String(s.dist, 1) + ",\"e5\":" + String(s.e5, 3) + ",\"e10\":" + String(s.e10, 3) +
         ",\"open\":" + String(s.open ? "true" : "false") + "}";
  }
  j += "]}";
  sendJson(j);
}

extern volatile bool wifiForce;
extern volatile uint8_t dnsFails;

void weatherTask(void*) {
  uint32_t lastDns = 0;
  vTaskDelay(pdMS_TO_TICKS(5000));                        // nicht alles in der ersten Sekunde nach dem Verbinden
  for (;;) {
    uint32_t now = millis();
    // Lebt die Verbindung wirklich? Alle 2 min DNS testen; 3 Fehler in Folge -> neu verbinden
    if (wifiOk() && now - lastDns > 120000) {
      lastDns = now;
      IPAddress ip;
      if (resolveHost("pool.ntp.org", ip)) dnsFails = 0;
      else { dnsFails = dnsFails + 1; if (dnsFails >= 3) { dnsFails = 0; wifiForce = true; } }
    }
    bool due = wxForce || (now - wxLast > WEATHER_INTERVAL_MS) || ((!wxValid || wxRetry) && now - wxLast > 60000);
    if (wifiOk() && due) {
      wxForce = false;
      fetchWeather();
      wxLast = millis();
    }
    if (wifiOk()) fuelTick(millis());
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

const char* wxText(int c) {
  if (c < 0)  return "-";
  if (c == 0) return "Klar";
  if (c <= 2) return "Heiter";
  if (c == 3) return "Bewölkt";
  if (c == 45 || c == 48) return "Nebel";
  if (c >= 51 && c <= 57) return "Niesel";
  if (c >= 61 && c <= 67) return "Regen";
  if (c >= 71 && c <= 77) return "Schnee";
  if (c >= 80 && c <= 82) return "Schauer";
  if (c == 85 || c == 86) return "Schneeschauer";
  if (c >= 95) return "Gewitter";
  return "?";
}

void drawSun(int cx, int cy, int r) {
  d->drawDisc(cx, cy, r);
  for (int i = 0; i < 8; i++) {
    float a = i * PI / 4;
    d->drawLine(cx + cosf(a) * (r + 3), cy + sinf(a) * (r + 3), cx + cosf(a) * (r + 6), cy + sinf(a) * (r + 6));
  }
}

void drawCloud(int ox, int oy) {
  const int dx[3] = {12, 22, 31}, dy[3] = {20, 15, 21}, rr[3] = {7, 9, 6};
  d->setDrawColor(0);
  for (int i = 0; i < 3; i++) d->drawDisc(ox + dx[i], oy + dy[i], rr[i] + 2);
  d->drawBox(ox + 10, oy + 18, 23, 12);
  d->setDrawColor(1);
  for (int i = 0; i < 3; i++) d->drawDisc(ox + dx[i], oy + dy[i], rr[i]);
  d->drawBox(ox + 12, oy + 20, 19, 8);
}

void drawWxIcon(int c, int ox, int oy) {
  if (c == 0) { drawSun(ox + 20, oy + 18, 8); return; }
  if (c <= 2) { drawSun(ox + 14, oy + 12, 6); drawCloud(ox + 2, oy + 4); return; }
  if (c == 45 || c == 48) { for (int i = 0; i < 4; i++) d->drawHLine(ox + 4 + (i % 2) * 4, oy + 10 + i * 6, 30); return; }
  drawCloud(ox, oy);
  if ((c >= 51 && c <= 67) || (c >= 80 && c <= 82))
    for (int i = 0; i < 4; i++) d->drawLine(ox + 13 + i * 6, oy + 31, ox + 10 + i * 6, oy + 36);
  else if ((c >= 71 && c <= 77) || c == 85 || c == 86)
    for (int i = 0; i < 4; i++) d->drawDisc(ox + 12 + i * 6, oy + 32 + (i % 2) * 3, 1);
  else if (c >= 95) {
    d->drawLine(ox + 22, oy + 28, ox + 17, oy + 34); d->drawLine(ox + 17, oy + 34, ox + 23, oy + 34);
    d->drawLine(ox + 23, oy + 34, ox + 18, oy + 40);
  }
}

// =====================================================================
//  Pac-Man-Uhr
//  Ziffern aus Pellets. Pac-Man (verfolgt von einem Geist) läuft auf einem
//  Rundkurs ober- und unterhalb der Ziffern – ohne die Pellets der Uhrzeit zu
//  berühren. Erst kurz vor dem Minutenwechsel geht er genau in die Ziffern,
//  die sich ändern, frisst sie, und zur vollen Minute erscheint die neue Zahl.
// =====================================================================
const uint8_t DIGIT5x7[10][7] = {
  {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E},  // 0
  {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E},  // 1
  {0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F},  // 2
  {0x1F, 0x02, 0x04, 0x02, 0x01, 0x11, 0x0E},  // 3
  {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02},  // 4
  {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E},  // 5
  {0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E},  // 6
  {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08},  // 7
  {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E},  // 8
  {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C},  // 9
};
const int PC_DOT = 3, PC_PITCH = 5, PC_DY = 16;     // Ziffern: y 16..48
#define PC_W (4 * PC_PITCH + PC_DOT)                // 23 px
const int PC_DX[4] = {64 - 2 * PC_W - 15, 64 - PC_W - 11, 64 + 11, 64 + PC_W + 15};   // 3, 30, 75, 102
const int PAC_R = 5;                                 // Figurenradius
const int LANE_TOP = 7, LANE_BOT = 57;               // Rundkurs (berührt keine Ziffer)
const int EAT_Y[3] = {22, 34, 46};                   // Fressbahnen innerhalb einer Ziffer
const int OFF_L = -12, OFF_R = 140;                  // Wendepunkte außerhalb des Bildes
#define PAC_ROAM_SPEED 2                             // px pro 30-ms-Schritt
#define PAC_FAST_SPEED 4

PacState pacState = PAC_ROAM;
PacWP    pacPath[40];
uint8_t  pacPathLen = 0, pacPathIdx = 0;
float    pacX = OFF_L, pacY = LANE_TOP;
int8_t   pacDX = 1, pacDY = 0;
int8_t   ringCorner = 0, ringDir = 1;               // Ecken: 0 oben-links, 1 oben-rechts, 2 unten-rechts, 3 unten-links
const int16_t RING_X[4] = {OFF_L, OFF_R, OFF_R, OFF_L};
const int16_t RING_Y[4] = {LANE_TOP, LANE_TOP, LANE_BOT, LANE_BOT};
uint8_t  pcPop = 7;
bool     pcEaten = false;
int8_t   planCorner = 0, planDir = 1;
bool     pcWakaNow = false;          // Waka-Waka nur bei Stundenwechsel
int16_t  pacHX[16], pacHY[16];
int8_t   pacHDX[16];
uint8_t  pacHPos = 0;
bool     pcHistInit = false;

void pcFill(int i, int8_t digit, uint8_t rows) {
  for (int r = 0; r < 7; r++) pcMask[i][r] = (r < rows && digit >= 0) ? DIGIT5x7[digit][r] : 0;
}

void pcDigitsAt(time_t t, int8_t out[4]) {
  struct tm tm; localtime_r(&t, &tm);
  out[0] = tm.tm_hour / 10; out[1] = tm.tm_hour % 10; out[2] = tm.tm_min / 10; out[3] = tm.tm_min % 10;
}

void pcCurrent(int8_t out[4]) { pcDigitsAt(time(nullptr), out); }

bool pcDiff(const int8_t a[4], const int8_t b[4]) {
  for (int i = 0; i < 4; i++) if (a[i] != b[i]) return true;
  return false;
}

void pacRoamFromCorner();

void pcReset() {
  int8_t cur[4]; pcCurrent(cur);
  for (int i = 0; i < 4; i++) { pcShown[i] = cur[i]; pcFill(i, cur[i], 7); }
  pcPop = 7; pcWait = false; pcEaten = false;
  if (pacState == PAC_EAT) { pacState = PAC_ROAM; pacX = OFF_L; pacY = LANE_TOP; ringCorner = 0; pacPathLen = 0; }
}

// Demo: alle vier Ziffern werden sofort angesteuert und gefressen
void pcDemo() {
  for (int i = 0; i < 4; i++) { pcShown[i] = (pcShown[i] < 0 ? 0 : pcShown[i] + 3) % 10; pcFill(i, pcShown[i], 7); }
  pcPop = 7; pcWait = false; pcEaten = false;
  pcLastDraw = millis();
}

// ---- Rundkurs ----
void pacRoamFromCorner() {
  if (random(100) < 30) ringDir = -ringDir;                 // an einer (unsichtbaren) Ecke umdrehen
  int next = (ringCorner + ringDir + 4) % 4;
  pacPath[0] = {RING_X[next], RING_Y[next], false};
  pacPathLen = 1; pacPathIdx = 0;
  ringCorner = next;
}

// ---- Fressplan: nur in die geänderten Ziffern, Stunden und Minuten getrennt ----
uint8_t pcPlanAdd(PacWP* p, uint8_t n, int x, int y, bool eat) {
  if (n < 40 && (n == 0 || p[n - 1].x != x || p[n - 1].y != y)) p[n++] = {(int16_t)x, (int16_t)y, eat};
  return n;
}

// Baut den Weg ab der aktuellen Position, liefert die Dauer in ms
uint32_t pcBuildPlan(const int8_t target[4], PacWP* p, uint8_t& n) {
  n = 0;
  for (int i = 0; i < 4; i++) { pcChanged[i] = target[i] != pcShown[i]; pcNew[i] = target[i]; }
  int gx0[2], gx1[2], gc = 0;
  for (int side = 0; side < 2; side++) {                     // 0 = Stunden, 1 = Minuten
    int a = side * 2, first = -1, last = -1;
    for (int i = a; i < a + 2; i++) if (pcChanged[i]) { if (first < 0) first = i; last = i; }
    if (first < 0) continue;
    gx0[gc] = PC_DX[first] + 2;                              // Mittelpunkt-Bereich: Figur bleibt innerhalb der Gruppe
    gx1[gc] = PC_DX[last] + PC_W - 2;
    gc++;
  }
  if (!gc) return 0;
  int x = (int)pacX, y = (int)pacY;
  bool fromTop = y < 32;
  int lane = fromTop ? LANE_TOP : LANE_BOT;
  n = pcPlanAdd(p, n, x, lane, false);                       // ggf. außerhalb des Bildes auf die Bahn
  int order[2] = {0, 1};
  if (gc == 2 && abs(x - (gx0[1] + gx1[1]) / 2) < abs(x - (gx0[0] + gx1[0]) / 2)) { order[0] = 1; order[1] = 0; }
  for (int k = 0; k < gc; k++) {
    int g = order[k];
    int sx = abs(x - gx0[g]) <= abs(x - gx1[g]) ? gx0[g] : gx1[g];
    int ex = sx == gx0[g] ? gx1[g] : gx0[g];
    int L[3] = {EAT_Y[0], EAT_Y[1], EAT_Y[2]};
    if (!fromTop) { L[0] = EAT_Y[2]; L[2] = EAT_Y[0]; }
    n = pcPlanAdd(p, n, sx, lane, false);                    // auf der Bahn bis über die Ziffer
    n = pcPlanAdd(p, n, sx, L[0], true);                     // hinein
    n = pcPlanAdd(p, n, ex, L[0], true);
    n = pcPlanAdd(p, n, ex, L[1], true);
    n = pcPlanAdd(p, n, sx, L[1], true);
    n = pcPlanAdd(p, n, sx, L[2], true);
    n = pcPlanAdd(p, n, ex, L[2], true);
    fromTop = !fromTop;                                      // auf der anderen Seite wieder hinaus
    lane = fromTop ? LANE_TOP : LANE_BOT;
    n = pcPlanAdd(p, n, ex, lane, false);
    x = ex;
  }
  // danach weiter im Rundkurs: zur nächsten Ecke auf dieser Bahn
  bool goRight = x >= 64;
  int corner = fromTop ? (goRight ? 1 : 0) : (goRight ? 2 : 3);
  n = pcPlanAdd(p, n, RING_X[corner], RING_Y[corner], false);
  planCorner = corner;
  planDir = fromTop ? (goRight ? 1 : -1) : (goRight ? -1 : 1);
  // Dauer bis zum letzten Fress-Punkt
  int lastEat = -1;
  for (uint8_t i = 0; i < n; i++) if (p[i].eat) lastEat = i;
  uint32_t steps = 0;
  float cx = pacX, cy = pacY;
  for (int i = 0; i <= lastEat; i++) {
    steps += (uint32_t)((fabsf(p[i].x - cx) + fabsf(p[i].y - cy)) / PAC_FAST_SPEED + 0.99f);
    cx = p[i].x; cy = p[i].y;
  }
  return steps * 30;
}

void pcAdoptPlan(const PacWP* p, uint8_t n, bool waitForChange) {
  memcpy(pacPath, p, sizeof(PacWP) * n);
  pacPathLen = n; pacPathIdx = 0;
  ringCorner = planCorner; ringDir = planDir;
  pacState = PAC_EAT;
  pcWait = waitForChange;
  pcEaten = false;
  pcWakaNow = cfg.pacSound && (pcChanged[0] || pcChanged[1]);   // nur wenn sich die Stunde ändert
}

void pacRecord() {
  pacHPos = (pacHPos + 1) % 16;
  pacHX[pacHPos] = (int16_t)pacX; pacHY[pacHPos] = (int16_t)pacY; pacHDX[pacHPos] = pacDX ? pacDX : pacHDX[(pacHPos + 15) % 16];
}

void pacEatAround() {
  bool ate = false;
  for (int i = 0; i < 4; i++) {
    if (!pcChanged[i]) continue;                             // nur Ziffern, die sich ändern
    for (int r = 0; r < 7; r++) for (int c = 0; c < 5; c++) {
      uint8_t bit = 0x10 >> c;
      if (!(pcMask[i][r] & bit)) continue;
      float dx = PC_DX[i] + c * PC_PITCH + PC_DOT / 2.0f - pacX;
      float dy = PC_DY + r * PC_PITCH + PC_DOT / 2.0f - pacY;
      if (fabsf(dx) <= 4.5f && fabsf(dy) <= 7) { pcMask[i][r] &= ~bit; ate = true; }
    }
  }
  if (ate && pcWakaNow && since(pcLastWaka) > 110) {
    pcLastWaka = millis(); pcWakaHi = !pcWakaHi;
    beep(pcWakaHi ? 660 : 440, 45);
  }
}

void pcStep() {
  if (pacPathIdx >= pacPathLen) {                            // Weg zu Ende
    if (pacState == PAC_EAT) pacState = PAC_ROAM;
    pacRoamFromCorner();
  }
  PacWP& w = pacPath[pacPathIdx];
  float sp = pacState == PAC_EAT ? PAC_FAST_SPEED : PAC_ROAM_SPEED;
  float dx = w.x - pacX, dy = w.y - pacY;
  if (fabsf(dx) > 0.01f) { pacDX = dx > 0 ? 1 : -1; pacDY = 0; pacX += fabsf(dx) < sp ? dx : pacDX * sp; }
  else if (fabsf(dy) > 0.01f) { pacDY = dy > 0 ? 1 : -1; pacDX = 0; pacY += fabsf(dy) < sp ? dy : pacDY * sp; }
  if (w.eat) pacEatAround();
  if (fabsf(w.x - pacX) < 0.01f && fabsf(w.y - pacY) < 0.01f) pacPathIdx++;
  pacRecord();

  // alles gefressen? -> neue Ziffern vormerken
  if (pacState == PAC_EAT && !pcEaten) {
    bool empty = true;
    for (int i = 0; i < 4; i++) if (pcChanged[i]) for (int r = 0; r < 7; r++) if (pcMask[i][r]) empty = false;
    if (empty) {
      pcEaten = true;
      for (int i = 0; i < 4; i++) if (pcChanged[i]) pcShown[i] = pcNew[i];
      pcPop = 0;
      pcWaitSince = millis();
    }
  }
  // neue Ziffern aufbauen – bei vorgezogenem Fressen erst, wenn die Minute gewechselt hat
  if (pcEaten && pcPop < 7) {
    if (pcWait && pcDiff(pcNow, pcNew) && since(pcWaitSince) < 8000) return;
    pcWait = false;
    pcPop++;
    for (int i = 0; i < 4; i++) if (pcChanged[i]) pcFill(i, pcShown[i], pcPop);
    if (pcPop == 7) { pcEaten = false; if (pcWakaNow) beep(1760, 40); pcWakaNow = false; }
  }
}

// mouth: 0 = zu, 1 = halb, 2 = weit offen; (dx,dy) = Blickrichtung
void drawPacman(int x, int y, int r, int dx, int dy, uint8_t mouth) {
  d->drawDisc(x, y, r);
  if (!mouth) return;
  int h = mouth == 2 ? r + 3 : r / 2 + 1;
  d->setDrawColor(0);
  if (dy == 0) d->drawTriangle(x - dx, y, x + dx * (r + 2), y - h, x + dx * (r + 2), y + h);
  else         d->drawTriangle(x, y - dy, x - h, y + dy * (r + 2), x + h, y + dy * (r + 2));
  d->setDrawColor(1);
}

uint8_t pacMouth(uint32_t now) { static const uint8_t P[4] = {2, 1, 0, 1}; return P[(now / 70) % 4]; }

void drawGhost(int x, int y, int dir, uint32_t now, int r) {   // (x,y) = Mitte
  d->drawDisc(x, y - 1, r, U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_UPPER_RIGHT);
  d->drawBox(x - r, y - 1, 2 * r + 1, r + 1);
  bool ph = (now / 150) % 2;                              // wackelnder Saum
  for (int i = 0; i <= 2 * r; i++) if ((i + ph) % 3 != 1) d->drawPixel(x - r + i, y + r);
  int ew = r > 4 ? 3 : 2, eh = r > 4 ? 4 : 3, ex = r > 4 ? 4 : 3;
  d->setDrawColor(0);
  d->drawBox(x - ex, y - eh + 1 - (r > 4), ew, eh); d->drawBox(x + ex - ew + 1, y - eh + 1 - (r > 4), ew, eh);
  d->setDrawColor(1);
  int px = dir > 0 ? ew - 1 : 0;                          // Pupillen schauen in Laufrichtung
  d->drawPixel(x - ex + px, y - 1 - (r > 4)); d->drawPixel(x + ex - ew + 1 + px, y - 1 - (r > 4));
}

void drawPacClock(uint32_t now, int ox, int oy) {
  if (!timeValid()) {
    d->setFont(u8g2_font_pressstart2p_8f);
    drawCentered("READY!", 30);
    d->setFont(u8g2_font_helvR08_tf);
    drawCentered("Zeit wird geholt...", 46);
    return;
  }
  if (since(pcLastDraw) > 2000 || pcShown[0] < 0) pcReset();
  pcLastDraw = millis();
  if (!pcHistInit) {
    for (int i = 0; i < 16; i++) { pacHX[i] = (int16_t)pacX; pacHY[i] = (int16_t)pacY; pacHDX[i] = 1; }
    pcHistInit = true;
  }

  struct timeval tv; gettimeofday(&tv, nullptr);
  struct tm tm; localtime_r(&tv.tv_sec, &tm);
  pcDigitsAt(tv.tv_sec, pcNow);

  if (pacState == PAC_ROAM && pcPop >= 7) {
    static PacWP plan[40];
    uint8_t n = 0;
    int32_t msToNext = (59 - tm.tm_sec) * 1000 + (999 - tv.tv_usec / 1000);
    int8_t nxt[4]; pcDigitsAt(tv.tv_sec - tm.tm_sec + 60, nxt);
    if (pcDiff(pcNow, pcShown)) {                          // Zeitsprung / Demo: sofort hin und fressen
      if (pcBuildPlan(pcNow, plan, n)) pcAdoptPlan(plan, n, false);
    } else if (pcDiff(nxt, pcShown) && msToNext < 10000) {
      uint32_t dur = pcBuildPlan(nxt, plan, n);
      if (dur && msToNext <= (int32_t)(dur + 350)) pcAdoptPlan(plan, n, true);   // gerade rechtzeitig losrennen
    }
  }
  uint8_t steps = 0;
  while (since(pcLastStep) >= 30 && steps++ < 4) { pcLastStep += 30; pcStep(); }
  if (steps >= 4) pcLastStep = millis();

  // Ziffern aus Pellets
  for (int i = 0; i < 4; i++)
    for (int r = 0; r < 7; r++)
      for (int c = 0; c < 5; c++)
        if (pcMask[i][r] & (0x10 >> c))
          d->drawBox(ox + PC_DX[i] + c * PC_PITCH, oy + PC_DY + r * PC_PITCH, PC_DOT, PC_DOT);

  // Doppelpunkt = Power-Pellets (blinken)
  if (tm.tm_sec % 2 == 0) {
    d->drawDisc(ox + 64, oy + PC_DY + 9, 2);
    d->drawDisc(ox + 64, oy + PC_DY + 24, 2);
  }

  // Geist folgt Pac-Mans Spur
  uint8_t gi = (pacHPos + 16 - (pacState == PAC_ROAM ? 9 : 5)) % 16;
  drawGhost(ox + pacHX[gi], oy + pacHY[gi], pacHDX[gi] ? pacHDX[gi] : 1, now, PAC_R);
  drawPacman(ox + (int)pacX, oy + (int)pacY, PAC_R, pacDX, pacDY, pacMouth(now));
}


// =====================================================================
//  Weitere Uhr-Designs
//  Gemeinsamer Ablauf: Phase 1 = die alten Ziffern verschwinden (beginnt so,
//  dass sie zur vollen Minute fertig ist), Phase 2 = die neuen Ziffern kommen –
//  erst, wenn die Minute tatsächlich gewechselt hat. Alle Figuren sind eigene Entwürfe.
// =====================================================================
const char* const WDAY_SHORT[7] = {"So", "Mo", "Di", "Mi", "Do", "Fr", "Sa"};   // tm_wday
const char* const CLOCK_NAMES[CS_COUNT] = {"Pac-Man", "Fallende Blöcke", "Schlange", "Raumschiff",
                                               "Katze", "Klappzahlen", "Tischtennis", "Wechselnd", "Baustelle"};
const uint16_t CK_OUT[CS_COUNT] = {0, 900, 1400, 1700, 2200, 0, 3000, 0, 8000};   // ms vor dem Minutenwechsel
const uint16_t CK_IN[CS_COUNT]  = {0, 1300, 1300, 800, 900, 320, 700, 0, 9000};   // ms danach

int8_t   ckShown[4] = {-1, -1, -1, -1}, ckTarget[4], ckOld[4];
bool     ckChg[4];
uint8_t  ckPhase = 0, ckActive = 0xFF, ckAuto = 0, ckFx = 0;
uint32_t ckT0 = 0, ckLastDraw = 0, ckLastStep = 0;
int8_t   ckPreview = -1;                 // Vorschau aus dem Dashboard (nicht gespeichert)
int      ckOX = 0, ckOY = 0;             // Verschiebung (Nacht-Uhr gegen Einbrennen)

float ckEase(float p) { p = constrain(p, 0.0f, 1.0f); return p * p * (3 - 2 * p); }
float ckProg(uint16_t dur) { return dur ? constrain(since(ckT0) / (float)dur, 0.0f, 1.0f) : 1.0f; }
bool  ckHourFx() { return cfg.pacSound && (ckChg[0] || ckChg[1]); }
void  ckSound(uint8_t bit, const Note* n, uint8_t len) {   // Geräusch zur vollen Stunde, je Übergang einmal
  if (ckFx & bit) return;
  ckFx |= bit;
  if (ckHourFx()) playNotes(n, len);
}
uint32_t ckHash(uint32_t a) { a ^= a >> 16; a *= 0x7feb352dU; a ^= a >> 15; a *= 0x846ca68bU; a ^= a >> 16; return a; }

// 5x7-Ziffer zeichnen: look 0 = volle Kästchen, 1 = Block mit Glanzpunkt, 2 = Punkt (sz 3)
void ckBits(int8_t dg, int x, int y, int pitch, int sz, uint8_t look) {
  if (dg < 0 || dg > 9) return;
  for (int r = 0; r < 7; r++)
    for (int c = 0; c < 5; c++)
      if (DIGIT5x7[dg][r] & (0x10 >> c)) {
        int px = ckOX + x + c * pitch, py = ckOY + y + r * pitch;
        d->drawBox(px, py, sz, sz);
        if (look == 1) { d->setDrawColor(0); d->drawPixel(px + 1, py + 1); d->setDrawColor(1); }
      }
}

void ckColon(int y1, int y2) {
  time_t t = time(nullptr);
  if (t % 2) return;
  d->drawBox(ckOX + 63, ckOY + y1, 3, 3);
  d->drawBox(ckOX + 63, ckOY + y2, 3, 3);
}

// Ziffer i: was zeigen? (für Designs ohne eigene Logik)
int8_t ckDigit(int i) { return ckShown[i]; }

// ---------------------------------------------------------------- Fallende Blöcke
uint8_t blFloor[2][32];
void blMakeFloor(uint32_t seed) {
  for (int r = 0; r < 2; r++)
    for (int c = 0; c < 32; c++) {
      uint32_t h = ckHash(seed * 131 + r * 37 + c);
      blFloor[r][c] = r == 1 ? (h % 5 != 0) : (h % 3 == 0);
    }
}

void blDraw(uint32_t now) {
  const int Y = 15;
  uint32_t el = since(ckT0);
  for (int i = 0; i < 4; i++) {
    int8_t dg = ckShown[i];
    if (!ckChg[i] || ckPhase == 0) { ckBits(dg, PC_DX[i], Y, 5, 4, 1); continue; }
    for (int r = 0; r < 7; r++)
      for (int c = 0; c < 5; c++) {
        if (!(DIGIT5x7[dg][r] & (0x10 >> c))) continue;
        int bx = ckOX + PC_DX[i] + c * 5, by = Y + r * 5;
        float y;
        if (ckPhase == 1) {                                     // runterfallen, untere Reihen zuerst
          float t = (float)el - c * 35 - (6 - r) * 20;
          y = by + (t > 0 ? 0.0003f * t * t : 0);
        } else {                                                 // neue Reihen fallen von oben und stapeln sich
          float st = (6 - r) * 140.0f, f = (el - st) / 260.0f;
          if (f <= 0) continue;
          f = min(f, 1.0f);
          y = -6 + (by + 6) * f * f;
        }
        if (y > 63) continue;
        int iy = ckOY + (int)y;
        d->drawBox(bx, iy, 4, 4);
        d->setDrawColor(0); d->drawPixel(bx + 1, iy + 1); d->setDrawColor(1);
      }
  }
  ckColon(Y + 9, Y + 20);
  // Boden: zur vollen Minute wird die untere Reihe voll, blinkt und wird abgeräumt
  bool clearing = ckPhase == 2 && el < 600;
  for (int r = 0; r < 2; r++)
    for (int c = 0; c < 32; c++) {
      bool on = blFloor[r][c];
      if (clearing && r == 1) on = c >= (int)(el * 32 / 600);   // Reihe wird von links abgeräumt
      if (on) d->drawBox(ckOX + c * 4, ckOY + 56 + r * 4, 3, 3);
    }
  if (ckPhase == 2 && el >= 600 && !(ckFx & 2)) { ckFx |= 2; blMakeFloor((uint32_t)(time(nullptr) / 60)); }
  if (ckPhase == 2) {
    static const Note FX[] = {{523, 50}, {659, 50}, {784, 50}, {1047, 120}};
    ckSound(1, FX, 4);
  }
}

// ---------------------------------------------------------------- Schlange
float   snS = 0, snApple = 90;
uint8_t snLen = 6;
void snTrackXY(float s, int& x, int& y) {          // Rundkurs: oben nach rechts, unten zurück
  int t = ((int)s % 256 + 256) % 256;
  if (t < 128) { x = t; y = 6; } else { x = 255 - t; y = 58; }
}

uint8_t snCells(int8_t dg, uint8_t* out) {          // Schlangenlinien-Reihenfolge der Punkte
  uint8_t n = 0;
  if (dg < 0) return 0;
  for (int r = 0; r < 7; r++)
    for (int k = 0; k < 5; k++) {
      int c = (r % 2) ? 4 - k : k;
      if (DIGIT5x7[dg][r] & (0x10 >> c)) out[n++] = r * 5 + c;
    }
  return n;
}

void snCellXY(int i, uint8_t cell, int& x, int& y) {
  x = ckOX + PC_DX[i] + (cell % 5) * 5 + 1;
  y = ckOY + PC_DY + (cell / 5) * 5 + 1;
}

void snHead(int x, int y, int dir) {
  d->drawBox(x - 2, y - 2, 5, 5);
  d->setDrawColor(0); d->drawPixel(x + (dir >= 0 ? 1 : -1), y - 1); d->setDrawColor(1);
}

void snStep() {
  snS += 1.3f;
  if (snS >= 256) { snS -= 256; snApple -= 256; }
  float ahead = snApple - snS;
  if (ahead < 0) ahead += 256;
  if (ahead < 1.5f) {                                          // Apfel gefressen
    snLen = snLen >= 16 ? 6 : snLen + 1;
    snApple = snS + 60 + random(150);
  }
}

void snDraw(uint32_t now) {
  uint32_t el = since(ckT0);
  uint8_t cells[35];
  for (int i = 0; i < 4; i++) {
    if (!ckChg[i] || ckPhase == 0) { ckBits(ckShown[i], PC_DX[i], PC_DY, 5, 3, 2); continue; }
    uint8_t n = snCells(ckShown[i], cells);
    if (!n) continue;
    int x, y;
    if (ckPhase == 1) {                                        // alte Ziffer wird aufgefressen
      float p = ckProg(CK_OUT[CS_SNAKE]);
      int k = (int)(p * n + 0.5f);
      for (int j = k; j < n; j++) { snCellXY(i, cells[j], x, y); d->drawBox(x - 1, y - 1, 3, 3); }
      if (k < n) {
        int px = -1, py = -1;
        for (int j = max(0, k - 3); j <= k; j++) {             // Körper + Kopf
          snCellXY(i, cells[j], x, y);
          if (px >= 0) { d->drawLine(px, py, x, y); d->drawLine(px, py + 1, x, y + 1); }
          d->drawBox(x - 1, y - 1, 3, 3);
          px = x; py = y;
        }
        snCellXY(i, cells[k], x, y);
        snHead(x, y, (cells[k] / 5) % 2 ? -1 : 1);
      }
    } else {                                                   // neue Ziffer wird gezeichnet
      float p = ckProg(CK_IN[CS_SNAKE]);
      int k = (int)ceilf(p * n);
      for (int j = 0; j < k && j < n; j++) { snCellXY(i, cells[j], x, y); d->drawBox(x - 1, y - 1, 3, 3); }
      if (p < 1 && k > 0) { snCellXY(i, cells[k - 1], x, y); snHead(x, y, (cells[k - 1] / 5) % 2 ? -1 : 1); }
    }
  }
  ckColon(PC_DY + 8, PC_DY + 23);
  // Schlange und Apfel am Rand
  int ax, ay; snTrackXY(snApple, ax, ay);
  d->drawDisc(ckOX + ax, ckOY + ay, 2); d->drawPixel(ckOX + ax + 1, ckOY + ay - 3);
  for (int k = snLen - 1; k >= 0; k--) {
    int x, y; snTrackXY(snS - k * 4, x, y);
    if (k == 0) snHead(ckOX + x, ckOY + y, y < 32 ? 1 : -1);
    else d->drawBox(ckOX + x - 1, ckOY + y - 1, 3, 3);
  }
  if (ckPhase == 2) {
    static const Note FX[] = {{330, 40}, {392, 40}, {523, 70}};
    ckSound(1, FX, 3);
  }
}

// ---------------------------------------------------------------- Raumschiff
int8_t  spStarX[20], spStarY[20];
uint8_t spStars = 0;
float   spX0 = 64, spTX = 64;

void spInit() {
  spStars = 0;
  for (int k = 0; k < 20; k++) {                       // gleichmäßig über den Himmel oberhalb der Ziffern
    spStarX[k] = k * 128 / 20 + ckHash(k + 11) % 5;
    spStarY[k] = 1 + ckHash(k + 97) % 11;
  }
  spStars = 20;
}

float spIdleX(uint32_t now) { return 64 + 44 * sinf(now / 2600.0f); }

void spShip(int x, int y, uint32_t now) {        // eigenes Design: Pfeilschiff mit Flügeln
  d->drawTriangle(x, y - 7, x - 3, y + 1, x + 3, y + 1);
  d->drawBox(x - 6, y - 1, 13, 3);
  d->drawBox(x - 6, y - 4, 2, 4); d->drawBox(x + 5, y - 4, 2, 4);
  d->setDrawColor(0); d->drawPixel(x, y - 3); d->setDrawColor(1);
  if ((now / 80) % 2) { d->drawVLine(x - 1, y + 2, 2); d->drawVLine(x + 1, y + 2, 1); }
  else d->drawVLine(x, y + 2, 3);
}

void spDraw(uint32_t now) {
  if (!spStars) spInit();
  for (int k = 0; k < spStars; k++) {
    if ((now / 400 + k * 7) % 9 == 0) continue;               // funkeln
    d->drawPixel(ckOX + spStarX[k], ckOY + spStarY[k]);
    if (k % 5 == 0 && (now / 400 + k) % 4 == 0) {
      d->drawPixel(ckOX + spStarX[k] - 1, ckOY + spStarY[k]); d->drawPixel(ckOX + spStarX[k] + 1, ckOY + spStarY[k]);
    }
  }
  // Untertasse oben, alle 18 s
  uint32_t ut = now % 18000;
  if (ut < 6000) {
    int ux = -14 + (int)(ut * 156 / 6000);
    d->drawFilledEllipse(ckOX + ux, ckOY + 7, 7, 2);
    d->drawDisc(ckOX + ux, ckOY + 5, 3, U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_UPPER_RIGHT);
    d->setDrawColor(0);
    for (int k = -4; k <= 4; k += 4) if (((now / 150) + k) % 2) d->drawPixel(ckOX + ux + k, ckOY + 7);
    d->setDrawColor(1);
  }
  uint32_t el = since(ckT0);
  float shipX = spIdleX(now);
  if (ckPhase == 1) shipX = spX0 + (spTX - spX0) * ckEase(el / 700.0f);
  if (ckPhase == 2) shipX = spTX + (spIdleX(now) - spTX) * ckEase(el / (float)CK_IN[CS_SPACE]);
  for (int i = 0; i < 4; i++) {
    int8_t dg = ckShown[i];
    if (!ckChg[i] || ckPhase == 0) { ckBits(dg, PC_DX[i], PC_DY, 5, 3, 0); continue; }
    if (ckPhase == 1) {
      if (el < 950) { ckBits(dg, PC_DX[i], PC_DY, 5, 3, 0); continue; }
      uint32_t te = el - 950;                                   // Explosion
      if (te > 750) continue;
      int cx = PC_DX[i] + 11, cy = PC_DY + 16;
      if (te < 220) d->drawCircle(ckOX + cx, ckOY + cy, 2 + te / 22);
      for (int r = 0; r < 7; r++) for (int c = 0; c < 5; c++) {
        if (!(DIGIT5x7[dg][r] & (0x10 >> c))) continue;
        uint32_t h = ckHash(i * 64 + r * 8 + c + 7);
        if ((int)(h % 100) > 100 - (int)(te * 100 / 750)) continue;   // ausblenden
        float bx = PC_DX[i] + c * 5 + 1, by = PC_DY + r * 5 + 1;
        float vx = (bx - cx) * 0.045f + ((int)(h % 21) - 10) * 0.004f;
        float vy = (by - cy) * 0.045f + ((int)((h >> 8) % 21) - 10) * 0.004f;
        int px = ckOX + (int)(bx + vx * te), py = ckOY + (int)(by + vy * te);
        d->drawPixel(px, py);
        if (te < 300) d->drawPixel(px + 1, py);
      }
    } else {                                                   // hereinbeamen, Zeile für Zeile
      float p = ckProg(CK_IN[CS_SPACE]);
      int rows = (int)(p * 8);
      for (int r = 0; r < 7 && r < rows; r++) for (int c = 0; c < 5; c++)
        if (DIGIT5x7[dg][r] & (0x10 >> c)) d->drawBox(ckOX + PC_DX[i] + c * 5, ckOY + PC_DY + r * 5, 3, 3);
      if (p < 1) {
        int sy = ckOY + PC_DY + min(rows, 7) * 5 - 1;
        for (int x = 0; x < PC_W; x += 2) if (ckHash(x + now / 60) % 3) d->drawPixel(ckOX + PC_DX[i] + x, sy);
      }
    }
  }
  // Laser
  if (ckPhase == 1 && el >= 700 && el < 950) {
    static const Note FX[] = {{1800, 30}, {1400, 30}, {1000, 30}, {700, 50}};
    ckSound(1, FX, 4);
    if ((el / 40) % 2 == 0)
      for (int i = 0; i < 4; i++) if (ckChg[i]) d->drawLine(ckOX + (int)shipX, ckOY + 50, ckOX + PC_DX[i] + 11, ckOY + PC_DY + 33);
  }
  if (ckPhase == 1 && el >= 950) {
    static const Note FX[] = {{150, 60}, {110, 80}, {80, 120}};
    ckSound(2, FX, 3);
  }
  ckColon(PC_DY + 8, PC_DY + 23);
  spShip(ckOX + (int)shipX, ckOY + 57, now);
}

// ---------------------------------------------------------------- Katze
float    catX = 64, catTX = 90, catX0 = 64, catSX = 64;
int8_t   catDir = 1, catHitDir = 1;
uint8_t  catMode = 0;                   // 0 läuft, 1 sitzt
uint32_t catUntil = 0;
const int CAT_DY = 9;                   // Ziffern etwas höher, damit die Katze darunter Platz hat

void catStep() {
  if (catMode == 0) {
    float dx = catTX - catX;
    if (fabsf(dx) < 1) { catMode = 1; catUntil = millis() + 2000 + random(4000); }
    else { catDir = dx > 0 ? 1 : -1; catX += catDir * 0.9f; }
  } else if ((int32_t)(millis() - catUntil) >= 0) {
    catMode = 0;
    do { catTX = 14 + random(100); } while (fabsf(catTX - catX) < 20);
  }
}

// pose: 0 laufen, 1 sitzen, 2 Pfote hoch, 3 nach oben schauen
void catDraw(int x, int dir, uint8_t pose, uint32_t now, bool fast) {
  x += ckOX;
  int oy = ckOY;
  d->drawFilledEllipse(x, oy + 58, 7, 3);                    // Körper
  if (pose == 0) {                                           // Beine
    int f = (now / (fast ? 70 : 150)) % 2;
    for (int k = 0; k < 4; k++) {
      int lx = x + (k < 2 ? -5 + k * 2 : 2 + (k - 2) * 2) + ((k + f) % 2 ? 1 : -1) * (k % 2 ? 0 : 1);
      d->drawVLine(lx, oy + 61, 2);
    }
  } else {
    d->drawBox(x - dir * 6 - 2, oy + 58, 5, 4);               // Hinterteil sitzt
    d->drawVLine(x + dir * 4, oy + 60, 3); d->drawVLine(x + dir * 5, oy + 60, 3);
  }
  int hx = x + dir * 8, hy = oy + (pose == 3 ? 52 : 53);
  d->drawDisc(hx, hy, 4);                                    // Kopf + Ohren
  d->drawTriangle(hx - 4, hy - 2, hx - 3, hy - 7, hx, hy - 3);
  d->drawTriangle(hx, hy - 3, hx + 3, hy - 7, hx + 4, hy - 2);
  d->setDrawColor(0);
  int ey = hy - (pose == 3 ? 2 : 1);
  if ((now % 4000) < 150) { d->drawHLine(hx - 2, ey, 2); d->drawHLine(hx + 1, ey, 2); }   // blinzeln
  else { d->drawPixel(hx - 2, ey); d->drawPixel(hx + 2, ey); }
  d->drawPixel(hx, hy + 1);
  d->setDrawColor(1);
  d->drawLine(hx + 4, hy + 1, hx + 7, hy);                   // Schnurrhaare
  d->drawLine(hx - 4, hy + 1, hx - 7, hy);
  int sw = (int)(3 * sinf(now / 300.0f));                    // Schwanz
  int tx = x - dir * 7, mx = x - dir * 11, tipx = x - dir * 10 + sw;
  d->drawLine(tx, oy + 57, mx, oy + 53); d->drawLine(mx, oy + 53, tipx, oy + 48);
  d->drawLine(tx, oy + 56, mx, oy + 52);
  if (pose == 2) {                                           // Pfote hoch
    d->drawLine(hx + dir * 2, hy - 2, hx + dir * 3, oy + CAT_DY + 35);
    d->drawLine(hx + dir * 3, hy - 2, hx + dir * 4, oy + CAT_DY + 35);
  }
}

float ckBounce(float p) {             // easeOutBounce
  if (p < 1 / 2.75f) return 7.5625f * p * p;
  if (p < 2 / 2.75f) { p -= 1.5f / 2.75f; return 7.5625f * p * p + 0.75f; }
  if (p < 2.5f / 2.75f) { p -= 2.25f / 2.75f; return 7.5625f * p * p + 0.9375f; }
  p -= 2.625f / 2.75f; return 7.5625f * p * p + 0.984375f;
}

void catDrawAll(uint32_t now) {
  uint32_t el = since(ckT0);
  for (int i = 0; i < 4; i++) {
    if (!ckChg[i] || ckPhase == 0) { ckBits(ckShown[i], PC_DX[i], CAT_DY, 5, 3, 0); continue; }
    if (ckPhase == 1) {
      if (el < 1500) { ckBits(ckShown[i], PC_DX[i], CAT_DY, 5, 3, 0); continue; }
      float t = el - 1500;
      int dy = (int)(0.0004f * t * t), dx = (int)(catHitDir * 0.03f * t);
      if (CAT_DY + dy < 64) ckBits(ckShown[i], PC_DX[i] + dx, CAT_DY + dy, 5, 3, 0);
    } else {
      float p = ckProg(CK_IN[CS_CAT]);
      ckBits(ckShown[i], PC_DX[i], CAT_DY - (int)((1 - ckBounce(p)) * 42), 5, 3, 0);
    }
  }
  ckColon(CAT_DY + 8, CAT_DY + 23);
  d->drawHLine(ckOX, ckOY + 63, 128);                        // Tisch
  if (ckPhase == 0) { catDraw((int)catX, catDir, catMode == 0 ? 0 : 1, now, false); return; }
  if (ckPhase == 1) {
    if (el < 1200) { catX = catX0 + (catSX - catX0) * ckEase(el / 1200.0f); catDraw((int)catX, catHitDir, 0, now, true); }
    else if (el < 1500) {
      catX = catSX; catDraw((int)catX, catHitDir, 2, now, false);
      static const Note FX[] = {{900, 80}, {780, 80}, {650, 180}};   // Miau
      ckSound(1, FX, 3);
    }
    else catDraw((int)catX, catHitDir, 1, now, false);
    return;
  }
  catDraw((int)catX, catHitDir, 3, now, false);
  if (((now / 200) % 2) && el < 600) {                       // "!" über dem Kopf
    int hx = ckOX + (int)catX + catHitDir * 8;
    d->drawVLine(hx, ckOY + 41, 3); d->drawPixel(hx, ckOY + 45);
  }
}

// ---------------------------------------------------------------- Klappzahlen
const int FL_X[4] = {1, 31, 67, 97}, FL_W = 30, FL_Y = 12, FL_H = 42;

void flCard(int i, int8_t dg, int y0, int y1) {               // Karte mit Ziffer, nur zwischen y0 und y1
  if (y1 <= y0) return;
  int x = ckOX + FL_X[i];
  d->setClipWindow(max(0, x), max(0, ckOY + y0), min(128, x + FL_W), min(64, ckOY + y1));
  d->drawRBox(x, ckOY + FL_Y, FL_W, FL_H, 3);
  d->setDrawColor(0);
  d->setFont(u8g2_font_logisoso32_tn);
  char s[2] = {(char)('0' + max<int8_t>(dg, 0)), 0};
  d->drawStr(x + (FL_W - d->getStrWidth(s)) / 2, ckOY + FL_Y + 37, s);
  d->setDrawColor(1);
  d->setMaxClipWindow();
}

void flDraw(uint32_t now) {
  struct timeval tv; gettimeofday(&tv, nullptr);
  struct tm tm; localtime_r(&tv.tv_sec, &tm);
  const int MID = FL_Y + FL_H / 2;
  float p = ckPhase == 2 ? ckProg(CK_IN[CS_FLIP]) : 1;
  for (int i = 0; i < 4; i++) {
    if (!ckChg[i] || ckPhase != 2 || p >= 1) { flCard(i, ckShown[i], FL_Y, FL_Y + FL_H); }
    else {
      int8_t nw = ckShown[i], od = ckOld[i];
      if (p < 0.5f) {                                         // obere Klappe (alt) fällt nach unten
        int h = (int)((1 - 2 * p) * (FL_H / 2));
        flCard(i, nw, FL_Y, MID - h);
        flCard(i, od, MID - h, MID);
        flCard(i, od, MID, FL_Y + FL_H);
        d->drawHLine(ckOX + FL_X[i], ckOY + MID - h, FL_W);
      } else {                                                // untere Klappe (neu) klappt herunter
        int h = (int)((2 * p - 1) * (FL_H / 2));
        flCard(i, nw, FL_Y, MID);
        flCard(i, nw, MID, MID + h);
        flCard(i, od, MID + h, FL_Y + FL_H);
        d->setDrawColor(0); d->drawHLine(ckOX + FL_X[i], ckOY + MID + h, FL_W); d->setDrawColor(1);
      }
    }
    d->setDrawColor(0); d->drawHLine(ckOX + FL_X[i], ckOY + MID, FL_W); d->setDrawColor(1);   // Trennfuge
    d->drawPixel(ckOX + FL_X[i], ckOY + MID); d->drawPixel(ckOX + FL_X[i] + FL_W - 1, ckOY + MID);
  }
  if (tm.tm_sec % 2 == 0) { d->drawBox(ckOX + 63, ckOY + 26, 2, 3); d->drawBox(ckOX + 63, ckOY + 38, 2, 3); }
  char b[24];
  static const char* const MON[12] = {"Jan", "Feb", "März", "Apr", "Mai", "Juni", "Juli", "Aug", "Sep", "Okt", "Nov", "Dez"};
  snprintf(b, sizeof(b), "%s %d. %s", WDAY_SHORT[tm.tm_wday], tm.tm_mday, MON[tm.tm_mon]);
  d->setFont(u8g2_font_helvR08_tf);
  d->drawUTF8(ckOX + (128 - d->getUTF8Width(b)) / 2, ckOY + 9, b);
  int w = (int)((tm.tm_sec * 1000 + tv.tv_usec / 1000) * 126L / 60000);   // Sekundenbalken
  d->drawHLine(ckOX + 1, ckOY + 59, w);
  d->drawHLine(ckOX + 1, ckOY + 60, w);
  for (int k = 0; k <= 6; k++) d->drawPixel(ckOX + 1 + k * 21, ckOY + 62);
  if (ckPhase == 2) {
    static const Note FX[] = {{200, 12}, {0, 60}, {160, 12}};
    ckSound(1, FX, 3);
  }
}

// ---------------------------------------------------------------- Tischtennis
float    pgBX = 62, pgBY = 30, pgVX = 1.6f, pgVY = 0.7f, pgLY = 26, pgRY = 26;
bool     pgBall = true, pgOut = false;
int8_t   pgLose = -1;                       // 0 links verpasst, 1 rechts verpasst
uint32_t pgServeAt = 0;
const int PG_PH = 12;
const int PG_DX[4] = {27, 45, 68, 86};

void pgServe(int8_t toward, float speed) {
  pgBX = 62; pgBY = 18 + random(26);
  pgVX = (toward == 0 ? -1 : 1) * speed;
  pgVY = random(2) ? 0.7f : -0.7f;
  pgBall = true; pgServeAt = 0;
}

// Ball so schnell machen, dass er genau nach 'ms' auf der Seite 'lose' ins Aus geht
void pgPlanMiss(int8_t lose, int32_t ms) {
  pgLose = lose; pgOut = false;
  float steps = max<int32_t>(ms, 300) / 30.0f;
  if (!pgBall) { pgServe(lose, 2); }
  float edge = lose == 0 ? -7 : 135, other = lose == 0 ? 122 : 3;
  bool toward = (lose == 0) == (pgVX < 0);
  float dist = toward ? fabsf(edge - pgBX) : fabsf(other - pgBX) + fabsf(other - edge);
  float sp = constrain(dist / steps, 1.0f, 6.0f);
  pgVX = (pgVX < 0 ? -1 : 1) * sp;
}

void pgStep() {
  if (!pgBall) {
    if (pgServeAt && (int32_t)(millis() - pgServeAt) >= 0 && ckPhase == 0) pgServe(random(2), 1.6f);
  } else {
    pgBX += pgVX; pgBY += pgVY;
    if (pgBY < 0)  { pgBY = -pgBY; pgVY = -pgVY; }
    if (pgBY > 61) { pgBY = 122 - pgBY; pgVY = -pgVY; }
    if (pgVX < 0 && pgLose != 0 && pgBX <= 3 && pgBX > -1 && pgBY + 3 >= pgLY && pgBY <= pgLY + PG_PH) {
      pgBX = 3; pgVX = -pgVX; pgVY = constrain((pgBY + 1.5f - (pgLY + 6)) * 0.18f + (random(5) - 2) * 0.1f, -1.5f, 1.5f);
      if (fabsf(pgVY) < 0.3f) pgVY = pgVY < 0 ? -0.4f : 0.4f;
    }
    if (pgVX > 0 && pgLose != 1 && pgBX + 3 >= 125 && pgBX < 126 && pgBY + 3 >= pgRY && pgBY <= pgRY + PG_PH) {
      pgBX = 122; pgVX = -pgVX; pgVY = constrain((pgBY + 1.5f - (pgRY + 6)) * 0.18f + (random(5) - 2) * 0.1f, -1.5f, 1.5f);
      if (fabsf(pgVY) < 0.3f) pgVY = pgVY < 0 ? -0.4f : 0.4f;
    }
    if (pgBX < -6 || pgBX > 134) {                             // Ball im Aus
      pgBall = false;
      if (pgLose >= 0) pgOut = true; else pgServeAt = millis() + 700;
    }
  }
  for (int side = 0; side < 2; side++) {                       // Schläger folgen dem Ball
    float& py = side == 0 ? pgLY : pgRY;
    float target = 26;
    if (pgBall && ((side == 0) == (pgVX < 0))) target = pgBY - 4.5f;
    if (pgLose == side) target = pgBY > 32 ? 0 : 52;           // absichtlich daneben
    float dy = target - py;
    py += constrain(dy, -2.0f, 2.0f);
    py = constrain(py, 0.0f, 52.0f);
  }
}

void pgDraw(uint32_t now) {
  for (int y = 0; y < 64; y += 4) d->drawVLine(ckOX + 63, ckOY + y, 2);   // Netz
  for (int i = 0; i < 4; i++) {
    ckBits(ckShown[i], PG_DX[i], 3, 3, 3, 0);
  }
  d->drawBox(ckOX + 1, ckOY + (int)pgLY, 2, PG_PH);
  d->drawBox(ckOX + 125, ckOY + (int)pgRY, 2, PG_PH);
  if (pgBall) d->drawBox(ckOX + (int)pgBX, ckOY + (int)pgBY, 3, 3);
  if (ckPhase == 2) {
    static const Note FX[] = {{523, 60}, {392, 60}, {262, 120}};
    ckSound(1, FX, 3);
  }
}

// ---------------------------------------------------------------- Baustelle
#include "bauuhr.h"
static_assert(CS_BUILD == 8 && CS_COUNT == 9, "Zeiten in CK_OUT/CK_IN und BU_OUT/BU_IN prüfen");

// ---------------------------------------------------------------- Ablaufsteuerung
void ckStyleReset(uint8_t st) {
  ckPhase = 0; ckFx = 0;
  switch (st) {
    case CS_BLOCKS: blMakeFloor((uint32_t)(time(nullptr) / 60)); break;
    case CS_SNAKE:  snS = random(256); snApple = snS + 80; snLen = 6; break;
    case CS_SPACE:  spInit(); break;
    case CS_CAT:    catX = 30 + random(70); catMode = 1; catUntil = millis() + 1500; break;
    case CS_PONG:   pgLose = -1; pgOut = false; pgServe(random(2), 1.6f); break;
  }
}

void ckStart(uint8_t st, const int8_t tgt[4], int32_t msLeft, uint32_t now) {
  for (int i = 0; i < 4; i++) { ckTarget[i] = tgt[i]; ckChg[i] = tgt[i] != ckShown[i]; }
  ckPhase = 1; ckT0 = millis(); ckFx = 0;
  int last = -1, cnt = 0; float sx = 0;
  for (int i = 0; i < 4; i++) if (ckChg[i]) { last = i; sx += PC_DX[i] + 11; cnt++; }
  if (st == CS_SPACE) { spX0 = spIdleX(now); spTX = cnt ? sx / cnt : 64; }
  if (st == CS_CAT && last >= 0) {
    catX0 = catX;
    float tx = PC_DX[last] + 11;
    catHitDir = tx >= catX ? 1 : -1;
    catSX = tx - catHitDir * 9;
  }
  if (st == CS_PONG) pgPlanMiss((ckChg[0] || ckChg[1]) ? 1 : 0, msLeft);
}

void ckUpdate(uint8_t st, uint32_t now) {
  struct timeval tv; gettimeofday(&tv, nullptr);
  struct tm tm; localtime_r(&tv.tv_sec, &tm);
  int8_t nowD[4], nxt[4];
  pcDigitsAt(tv.tv_sec, nowD);
  pcDigitsAt(tv.tv_sec - tm.tm_sec + 60, nxt);
  int32_t msToNext = (59 - tm.tm_sec) * 1000 + (999 - tv.tv_usec / 1000);
  if (ckActive != st || since(ckLastDraw) > 2000 || ckShown[0] < 0) {
    memcpy(ckShown, nowD, 4); ckActive = st; ckStyleReset(st);
    ckLastStep = millis();
  }
  ckLastDraw = millis();
  if (ckPhase == 0) {
    if (pcDiff(nowD, ckShown)) ckStart(st, nowD, 1500, now);                   // Zeitsprung / Vorführung
    else if (CK_OUT[st] && pcDiff(nxt, ckShown) && msToNext <= CK_OUT[st]) ckStart(st, nxt, msToNext, now);
  }
  uint32_t el = since(ckT0);
  if (ckPhase == 1) {
    bool outDone = (st == CS_PONG) ? pgOut : el >= CK_OUT[st];
    if ((outDone && !pcDiff(nowD, ckTarget)) || el > CK_OUT[st] + 8000UL) {
      memcpy(ckOld, ckShown, 4); memcpy(ckShown, ckTarget, 4);
      ckPhase = 2; ckT0 = millis();
      if (st == CS_CAT) { catMode = 1; catUntil = millis() + 2500; catDir = catHitDir; }
      if (st == CS_PONG) { pgLose = -1; pgBall = false; pgServeAt = millis() + CK_IN[CS_PONG]; }
    }
  } else if (ckPhase == 2 && el >= CK_IN[st]) ckPhase = 0;
  // Figuren bewegen (30-ms-Schritte)
  uint8_t steps = 0;
  while (since(ckLastStep) >= 30 && steps++ < 4) {
    ckLastStep += 30;
    if (st == CS_SNAKE) snStep();
    else if (st == CS_CAT && ckPhase == 0) catStep();
    else if (st == CS_PONG) pgStep();
  }
  if (steps >= 4) ckLastStep = millis();
}

uint8_t clockStyleNow() {
  if (ckPreview >= 0 && ckPreview < CS_COUNT && ckPreview != CS_AUTO) return ckPreview;
  if (cfg.clockStyle < CS_COUNT && cfg.clockStyle != CS_AUTO) return cfg.clockStyle;
  if (timeValid()) {                                          // Wechselnd: jede Stunde ein anderes Design
    time_t t = time(nullptr); struct tm tm; localtime_r(&t, &tm);
    uint8_t want = (uint8_t)((tm.tm_yday * 24 + tm.tm_hour) % (CS_COUNT - 1));
    if (want >= CS_AUTO) want++;                              // "Wechselnd" selbst ist kein Design
    bool visible = since(ckLastDraw) < 2000 || since(pcLastDraw) < 2000;
    bool busy = visible && ((ckAuto == CS_PAC) ? (pacState == PAC_EAT || pcPop < 7) : ckPhase != 0);
    if (want != ckAuto && !busy) ckAuto = want;
  }
  return ckAuto;
}

// Einstieg für Uhr-Bildschirm, Info-Folie und Nacht-Uhr
void drawClock(uint32_t now, int ox, int oy) {
  uint8_t st = clockStyleNow();
  if (st == CS_PAC || !timeValid()) { ckActive = CS_PAC; drawPacClock(now, ox, oy); return; }
  ckOX = ox; ckOY = oy;
  ckUpdate(st, now);
  switch (st) {
    case CS_BLOCKS: blDraw(now); break;
    case CS_SNAKE:  snDraw(now); break;
    case CS_SPACE:  spDraw(now); break;
    case CS_CAT:    catDrawAll(now); break;
    case CS_FLIP:   flDraw(now); break;
    case CS_PONG:   pgDraw(now); break;
    case CS_BUILD:  buDraw(now); break;
  }
  ckOX = ckOY = 0;
}

// Vorführung: Ziffern-Wechsel sofort zeigen
void clockDemo() {
  uint8_t st = clockStyleNow();
  if (st == CS_PAC) { pcDemo(); return; }
  if (ckActive != st || ckShown[0] < 0) {
    int8_t cur[4]; pcCurrent(cur); memcpy(ckShown, cur, 4);
    ckActive = st; ckStyleReset(st); ckLastStep = millis();
  }
  for (int i = 0; i < 4; i++) ckShown[i] = (ckShown[i] + 3) % 10;
  ckPhase = 0;
  ckLastDraw = millis();
}

// =====================================================================
//  Info-Folien
// =====================================================================
void buildSlides() {
  slideCount = 0;
  if (cfg.slWeather) slides[slideCount++] = S_WEATHER;
  if (cfg.slForecast) slides[slideCount++] = S_FORECAST;
  if (cfg.slFuel && cfg.fuelKey.length()) slides[slideCount++] = S_FUEL;
  if (cfg.slClock)   slides[slideCount++] = S_CLOCK;
  if (cfg.slEvents)  slides[slideCount++] = S_EVENTS;
  if (cfg.spOn && cfg.slSpruch) slides[slideCount++] = S_SPRUCH;
  if (cfg.slWifi)    slides[slideCount++] = S_WIFI;
  if (cfg.slIp)      slides[slideCount++] = S_IP;
  if (cfg.slFw || slideCount == 0) slides[slideCount++] = S_FW;
}

void enterInfo() {
  if (!*infoSource) infoSource = "API/Seriell";
  plog("[Info] geöffnet durch %s\n", infoSource);
  infoSource = "";
  infoOpenedAt = millis();
  buildSlides();
  slideIdx = 0;
  mode = M_INFO;
  quietScreen = false;
  touchActivity();
}

void slideHeader(const char* title) {
  d->setFont(u8g2_font_helvB08_tf);
  d->drawUTF8(0, 8, title);
  if (timeValid()) {
    char b[8]; time_t t = time(nullptr); struct tm tm; localtime_r(&t, &tm);
    strftime(b, sizeof(b), "%H:%M", &tm);
    d->setFont(u8g2_font_helvR08_tf);
    int tw = d->getStrWidth(b);
    d->setDrawColor(0); d->drawBox(128 - tw - 4, 0, tw + 4, 10); d->setDrawColor(1);   // lange Titel vor der Uhrzeit abschneiden
    d->drawStr(128 - tw, 8, b);
  }
  d->drawHLine(0, 11, 128);
  int x0 = 64 - (slideCount - 1) * 4;
  for (int i = 0; i < slideCount; i++) {
    if (i == slideIdx) d->drawDisc(x0 + i * 8, 62, 1);
    else d->drawPixel(x0 + i * 8, 62);
  }
}

// Kleines Wettersymbol, 20 x 15 px, für die Vorhersage
void drawWxSmall(int c, int x, int y) {
  auto cloud = [&](int cy) {
    d->setDrawColor(0); d->drawDisc(x + 6, cy + 5, 4); d->drawDisc(x + 11, cy + 4, 5); d->drawDisc(x + 15, cy + 6, 3);
    d->setDrawColor(1); d->drawDisc(x + 6, cy + 5, 3); d->drawDisc(x + 11, cy + 4, 4); d->drawDisc(x + 15, cy + 6, 2);
    d->drawBox(x + 6, cy + 5, 10, 4);
  };
  auto sun = [&](int sx, int sy, int r) {
    d->drawDisc(sx, sy, r);
    for (int i = 0; i < 8; i++) {
      float a = i * PI / 4;
      d->drawPixel(sx + lroundf(cosf(a) * (r + 2)), sy + lroundf(sinf(a) * (r + 2)));
      d->drawPixel(sx + lroundf(cosf(a) * (r + 3)), sy + lroundf(sinf(a) * (r + 3)));
    }
  };
  if (c < 0) { d->drawHLine(x + 7, y + 7, 6); return; }
  if (c == 0) { sun(x + 10, y + 7, 4); return; }
  if (c <= 2) { sun(x + 6, y + 5, 2); cloud(y + 5); return; }
  if (c == 45 || c == 48) { for (int i = 0; i < 4; i++) d->drawHLine(x + 2 + (i % 2) * 3, y + 2 + i * 3, 13); return; }
  if (c == 3) { cloud(y + 3); return; }
  cloud(y);
  if ((c >= 71 && c <= 77) || c == 85 || c == 86)
    for (int i = 0; i < 6; i++) d->drawPixel(x + 5 + i * 2, y + 11 + (i % 2) * 2);
  else if (c >= 95) {
    d->drawLine(x + 11, y + 10, x + 8, y + 12); d->drawLine(x + 8, y + 12, x + 12, y + 12); d->drawLine(x + 12, y + 12, x + 9, y + 15);
  } else
    for (int i = 0; i < 3; i++) d->drawLine(x + 6 + i * 4, y + 11, x + 5 + i * 4, y + 13);
}

// Vorhersage: 4 Tage nebeneinander mit Symbol, Höchst-/Tiefstwert und Regenwahrscheinlichkeit
void drawForecastSlide() {
  FcDay f[4]; int n = fcGet(f, 4);
  if (!n) {
    d->setFont(u8g2_font_helvR10_tf);
    drawCentered(wifiOk() ? "Lade Vorhersage..." : "Kein WLAN", 40);
    return;
  }
  char b[16];
  for (int i = 0; i < n; i++) {
    int x = i * 32, cx = x + 16;
    if (i) for (int y = 15; y < 58; y += 3) d->drawPixel(x, y);
    d->setFont(u8g2_font_helvR08_tf);
    const char* nm = fcDayName(f[i].day);
    d->drawStr(cx - d->getStrWidth(nm) / 2, 21, nm);
    drawWxSmall(f[i].code, cx - 10, 24);
    snprintf(b, sizeof(b), "%d/%d", f[i].hi, f[i].lo);
    if (d->getStrWidth(b) > 30) d->setFont(u8g2_font_5x7_tf);
    if (d->getStrWidth(b) > 30) d->setFont(u8g2_font_4x6_tf);
    d->drawStr(cx - d->getStrWidth(b) / 2, 49, b);
    if (f[i].rain >= 0) {
      d->setFont(u8g2_font_5x7_tf);
      snprintf(b, sizeof(b), "%d%%", f[i].rain);
      d->drawStr(cx - d->getStrWidth(b) / 2, 58, b);
    }
  }
}
// ---- Ende Vorhersage-Anzeige ----

// Direkt zur Vorhersage springen, auch wenn die Folie abgeschaltet ist
void showForecast() {
  infoSource = "Vorhersage";
  enterInfo();
  for (slideIdx = 0; slideIdx < slideCount; slideIdx++) if (slides[slideIdx] == S_FORECAST) return;
  slides[slideCount++] = S_FORECAST;                      // slideIdx zeigt schon darauf
}

void drawInfo(uint32_t now) {
  char b[48];
  switch (slides[slideIdx]) {
    case S_WEATHER: {
      String t = "Wetter · " + cfg.city;
      slideHeader(t.c_str());
      if (!wxValid) {
        d->setFont(u8g2_font_helvR10_tf);
        drawCentered(wifiOk() ? "Lade Wetter..." : "Kein WLAN", 40);
        break;
      }
      drawWxIcon(wxCode, 2, 15);
      d->setFont(u8g2_font_logisoso24_tf);
      snprintf(b, sizeof(b), "%.0f°", (float)wxTemp);
      d->drawUTF8(50, 42, b);
      d->setFont(u8g2_font_helvR08_tf);
      d->drawUTF8(50, 55, wxText(wxCode));
      snprintf(b, sizeof(b), "%d%%", (int)wxHum);
      d->drawStr(128 - d->getStrWidth(b), 55, b);
      break;
    }
    case S_CLOCK:
      drawClock(now, 0, 0);
      break;
    case S_EVENTS:
      slideHeader("Wecker & Termine");
      drawPlanSlide();
      break;
    case S_FORECAST: {
      String t = "Vorhersage · " + cfg.city;
      slideHeader(t.c_str());
      drawForecastSlide();
      break;
    }
    case S_FUEL:
      drawFuelSlide();
      break;
    case S_SPRUCH:
      slideHeader("Spruch des Tages");
      drawSpruchSlide();
      break;
    case S_WIFI: {
      slideHeader("WLAN");
      d->setFont(u8g2_font_helvB10_tf);
      if (!wifiOk()) { drawCentered("Nicht verbunden", 34); d->setFont(u8g2_font_helvR08_tf); drawCentered("5 s halten = Setup", 50); break; }
      drawCentered(WiFi.SSID().c_str(), 30);
      int rssi = WiFi.RSSI();
      int lv = rssi > -55 ? 4 : rssi > -67 ? 3 : rssi > -78 ? 2 : 1;
      for (int i = 0; i < 4; i++) {
        int bh = 4 + i * 3;
        if (i < lv) d->drawBox(44 + i * 6, 54 - bh, 4, bh); else d->drawFrame(44 + i * 6, 54 - bh, 4, bh);
      }
      d->setFont(u8g2_font_helvR08_tf);
      snprintf(b, sizeof(b), "%d dBm", rssi);
      d->drawStr(72, 54, b);
      break;
    }
    case S_IP: {
      slideHeader("Adresse");
      d->setFont(u8g2_font_helvB10_tf);
      String ip = wifiOk() ? WiFi.localIP().toString() : String("-");
      drawCentered(ip.c_str(), 32);
      d->setFont(u8g2_font_helvR08_tf);
      String h = cfg.host + ".local";
      drawCentered(h.c_str(), 48);
      break;
    }
    case S_FW: {
      slideHeader("Firmware");
      d->setFont(u8g2_font_helvB10_tf);
      drawCentered(DEVICE_NAME " v" FW_VERSION, 28);
      d->setFont(u8g2_font_helvR08_tf);
      uint32_t s = millis() / 1000;
      snprintf(b, sizeof(b), "Laufzeit %luh %02lum", (unsigned long)(s / 3600), (unsigned long)(s / 60 % 60));
      drawCentered(b, 42);
      snprintf(b, sizeof(b), "%s · %u kB frei", cfg.oled ? "SH1106" : "SSD1306", (unsigned)(ESP.getFreeHeap() / 1024));
      drawCentered(b, 54);
      break;
    }
  }
}

// =====================================================================
//  Lauftext & stehender Text
// =====================================================================
// Schrift mit Umlauten, ß, €, °, µ, §, ² (Latin-1 + Latin Extended)
#define MQ_FONT u8g2_font_helvB18_te

float mqPxPerSec(uint8_t s) { return 20.0f + constrain(s, 1, 10) * 22.0f; }   // 1 = 42 px/s ... 10 = 240 px/s

void startMarquee(const String& text, bool loop) {
  mqText = normalizeText(text);
  if (mqText.length() > 200) mqText = mqText.substring(0, 200);
  mqLoop = loop;
  mqReturn = -1;
  d->setFont(MQ_FONT);
  mqW = d->getUTF8Width(mqText.c_str());
  mqPos = 128;
  mqLast = millis();
  mode = M_MARQUEE;
  quietScreen = false;
  touchActivity();
}

void marqueeLoop() {
  uint32_t dt = since(mqLast);
  if (dt < 10) return;
  mqLast += dt;
  if (dt > 100) dt = 100;
  mqPos -= mqPxPerSec(cfg.mqSpeed) * dt / 1000.0f;
  if (mqPos < -mqW) {
    if (mqLoop) mqPos = 128;
    else mqEnd(true);
  }
}

void drawMarquee() {
  d->setFont(MQ_FONT);
  d->drawUTF8((int)mqPos, 41, mqText.c_str());
}

const uint8_t* const TXT_FONTS[] = {u8g2_font_helvB18_te, u8g2_font_helvB14_te, u8g2_font_helvB12_te, u8g2_font_helvB10_te, u8g2_font_helvB08_te};
const uint8_t TXT_LH[] = {22, 17, 15, 13, 10};

uint8_t utf8Len(uint8_t c) { return c < 0x80 ? 1 : c >= 0xF0 ? 4 : c >= 0xE0 ? 3 : c >= 0xC0 ? 2 : 1; }

bool wrapInto(const String& s, uint8_t fi, uint8_t& count) {
  d->setFont(TXT_FONTS[fi]);
  uint8_t maxLines = min<uint8_t>(64 / TXT_LH[fi], TXT_MAX_LINES);
  const int W = 126;
  count = 0;
  String line;
  size_t i = 0;
  while (i <= s.length()) {
    int sp = s.indexOf(' ', i);
    if (sp < 0) sp = s.length();
    String word = s.substring(i, sp);
    i = sp + 1;
    if (!word.length()) { if ((size_t)sp >= s.length()) break; continue; }
    String cand = line.length() ? line + " " + word : word;
    if (d->getUTF8Width(cand.c_str()) <= W) { line = cand; }
    else {
      if (line.length()) { if (count >= maxLines) return false; txtBuf[count++] = line; line = ""; }
      while (d->getUTF8Width(word.c_str()) > W) {         // zu langes Wort zeichenweise trennen
        size_t cut = 0, k = 0;
        while (k < word.length()) {
          size_t nk = k + utf8Len(word[k]);
          if (d->getUTF8Width(word.substring(0, nk).c_str()) > W) break;
          k = nk; cut = k;
        }
        if (cut == 0) cut = utf8Len(word[0]);
        if (count >= maxLines) return false;
        txtBuf[count++] = word.substring(0, cut);
        word = word.substring(cut);
      }
      line = word;
    }
    if ((size_t)sp >= s.length()) break;
  }
  if (line.length()) { if (count >= maxLines) return false; txtBuf[count++] = line; }
  return true;
}

void showText(const String& text, uint32_t ms) {
  String s = normalizeText(text);
  s.trim();
  if (s.length() > 200) s = s.substring(0, 200);
  uint8_t cnt = 0;
  bool ok = false;
  for (uint8_t f = 0; f < 5 && !ok; f++) { ok = wrapInto(s, f, cnt); txtFont = f; }
  if (!ok) { startMarquee(s, false); return; }   // zu lang -> als Lauftext
  txtCount = cnt;
  txtUntil = ms ? millis() + ms : 0;
  mode = M_TEXT;
  quietScreen = false;
  touchActivity();
}

void drawText() {
  d->setFont(TXT_FONTS[txtFont]);
  int lh = TXT_LH[txtFont];
  int asc = d->getAscent();
  int total = txtCount * lh;
  int y = (64 - total) / 2 + asc + (lh - asc) / 2 - 1;
  for (uint8_t i = 0; i < txtCount; i++, y += lh) drawCentered(txtBuf[i].c_str(), y);
}

void notify(const String& text) {
  playNotes(SND_NOTIFY, 3);
  vibrate(250);
  startMarquee(text, false);
}

// =====================================================================
//  Schlafmodus, Uhr, Display aus
// =====================================================================
void enterSleep() {
  mode = M_SLEEP;
  emo = E_NEUTRAL; emoUntil = 0;
  clearParticles();
}

void wakeUp() {
  if (mode != M_SLEEP && mode != M_CLOCK && mode != M_OFF) return;
  playNotes(SND_WAKE, 3);
  setEmotion(E_CUTE, 2500);
}

void showClock() {           // Uhr bildschirmfüllend (bleibt bis Doppeltipp)
  mode = M_CLOCK;
  quietScreen = false;
  touchActivity();
}

void enterQuietScreen() {
  if (cfg.quietDisp == 0) return;
  if (cfg.quietDisp == 1) enterSleep();
  else if (cfg.quietDisp == 2) mode = M_CLOCK;
  else mode = M_OFF;
  quietScreen = true;
}

void setQuiet(int8_t v) {   // -1 = Zeitplan, 0 = aus, 1 = an
  quietOverride = v;
  updateQuiet();
  if (quietNow && mode == M_FACE) enterQuietScreen();
}

void drawClockScreen(uint32_t now) {
  int ox = 0, oy = 0;
  if (quietScreen && timeValid()) {        // nachts minimal wandern lassen (gegen Einbrennen)
    time_t t = time(nullptr); struct tm tm; localtime_r(&t, &tm);
    ox = (tm.tm_min % 3) - 1;
  }
  drawClock(now, ox, oy);
}


// =====================================================================
//  Wecker & Termine
// =====================================================================
const char* const REP_NAMES[5] = {"einmalig", "täglich", "wöchentlich", "monatlich", "jährlich"};

// Tage seit 1970-01-01 (proleptischer gregorianischer Kalender, ohne Zeitzone)
int32_t daysFromCivil(int y, int m, int dd) {
  y -= m <= 2;
  int era = (y >= 0 ? y : y - 399) / 400;
  unsigned yoe = (unsigned)(y - era * 400);
  unsigned doy = (153 * (unsigned)(m > 2 ? m - 3 : m + 9) + 2) / 5 + dd - 1;
  unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + (int32_t)doe - 719468;
}

time_t mkLocal(int y, int mo, int dd, int h, int mi) {   // Ortszeit -> time_t (normalisiert Überläufe)
  struct tm tm = {};
  tm.tm_year = y - 1900; tm.tm_mon = mo - 1; tm.tm_mday = dd;
  tm.tm_hour = h; tm.tm_min = mi; tm.tm_sec = 0; tm.tm_isdst = -1;
  return mktime(&tm);
}

void copyLabel(char* dst, size_t cap, const String& in) {   // UTF-8-sicher kürzen
  String s = normalizeText(in);
  s.trim();
  size_t n = 0;
  while (n < s.length()) {
    size_t k = n + utf8Len(s[n]);
    if (k > cap - 1) break;
    n = k;
  }
  memcpy(dst, s.c_str(), n);
  dst[n] = 0;
}

bool eventOnDate(const EventEntry& e, int y, int mo, int dd) {
  int32_t dn = daysFromCivil(y, mo, dd), ds = daysFromCivil(e.y, e.mo, e.day);
  if (dn < ds) return false;
  switch (e.rep) {
    case 0: return dn == ds;
    case 1: return true;
    case 2: return (dn - ds) % 7 == 0;
    case 3: return dd == e.day;
    case 4: return mo == e.mo && dd == e.day;
  }
  return false;
}

// Liegt zur (lokalen) Zeit t ein Termin an? (Minutengenau)
bool eventAt(const EventEntry& e, time_t t) {
  struct tm lt; localtime_r(&t, &lt);
  return lt.tm_hour == e.h && lt.tm_min == e.mi && eventOnDate(e, lt.tm_year + 1900, lt.tm_mon + 1, lt.tm_mday);
}

bool alarmAt(const AlarmEntry& a, const struct tm& lt) {
  if (!a.en || lt.tm_hour != a.h || lt.tm_min != a.m) return false;
  return a.days == 0 || ((a.days >> ((lt.tm_wday + 6) % 7)) & 1);
}

// Nächstes Klingeln eines Weckers nach 'now' (0 = keins)
time_t nextAlarmTime(const AlarmEntry& a, time_t now) {
  if (!a.en) return 0;
  struct tm lt; localtime_r(&now, &lt);
  for (int off = 0; off <= 7; off++) {
    time_t t = mkLocal(lt.tm_year + 1900, lt.tm_mon + 1, lt.tm_mday + off, a.h, a.m);
    if (t <= now) continue;
    struct tm ct; localtime_r(&t, &ct);
    if (alarmAt(a, ct)) return t;
  }
  return 0;
}

// Nächster Termin (Termin-Zeitpunkt, nicht Erinnerung) nach 'now' (0 = keiner mehr)
time_t nextEventTime(const EventEntry& e, time_t now) {
  if (!e.en) return 0;
  struct tm lt; localtime_r(&now, &lt);
  int ty = lt.tm_year + 1900, tmo = lt.tm_mon + 1, td = lt.tm_mday;
  bool startLater = daysFromCivil(e.y, e.mo, e.day) > daysFromCivil(ty, tmo, td);
  int by = startLater ? e.y : ty, bmo = startLater ? e.mo : tmo, bd = startLater ? e.day : td;
  auto ok = [&](time_t t) {
    if (t <= now) return false;
    struct tm ct; localtime_r(&t, &ct);
    return ct.tm_hour == e.h && ct.tm_min == e.mi && eventOnDate(e, ct.tm_year + 1900, ct.tm_mon + 1, ct.tm_mday);
  };
  time_t t;
  switch (e.rep) {
    case 0: t = mkLocal(e.y, e.mo, e.day, e.h, e.mi); return ok(t) ? t : 0;
    case 1: case 2:
      for (int off = 0; off <= 8; off++) { t = mkLocal(by, bmo, bd + off, e.h, e.mi); if (ok(t)) return t; }
      return 0;
    case 3:
      for (int k = 0; k <= 24; k++) { t = mkLocal(by, bmo + k, e.day, e.h, e.mi); if (ok(t)) return t; }
      return 0;
    case 4:
      for (int k = 0; k <= 8; k++) { t = mkLocal(by + k, e.mo, e.day, e.h, e.mi); if (ok(t)) return t; }
      return 0;
  }
  return 0;
}

// "heute 07:30", "morgen 07:30", "Mo 07:30" (innerhalb einer Woche), sonst "Mo 12.03. 07:30"
String whenText(time_t t, time_t now) {
  if (!t) return "";
  struct tm a, b; localtime_r(&t, &a); localtime_r(&now, &b);
  int32_t dd = daysFromCivil(a.tm_year + 1900, a.tm_mon + 1, a.tm_mday) - daysFromCivil(b.tm_year + 1900, b.tm_mon + 1, b.tm_mday);
  char s[32];
  if (dd == 0)      snprintf(s, sizeof(s), "heute %02d:%02d", a.tm_hour, a.tm_min);
  else if (dd == 1) snprintf(s, sizeof(s), "morgen %02d:%02d", a.tm_hour, a.tm_min);
  else if (dd < 7)  snprintf(s, sizeof(s), "%s %02d:%02d", WDAY_SHORT[a.tm_wday], a.tm_hour, a.tm_min);
  else if (a.tm_year == b.tm_year) snprintf(s, sizeof(s), "%s %02d.%02d. %02d:%02d", WDAY_SHORT[a.tm_wday], a.tm_mday, a.tm_mon + 1, a.tm_hour, a.tm_min);
  else snprintf(s, sizeof(s), "%02d.%02d.%04d %02d:%02d", a.tm_mday, a.tm_mon + 1, a.tm_year + 1900, a.tm_hour, a.tm_min);
  return s;
}

// ---- Speichern ----
void sanitizeAlarm(AlarmEntry& a) {
  a.en = a.en ? 1 : 0; a.h %= 24; a.m %= 60; a.days &= 0x7F;
  if (a.emo >= E_COUNT) a.emo = E_CUTE;
  if (a.snd >= MELODY_COUNT) a.snd = 3;
  a.vibe = a.vibe ? 1 : 0;
  if (a.snooze > 30) a.snooze = 30;
  a.label[sizeof(a.label) - 1] = 0;
}

void sanitizeEvent(EventEntry& e) {
  e.en = e.en ? 1 : 0;
  if (e.y < 1900 || e.y > 2099) e.y = 2026;
  e.mo = constrain(e.mo, 1, 12); e.day = constrain(e.day, 1, 31);
  e.h %= 24; e.mi %= 60;
  if (e.rep > 4) e.rep = 0;
  if (e.emo >= E_COUNT) e.emo = E_STAR;
  if (e.snd >= MELODY_COUNT) e.snd = 2;
  e.vibe = e.vibe ? 1 : 0;
  e.label[sizeof(e.label) - 1] = 0;
}

void loadPlans() {
  prefs.begin("teddybuddy", false);
  alarmCount = eventCount = 0;
  if (prefs.getUChar("plVer", 0) == 1) {
    size_t n = prefs.getBytesLength("alarms");
    if (n && n % sizeof(AlarmEntry) == 0 && n <= MAX_ALARMS * sizeof(AlarmEntry)) {
      prefs.getBytes("alarms", alarms, n);
      alarmCount = n / sizeof(AlarmEntry);
    }
    n = prefs.getBytesLength("events");
    if (n && n % sizeof(EventEntry) == 0 && n <= MAX_EVENTS * sizeof(EventEntry)) {
      prefs.getBytes("events", events, n);
      eventCount = n / sizeof(EventEntry);
    }
  }
  prefs.end();
  for (uint8_t i = 0; i < alarmCount; i++) sanitizeAlarm(alarms[i]);
  for (uint8_t i = 0; i < eventCount; i++) sanitizeEvent(events[i]);
  planDirty = true;
}

void savePlans() {
  prefs.begin("teddybuddy", false);
  prefs.putUChar("plVer", 1);
  if (alarmCount) prefs.putBytes("alarms", alarms, alarmCount * sizeof(AlarmEntry)); else prefs.remove("alarms");
  if (eventCount) prefs.putBytes("events", events, eventCount * sizeof(EventEntry)); else prefs.remove("events");
  prefs.end();
  planDirty = true;
}

// ---- Klingeln ----
bool ringing() { return ringKind != 0; }

void prepareRingText() {
  ringLineCnt = 0;
  String s = ringLabel.length() ? ringLabel : String(ringKind == 1 ? "Wecker" : "Termin");
  static const uint8_t TRY[3] = {2, 3, 4};              // helvB12, helvB10, helvB08
  static const uint8_t MAXL[3] = {2, 2, 3};
  for (uint8_t k = 0; k < 3; k++) {
    uint8_t cnt = 0;
    if (wrapInto(s, TRY[k], cnt) && cnt <= MAXL[k]) {
      ringFont = TRY[k]; ringLineCnt = cnt;
      for (uint8_t i = 0; i < cnt; i++) ringLines[i] = txtBuf[i];
      txtCount = 0;
      return;
    }
  }
  ringFont = 4; ringLineCnt = 1; ringLines[0] = s.substring(0, 20); txtCount = 0;
}

// kind 1 = Wecker, 2 = Termin
void startRing(uint8_t kind, int8_t idx, bool test) {
  if (mode == M_UPDATE) return;
  if (kind == 1 && !(idx >= 0 && (idx < alarmCount || (test && idx == TEST_ALARM)))) return;
  if (kind == 2 && !(idx >= 0 && (idx < eventCount || (test && idx == TEST_EVENT)))) return;
  if (ringKind == 1 && kind == 2) { pendingEvent = idx; return; }   // Wecker hat Vorrang
  if (!ringing()) {
    ringWasQuiet = quietScreen || mode == M_SLEEP || mode == M_OFF;
    ringReturn = (mode == M_INFO || mode == M_PORTAL || (mode == M_CLOCK && !quietScreen)) ? mode : M_FACE;
  }
  stopMelody();
  ringKind = kind; ringIdx = idx; ringTest = test;
  ringStart = millis(); ringLastVibe = 0;
  uint8_t em, snd;
  if (kind == 1) {
    const AlarmEntry& a = alarms[idx];
    em = a.emo; snd = a.snd; ringLabel = a.label;
    ringSound = true;                                   // Wecker klingelt immer (auch im Ruhemodus)
    ringVibe = a.vibe;
    ringWhen[0] = 0;
    if (snoozeIdx != idx) snoozeCount = 0;
  } else {
    const EventEntry& e = events[idx];
    em = e.emo; snd = e.snd; ringLabel = e.label;
    bool quietBlock = quietNow && !cfg.evQuiet;
    ringSound = !(quietBlock && cfg.quietMute);
    ringVibe = e.vibe && !(quietBlock && cfg.quietNoVibe);
    if (e.lead == 0) snprintf(ringWhen, sizeof(ringWhen), "jetzt · %02u:%02u", e.h, e.mi);
    else if (e.lead >= 60 && e.lead % 60 == 0) snprintf(ringWhen, sizeof(ringWhen), "in %u h · %02u:%02u", e.lead / 60, e.h, e.mi);
    else snprintf(ringWhen, sizeof(ringWhen), "in %u min · %02u:%02u", e.lead, e.h, e.mi);
  }
  mode = (kind == 1) ? M_ALARM : M_EVENT;
  quietScreen = false;
  emo = (Emotion)em; emoUntil = 0; emoStart = millis(); emoReturn = M_FACE; cycleSet = false;
  clearParticles(); nextSpawn = 0;
  prepareRingText();
  if (ringSound) playMelody(snd, kind == 1 ? -1 : 3);
  touchActivity();
  plog("[%s] %s%s\n", kind == 1 ? "Wecker" : "Termin", ringLabel.c_str(), test ? " (Test)" : "");
}

void ringSilence() {
  stopMelody();
  if (PIN_VIBRO >= 0) digitalWrite(PIN_VIBRO, LOW);
  vibeOff = 0;
  scheduleHeal(60);
}

void leaveRingScreen() {
  if (ringReturn == M_INFO || ringReturn == M_CLOCK || ringReturn == M_PORTAL) { mode = ringReturn; emo = E_NEUTRAL; }
  else if (ringWasQuiet && quietNow) { setEmotion(E_NEUTRAL, 0, false); enterQuietScreen(); }
  else setEmotion(E_NEUTRAL, 0, false);
  ringReturn = M_FACE;
}

// snooze = true: Wecker schlummern (falls eingestellt), sonst ausschalten
void stopRing(bool snooze, bool silent = false);
void stopRing(bool snooze, bool silent) {
  if (!ringing()) return;
  uint8_t kind = ringKind; int8_t idx = ringIdx; bool test = ringTest;
  ringKind = 0; ringIdx = -1;
  ringSilence();
  if (silent) { if (kind == 1) { snoozeAt = 0; snoozeIdx = -1; } return; }
  if (kind == 1) {
    const AlarmEntry& a = alarms[idx];
    if (snooze && a.snooze && !test) {
      snoozeIdx = idx; snoozeCount++;
      plog("[Wecker] schlummert %u min", a.snooze);
      snoozeAt = time(nullptr) + a.snooze * 60;
      struct tm lt; localtime_r(&snoozeAt, &lt);
      char b[24]; snprintf(b, sizeof(b), "bis %02d:%02d", lt.tm_hour, lt.tm_min);
      leaveRingScreen();
      showMsg("Schlummern...", b, ringLabel, 2500);
      if (soundOn()) playNotes(SND_UH, 3);
      planDirty = true;
    } else {
      snoozeAt = 0; snoozeIdx = -1; snoozeCount = 0;
      plog("[Wecker] aus%s", test ? " (Test)" : "");
      if (!test && a.days == 0) { alarms[idx].en = 0; savePlans(); }   // einmaliger Wecker -> aus
      leaveRingScreen();
      struct tm lt; time_t t = time(nullptr); localtime_r(&t, &lt);
      String l2;
      if (wxValid) { char b[40]; snprintf(b, sizeof(b), "%.0f° %s", (float)wxTemp, wxText(wxCode)); l2 = b; }
      else { char b[12]; snprintf(b, sizeof(b), "%02d:%02d", lt.tm_hour, lt.tm_min); l2 = b; }
      if (test) showMsg("Test beendet", "", "", 1500);
      else if (lt.tm_hour >= 4 && lt.tm_hour < 11) showMsg("Guten Morgen!", l2, ringLabel, 5000);
      else if (lt.tm_hour >= 11 && lt.tm_hour < 18) showMsg("Wecker aus", l2, ringLabel, 3000);
      else showMsg("Wecker aus", l2, ringLabel, 3000);
      if (soundOn()) playNotes(SND_WAKE, 3);
      planDirty = true;
    }
  } else {
    leaveRingScreen();
  }
  if (pendingEvent >= 0) { int8_t pe = pendingEvent; pendingEvent = -1; startRing(2, pe, false); }
}

// Einmal pro Sekunde: fällige Wecker/Termine prüfen
void planLoop() {
  static uint32_t lastCheck = 0;
  if (since(lastCheck) < 1000) return;
  lastCheck = millis();
  if (!timeValid() || mode == M_UPDATE) return;
  time_t now = time(nullptr);
  if (snoozeAt && now >= snoozeAt && !ringing()) {
    int8_t i = snoozeIdx; snoozeAt = 0;
    if (i >= 0 && i < alarmCount) startRing(1, i, false);
  }
  uint32_t key = (uint32_t)(now / 60);
  if (key == planMinKey) return;
  uint32_t from = key;
  if (planMinKey && key > planMinKey && key - planMinKey <= 5) from = planMinKey + 1;   // Zeitsprung: verpasste Minuten nachholen
  planMinKey = key;
  for (uint32_t k = from; k <= key; k++) {
    time_t mt = (time_t)k * 60;
    struct tm lt; localtime_r(&mt, &lt);
    for (uint8_t i = 0; i < alarmCount; i++)
      if (alarmAt(alarms[i], lt)) { if (snoozeIdx == i) snoozeAt = 0; startRing(1, i, false); }
    for (uint8_t i = 0; i < eventCount; i++) {
      const EventEntry& e = events[i];
      if (e.en && eventAt(e, mt + (time_t)e.lead * 60)) startRing(2, i, false);
    }
  }
  planDirty = true;
}

void ringLoop(uint32_t now) {
  if (!ringing()) return;
  if (mode != M_ALARM && mode != M_EVENT) { stopRing(false, true); return; }   // anderer Befehl hat übernommen
  uint32_t el = since(ringStart);
  if (ringKind == 1) {
    if (ringVibe && (!ringLastVibe || since(ringLastVibe) >= 2000)) { ringLastVibe = now; vibeRaw(500); }
    if (el > (ringTest ? 30000UL : cfg.alarmMax * 60000UL)) { plog("[Wecker] automatisch aus"); stopRing(false); }
  } else {
    if (ringVibe && el < 2000 && (!ringLastVibe || since(ringLastVibe) >= 700)) { ringLastVibe = now; vibeRaw(250); }
    if (el > (ringTest ? 30000UL : 180000UL)) stopRing(false);
  }
}

// ---- Anzeige beim Klingeln ----
void drawBell(int cx, int cy, float swing) {
  int sw = (int)(swing * 3);
  d->drawDisc(cx, cy - 12, 2);                                      // Aufhängung
  d->drawDisc(cx, cy - 4, 8, U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_UPPER_RIGHT);
  d->drawBox(cx - 8, cy - 4, 17, 9);
  d->drawTriangle(cx - 8, cy + 4, cx - 12, cy + 9, cx - 8, cy + 9);
  d->drawTriangle(cx + 8, cy + 4, cx + 13, cy + 9, cx + 8, cy + 9);
  d->drawBox(cx - 12, cy + 8, 26, 3);
  d->drawDisc(cx + sw, cy + 13, 2);                                 // Klöppel
  if (swing > 0.3f)  { d->drawLine(cx + 13, cy - 9, cx + 15, cy - 11); d->drawLine(cx + 14, cy - 3, cx + 17, cy - 3); }
  if (swing < -0.3f) { d->drawLine(cx - 13, cy - 9, cx - 15, cy - 11); d->drawLine(cx - 14, cy - 3, cx - 17, cy - 3); }
}

void drawCalendarIcon(int x, int y) {    // 9x9
  d->drawFrame(x, y + 1, 9, 8);
  d->drawHLine(x, y + 3, 9);
  d->drawPixel(x + 2, y); d->drawPixel(x + 6, y);
  d->drawPixel(x + 2, y + 5); d->drawPixel(x + 4, y + 5); d->drawPixel(x + 6, y + 5);
}

void drawSmallBell(int x, int y) {       // 9x9
  d->drawDisc(x + 4, y + 4, 3, U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_UPPER_RIGHT);
  d->drawBox(x + 1, y + 4, 7, 3);
  d->drawHLine(x, y + 7, 9);
  d->drawPixel(x + 4, y + 8);
  d->drawPixel(x + 4, y);
}

void drawRingCard(uint32_t now) {
  char b[24];
  struct tm lt; time_t t = time(nullptr); localtime_r(&t, &lt);
  if (ringKind == 1) {
    float swing = sinf(now / 90.0f);
    drawBell(20, 22, swing);
    d->setFont(u8g2_font_logisoso24_tf);
    if (timeValid()) snprintf(b, sizeof(b), "%02d:%02d", lt.tm_hour, lt.tm_min);
    else snprintf(b, sizeof(b), "%02u:%02u", alarms[ringIdx].h, alarms[ringIdx].m);
    d->drawStr(48, 34, b);
    String l = ringLabel.length() ? ringLabel : String("Wecker");
    d->setFont(u8g2_font_helvB10_tf);
    if (d->getUTF8Width(l.c_str()) > 126) d->setFont(u8g2_font_helvB08_tf);
    while (l.length() > 1 && d->getUTF8Width(l.c_str()) > 126) {
      size_t cut = l.length() - 1;
      while (cut > 0 && ((uint8_t)l[cut] & 0xC0) == 0x80) cut--;
      l = l.substring(0, cut);
    }
    drawCentered(l.c_str(), 50);
    d->setFont(u8g2_font_5x7_tf);
    bool sn = alarms[ringIdx].snooze && !ringTest;
    drawCentered(ringTest ? "TEST - Tippen = Ende" : sn ? "Tippen=Schlummern 2x=Aus" : "Tippen = Aus", 63);
  } else {
    drawCalendarIcon(0, 0);
    d->setFont(u8g2_font_helvB08_tf);
    d->drawUTF8(12, 8, ringTest ? "Termin (Test)" : "Termin");
    if (timeValid()) {
      snprintf(b, sizeof(b), "%02d:%02d", lt.tm_hour, lt.tm_min);
      d->setFont(u8g2_font_helvR08_tf);
      d->drawStr(128 - d->getStrWidth(b), 8, b);
    }
    d->drawHLine(0, 11, 128);
    d->setFont(TXT_FONTS[ringFont]);
    int lh = TXT_LH[ringFont];
    int top = 13, bottom = 52;
    int asc = d->getAscent();
    int y = top + (bottom - top - ringLineCnt * lh) / 2 + asc + (lh - asc) / 2;
    for (uint8_t i = 0; i < ringLineCnt; i++, y += lh) drawCentered(ringLines[i].c_str(), y);
    d->setFont(u8g2_font_helvR08_tf);
    drawCentered(ringWhen, 62);
  }
}

void drawRing(uint32_t now) {
  uint32_t el = since(ringStart);
  bool card = (el % 4500) < 2500;                     // abwechselnd: Anzeige 2,5 s, Gesicht 2 s
  if (card) { drawRingCard(now); return; }
  Mode sv = mode; mode = M_FACE;                       // Gesicht mit der gewählten Emotion
  drawFace(now);
  mode = sv;
  if (ringKind == 1) { d->setDrawColor(0); d->drawBox(108, 0, 20, 14); d->setDrawColor(1); drawSmallBell(113, 2); }
  else { d->setDrawColor(0); d->drawBox(108, 0, 20, 14); d->setDrawColor(1); drawCalendarIcon(113, 2); }
}

// ---- Liste der nächsten Einträge (Info-Folie, Status) ----
struct PlanNext { time_t t; uint8_t kind; uint8_t idx; };
PlanNext planNext[4];
uint8_t  planNextCnt = 0;

void refreshPlanNext() {
  if (!planDirty && planCacheAt && since(planCacheAt) < 30000) return;
  planDirty = false; planCacheAt = millis();
  planNextCnt = 0;
  if (!timeValid()) return;
  time_t now = time(nullptr);
  auto add = [&](time_t t, uint8_t kind, uint8_t idx) {
    if (!t) return;
    PlanNext p = {t, kind, idx};
    int pos = planNextCnt;
    while (pos > 0 && planNext[pos - 1].t > t) pos--;
    if (pos >= 4) return;
    for (int k = min<int>(planNextCnt, 3); k > pos; k--) planNext[k] = planNext[k - 1];
    planNext[pos] = p;
    if (planNextCnt < 4) planNextCnt++;
  };
  for (uint8_t i = 0; i < alarmCount; i++) {
    time_t t = nextAlarmTime(alarms[i], now);
    if (snoozeAt && snoozeIdx == i) t = snoozeAt;
    add(t, 1, i);
  }
  for (uint8_t i = 0; i < eventCount; i++) add(nextEventTime(events[i], now), 2, i);
}

String nextAlarmText() {
  if (!timeValid()) return "";
  time_t now = time(nullptr), best = 0;
  for (uint8_t i = 0; i < alarmCount; i++) {
    time_t t = (snoozeAt && snoozeIdx == i) ? snoozeAt : nextAlarmTime(alarms[i], now);
    if (t && (!best || t < best)) best = t;
  }
  return whenText(best, now);
}

void drawPlanSlide() {
  refreshPlanNext();
  if (!timeValid()) { d->setFont(u8g2_font_helvR10_tf); drawCentered("Uhrzeit fehlt", 38); return; }
  if (!planNextCnt) {
    d->setFont(u8g2_font_helvR08_tf);
    drawCentered("Keine Wecker/Termine", 32);
    drawCentered("im Dashboard eintragen", 46);
    return;
  }
  time_t now = time(nullptr);
  int y = 22;
  for (uint8_t i = 0; i < planNextCnt && i < 3; i++, y += 13) {
    const PlanNext& p = planNext[i];
    if (p.kind == 1) drawSmallBell(0, y - 8); else drawCalendarIcon(0, y - 8);
    String w = whenText(p.t, now);
    d->setFont(u8g2_font_helvB08_tf);
    d->drawUTF8(12, y, w.c_str());
    int x = 12 + d->getUTF8Width(w.c_str()) + 4;
    String l = p.kind == 1 ? String(alarms[p.idx].label) : String(events[p.idx].label);
    if (!l.length()) l = p.kind == 1 ? "Wecker" : "Termin";
    d->setFont(u8g2_font_helvR08_tf);
    while (l.length() > 1 && x + d->getUTF8Width(l.c_str()) > 128) {   // kürzen
      size_t cut = l.length() - 1;
      while (cut > 0 && ((uint8_t)l[cut] & 0xC0) == 0x80) cut--;
      l = l.substring(0, cut);
    }
    d->drawUTF8(x, y, l.c_str());
  }
}


// =====================================================================
//  Spruch des Tages
//  Jeden Tag ein Spruch: aus der eigenen Liste (falls gefüllt) oder aus den eingebauten
//  366 Sprüchen (sprueche.h, einer pro Kalendertag). Zeilen der eigenen Liste, die mit
//  einem Datum beginnen ("24.12. Frohe Weihnachten"), gelten nur an diesem Tag.
//  Er läuft im Zeitfenster als Lauftext: genau zur Anfangszeit und dann alle spEvery Minuten ab dort. Ist gerade etwas anderes los
//  (Ruhemodus, Wecker, Text …), wird er bis zum nächsten Termin nachgeholt. Schläft TeddyBuddy, wacht er dafür kurz auf.
// =====================================================================
#define SP_LIST_MAX 3000
#define SP_MAGIC 0x53505231
struct SpDone { uint32_t magic; int32_t slot; uint32_t at; };
RTC_NOINIT_ATTR SpDone spDone;   // zuletzt gezeigter Termin; übersteht Neustarts, damit der Spruch danach nicht doppelt kommt
uint32_t spHold = 0;             // nach einer Änderung im Dashboard kurz warten

// Termin zur Minute m am Tag day: fortlaufende Nummer, at = Uhrzeit des Termins in Minuten. -1 = außerhalb des Zeitfensters
int32_t spSlotAt(int32_t day, int m, int from, int to, int every, int& at) {
  bool in = from == to || (from < to ? m >= from && m < to : m >= from || m < to);
  if (!in) return -1;
  int rel = m - from;
  if (rel < 0) { rel += 1440; day--; }                    // Fenster begann gestern
  int n = every ? rel / every : 0;
  at = (from + n * every) % 1440;
  return day * 1440 + n;
}
// Minuten bis zum nächsten Terminbeginn (1 … 1440)
int spNextIn(int m, int from, int to, int every) {
  for (int k = 1; k <= 1440; k++) {
    int x = (m + k) % 1440, at;
    if (spSlotAt(1, x, from, to, every, at) >= 0 && at == x) return k;
  }
  return 1440;
}
// ---- Ende Spruch-Termine ----

// Index im Schaltjahr: 1. Jan = 0, 29. Feb = 59, 31. Dez = 365
int spDayIndex(int mo, int dd) {
  static const int16_t START[12] = {0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335};
  return constrain(START[constrain(mo, 1, 12) - 1] + dd - 1, 0, 365);
}

// Beginnt die Zeile mit "TT.MM." oder "TT.MM.JJJJ"? -> Tag, Monat, Jahr (0 = jedes Jahr), Textbeginn.
// Der Punkt nach dem Monat ist Pflicht, damit "1.5 Liter Wasser trinken" kein Datum ist.
bool spDatePrefix(const String& l, int& dd, int& mo, int& yy, int& rest) {
  const char* s = l.c_str();
  int i = 0;
  auto num = [&](int maxDigits, int& out) {
    int k = 0; out = 0;
    while (isDigit(s[i]) && k < maxDigits) { out = out * 10 + (s[i] - '0'); i++; k++; }
    return k > 0 && !isDigit(s[i]);
  };
  yy = 0;
  if (!num(2, dd) || s[i] != '.') return false;
  i++;
  if (!num(2, mo) || s[i] != '.') return false;
  i++;
  if (isDigit(s[i])) { if (!num(4, yy)) return false; if (s[i] == '.') i++; if (yy < 100) yy += 2000; }
  if (dd < 1 || dd > 31 || mo < 1 || mo > 12) return false;
  if (s[i] && s[i] != ' ' && s[i] != '\t' && s[i] != ':' && s[i] != '-') return false;
  while (s[i] == ' ' || s[i] == '\t' || s[i] == ':' || s[i] == '-') i++;
  if (!s[i]) return false;
  rest = i;
  return true;
}

bool spFixedDay(int idx) { return (SP_FIXED[idx >> 3] >> (idx & 7)) & 1; }

// Zufällige, aber für den Tag feste Position 0..n-1: läuft ohne Wiederholung durch alle n,
// bevor sich etwas wiederholt (Schrittweite teilerfremd zu n, Startpunkt je Jahr verschieden).
int spDailyPick(uint32_t day, int n, uint32_t salt) {
  if (n <= 1) return 0;
  static const uint16_t STEP[] = {7919, 6173, 4801, 3389, 2311, 1597, 1009, 677};
  uint32_t h = ckHash(salt * 2654435761u + 0x9E37);
  uint32_t a = STEP[h % 8];
  auto gcd = [](uint32_t x, uint32_t y) { while (y) { uint32_t t = x % y; x = y; y = t; } return x; };
  while (gcd((uint32_t)n, a) != 1) a++;                 // teilerfremd -> volle Runde ohne Wiederholung
  return (int)((a * (uint64_t)(day % n) + (h >> 8) % n) % n);
}

// k-ter eingebauter Spruch, der an keinen Tag gebunden ist (für den Zufallsmodus)
int spFreeIndex(int k) {
  for (int i = 0; i < 366; i++) if (!spFixedDay(i) && k-- == 0) return i;
  return 0;
}

int     spLastIdx = -1;         // bei "jede Anzeige neu": nicht zweimal hintereinander denselben

// Spruch für einen Tag; src: 0 eingebaut, 1 eigene Liste, 2 eigene Liste mit Datum
// fresh = true: im Modus "jede Anzeige neu" einen neuen ziehen
String spruchFor(int y, int mo, int dd, uint8_t* src = nullptr, bool fresh = false);
String spruchFor(int y, int mo, int dd, uint8_t* src, bool fresh) {
  const String& L = cfg.spList;
  int count = 0;
  // 1. Durchgang: Datumszeilen für heute haben immer Vorrang, sonst normale Zeilen zählen
  for (int a = 0, b; a < (int)L.length(); a = b + 1) {
    b = L.indexOf('\n', a); if (b < 0) b = L.length();
    String l = L.substring(a, b); l.trim();
    if (!l.length() || l[0] == '#') continue;
    int d2, m2, y2, r;
    if (spDatePrefix(l, d2, m2, y2, r)) {
      if (d2 == dd && m2 == mo && (!y2 || y2 == y)) { if (src) *src = 2; return l.substring(r); }
      continue;
    }
    count++;
  }
  uint32_t day = (uint32_t)daysFromCivil(y, mo, dd);
  if (count) {                                          // eigene Liste
    int want;
    if (cfg.spMode == 0) want = (int)(day % count);
    else if (cfg.spMode == 1) want = spDailyPick(day, count, y);
    else {
      want = fresh || spLastIdx < 0 || spLastIdx >= count ? (int)(esp_random() % count) : spLastIdx;
      if (fresh && count > 1 && want == spLastIdx) want = (want + 1 + esp_random() % (count - 1)) % count;
      spLastIdx = want;
    }
    for (int a = 0, b; a < (int)L.length(); a = b + 1) {
      b = L.indexOf('\n', a); if (b < 0) b = L.length();
      String l = L.substring(a, b); l.trim();
      if (!l.length() || l[0] == '#') continue;
      int d2, m2, y2, r;
      if (spDatePrefix(l, d2, m2, y2, r)) continue;
      if (want-- == 0) { if (src) *src = 1; return l; }
    }
  }
  if (src) *src = 0;
  int idx = spDayIndex(mo, dd);
  if (cfg.spMode == 0 || spFixedDay(idx)) return String(SPRUECHE[idx]);   // Feiertage/Bauernregeln bleiben an ihrem Tag
  int nFree = 366 - SP_FIXED_COUNT;
  int k;
  if (cfg.spMode == 1) k = spDailyPick(day, nFree, y);
  else {
    k = fresh || spLastIdx < 0 || spLastIdx >= nFree ? (int)(esp_random() % nFree) : spLastIdx;
    if (fresh && k == spLastIdx) k = (k + 1 + esp_random() % (nFree - 1)) % nFree;
    spLastIdx = k;
  }
  return String(SPRUECHE[spFreeIndex(k)]);
}

uint32_t spCurDay = 0;          // "jede Anzeige neu": aktueller Spruch gilt für diesen Tag
String   spCur;

String spruchHeute(uint8_t* src = nullptr, bool fresh = false);
String spruchHeute(uint8_t* src, bool fresh) {
  if (!timeValid()) { if (src) *src = 0; return ""; }
  time_t t = time(nullptr); struct tm lt; localtime_r(&t, &lt);
  int y = lt.tm_year + 1900, mo = lt.tm_mon + 1, dd = lt.tm_mday;
  if (cfg.spMode != 2) return spruchFor(y, mo, dd, src);
  uint32_t day = (uint32_t)daysFromCivil(y, mo, dd);
  static uint8_t curSrc = 0;
  if (fresh || day != spCurDay || !spCur.length()) { spCur = spruchFor(y, mo, dd, &curSrc, true); spCurDay = day; }
  if (src) *src = curSrc;
  return spCur;
}

void spShow() {
  String s = spruchHeute(nullptr, cfg.spMode == 2);
  if (!s.length()) return;
  int8_t ret = (mode == M_INFO || ((mode == M_CLOCK || mode == M_SLEEP) && !quietScreen)) ? (int8_t)mode : -1;
  startMarquee("Spruch des Tages: " + s, false);
  mqReturn = ret;
  plog("[Spruch] %s\n", s.c_str());
}

// Lauftext zu Ende (natural = durchgelaufen, sonst per Tippen beendet)
void mqEnd(bool natural) {
  if (mqReturn == M_INFO || mqReturn == M_CLOCK) { mode = (Mode)mqReturn; mqReturn = -1; touchActivity(); return; }
  bool sleepAgain = natural && mqReturn == M_SLEEP;
  mqReturn = -1;
  if (sleepAgain) { enterSleep(); return; }              // war nur für den Spruch wach
  if (natural) setEmotion(E_CUTE, 3000); else setEmotion(E_NEUTRAL, 0);
}

// Was hält den Spruch gerade auf? (nullptr = nichts)
const char* spBlocked() {
  if (!timeValid()) return "Uhrzeit fehlt noch";
  if (quietNow) return "Ruhemodus ist an";
  switch (mode) {
    case M_FACE:    if (emoUntil && !cycleSet) return "Reaktion läuft noch"; break;   // der automatische Wechsel stört nicht
    case M_INFO: case M_SLEEP: break;
    case M_CLOCK:   if (quietScreen) return "Ruhemodus ist an"; break;
    case M_MARQUEE: return "ein Lauftext läuft";
    case M_TEXT:    return "ein Text steht auf dem Display";
    case M_ALARM: case M_EVENT: return "Wecker oder Termin läuft";
    case M_PORTAL:  return "Setup-Portal ist offen";
    case M_UPDATE:  return "Update läuft";
    case M_OFF:     return "Display ist aus";
    default:        return "eine Meldung steht auf dem Display";
  }
  if (ringing()) return "Wecker oder Termin läuft";
  if (since(lastActivity) < 8000) return "gerade benutzt";
  return nullptr;
}
bool spIsDone(int32_t slot) { return spDone.magic == SP_MAGIC && spDone.slot == slot; }
void spMark(int32_t slot) { spDone.magic = SP_MAGIC; spDone.slot = slot; spDone.at = (uint32_t)time(nullptr); }
void spReset() { spDone.magic = 0; spHold = millis(); }

// Termin, der jetzt gilt (-1 = keiner)
int32_t spSlotNow(int& at) {
  time_t t = time(nullptr); struct tm lt; localtime_r(&t, &lt);
  return spSlotAt((int32_t)daysFromCivil(lt.tm_year + 1900, lt.tm_mon + 1, lt.tm_mday), lt.tm_hour * 60 + lt.tm_min, cfg.spFrom, cfg.spTo, cfg.spEvery, at);
}

void spruchLoop() {
  static uint32_t lastCheck = 0;
  static int32_t waitSlot = -1; static int waitAt = 0; static const char* why = nullptr; static uint32_t waitSince = 0;
  if (since(lastCheck) < 1000) return;
  lastCheck = millis();
  if (!cfg.spOn) { waitSlot = -1; return; }
  if (!timeValid() || (spHold && since(spHold) < 10000)) return;
  int at = 0;
  int32_t slot = spSlotNow(at);
  if (waitSlot >= 0 && slot != waitSlot) {                 // Termin verstrichen, ohne dass er lief
    if (why && !strncmp(why, "Ruhemodus", 9)) plog("[Spruch] %02d:%02d ausgelassen: %s", waitAt / 60, waitAt % 60, why);
    else pwarn("[Spruch] %02d:%02d ausgelassen: %s", waitAt / 60, waitAt % 60, why ? why : "unbekannt");
    waitSlot = -1;
  }
  if (slot < 0 || spIsDone(slot)) { waitSlot = -1; return; }
  if (spDone.magic == SP_MAGIC && cfg.spEvery && (uint32_t)time(nullptr) - spDone.at < 300) { spMark(slot); return; }   // gerade erst nachgeholt
  const char* b = spBlocked();
  if (b) {
    if (waitSlot != slot) { waitSlot = slot; waitAt = at; waitSince = millis(); why = nullptr; }
    if (since(waitSince) > 60000 && why != b) plog("[Spruch] %02d:%02d fällig, wartet: %s", at / 60, at % 60, b);
    if (since(waitSince) > 60000 || !why) why = b;
    return;
  }
  waitSlot = -1;
  spMark(slot);
  spShow();
}

// Für das Dashboard: wann er das nächste Mal läuft und was ihn gerade aufhält
String spStatus() {
  if (!cfg.spOn) return "";
  if (!timeValid()) return "Wartet: Uhrzeit fehlt noch";
  int at = 0; int32_t slot = spSlotNow(at);
  char b[96];
  if (slot >= 0 && !spIsDone(slot)) {
    const char* w = spBlocked();
    snprintf(b, sizeof(b), w ? "Fällig seit %02d:%02d Uhr, wartet: %s" : "Fällig seit %02d:%02d Uhr, läuft gleich", at / 60, at % 60, w ? w : "");
    return b;
  }
  time_t t = time(nullptr); struct tm lt; localtime_r(&t, &lt);
  int m = lt.tm_hour * 60 + lt.tm_min, k = spNextIn(m, cfg.spFrom, cfg.spTo, cfg.spEvery), x = (m + k) % 1440;
  bool q = cfg.quietOn && cfg.quietFrom != cfg.quietTo && (cfg.quietFrom < cfg.quietTo ? x >= cfg.quietFrom && x < cfg.quietTo : x >= cfg.quietFrom || x < cfg.quietTo);
  snprintf(b, sizeof(b), "Nächste Anzeige: %s %02d:%02d Uhr%s", m + k >= 1440 ? "morgen" : "heute", x / 60, x % 60, q ? " (erst nach dem Ruhemodus)" : "");
  return b;
}

void drawSpruchSlide() {
  String s = spruchHeute();
  if (!s.length()) { d->setFont(u8g2_font_helvR10_tf); drawCentered("Uhrzeit fehlt", 38); return; }
  static const uint8_t TRY[3] = {3, 4, 4};              // helvB10, helvB08
  for (uint8_t k = 0; k < 2; k++) {
    uint8_t cnt = 0;
    if (wrapInto(s, TRY[k], cnt) && cnt <= (TRY[k] == 3 ? 4 : 5)) {
      int lh = TXT_LH[TRY[k]];
      d->setFont(TXT_FONTS[TRY[k]]);
      int y = 12 + (52 - cnt * lh) / 2 + d->getAscent() + (lh - d->getAscent()) / 2;
      for (uint8_t i = 0; i < cnt; i++, y += lh) drawCentered(txtBuf[i].c_str(), y);
      txtCount = 0;
      return;
    }
  }
  txtCount = 0;
  d->setFont(u8g2_font_helvB08_tf);
  drawCentered(s.substring(0, 24).c_str(), 38);
}

// =====================================================================
//  Gesten
// =====================================================================
void gestureTap() {
  touchActivity();
  switch (mode) {
    case M_ALARM:   stopRing(true); break;                     // schlummern
    case M_EVENT:   stopRing(false); break;                    // Termin bestätigt
    case M_SLEEP: case M_OFF: wakeUp(); break;
    case M_CLOCK:   if (quietScreen) wakeUp(); break;          // Uhr bleibt bis Doppeltipp
    case M_INFO:    slideIdx = (slideIdx + 1) % slideCount; beep(2400, 15); break;
    case M_MARQUEE: mqEnd(false); break;
    case M_MSG: case M_TEXT: setEmotion(E_NEUTRAL, 0); break;
    case M_PORTAL:  break;
    default: {
      static const Emotion R[] = {E_CUTE, E_CUTE, E_MINILOVE, E_KISS, E_LEFT, E_RIGHT, E_LAUGH, E_SURPRISED};
      Emotion e = R[random(8)];
      setEmotion(e, 2500);
      playNotes(SND_HAPPY, 2);
      vibrate(40);
    }
  }
}

void gestureDouble() {
  touchActivity();
  switch (mode) {
    case M_ALARM: case M_EVENT: stopRing(false); break;        // Wecker aus
    case M_SLEEP: case M_CLOCK: case M_OFF: wakeUp(); break;
    case M_INFO:  setEmotion(E_NEUTRAL, 0); beep(1800, 25); break;
    case M_PORTAL: break;
    default:
      if (cfg.lockInfo) { setEmotion(E_CONFUSED, 1500); break; }
      enterInfo(); beep(2200, 25);
  }
}

void gestureTriple() {      // Ruhemodus umschalten
  plog("[Touch] 3x getippt");
  touchActivity();
  if (mode == M_PORTAL) return;
  if (ringing()) { stopRing(false); return; }
  bool on = !quietNow;
  quietOverride = on ? 1 : 0;
  updateQuiet();
  showMsg(on ? "Ruhemodus an" : "Ruhemodus aus", on ? "leise & gedimmt" : "", "", 1800);
  if (!on) playNotes(SND_WAKE, 3);
}

void gestureLong() {
  plog("[Touch] lang gedrückt");
  touchActivity();
  switch (mode) {
    case M_ALARM: case M_EVENT: stopRing(false); break;
    case M_SLEEP: case M_OFF: wakeUp(); break;
    case M_CLOCK: if (quietScreen) wakeUp(); else vibrate(40); break;   // Uhr bleibt bis Doppeltipp
    case M_INFO:  vibrate(40); break;                                   // Info bleibt bis Doppeltipp
    case M_PORTAL: break;
    default:
      setEmotion(E_LOVE, 4000);
      playNotes(SND_LOVE, 3);
      vibrate(300);
  }
}

void startPortal();
void stopPortal();

// ---- Schütteln erkennen ----
// Ein Neigungs-/Vibrationsschalter wechselt beim Schütteln viele Male pro Sekunde.
// Einmaliges Kippen = 1 Wechsel -> wird ignoriert.
void onShake() {
  if (mode == M_PORTAL) return;
  if (ringing()) { stopRing(mode == M_ALARM); return; }        // Schütteln = schlummern
  uint32_t now = millis();
  shakeCombo = (since(lastShake) < 5000) ? shakeCombo + 1 : 0;
  lastShake = now;
  Mode ret = (mode == M_INFO || (mode == M_CLOCK && !quietScreen) || emoReturn != M_FACE)
             ? (emoReturn != M_FACE ? emoReturn : mode) : M_FACE;
  setEmotion(shakeCombo >= 2 ? E_FIRE : E_ANGRY, 3500);
  emoReturn = ret;
  playNotes(SND_ANGRY, 3);
  vibrate(shakeCombo >= 2 ? 450 : 250);
  plog("[Schütteln] %s\n", shakeCombo >= 2 ? "Feuer" : "wütend");
}

// Langsames Hin- und Herneigen -> "Uh"-Gesicht (lange weiter schaukeln -> schwindelig)
void onRock() {
  if (mode == M_PORTAL || ringing()) return;
  rockCombo = (since(lastRock) < 6000) ? rockCombo + 1 : 0;
  lastRock = millis();
  if (mode == M_FACE && (emo == E_UH || emo == E_DIZZY) && emoUntil) {   // schaukelt weiter: verlängern
    if (rockCombo >= 4 && emo != E_DIZZY) {
      Mode ret = emoReturn;
      setEmotion(E_DIZZY, 4000);
      emoReturn = ret;
    } else emoUntil = millis() + (emo == E_DIZZY ? 4000 : 3000);
    return;
  }
  Mode ret = (mode == M_INFO || (mode == M_CLOCK && !quietScreen)) ? mode : M_FACE;
  setEmotion(E_UH, 3000);
  emoReturn = ret;
  playNotes(SND_UH, 3);
  plog("[Schaukeln] uh");
}

// Kontaktwechsel werden per Interrupt erfasst – so geht auch während das Display
// gerade ein Bild sendet (~25 ms) kein Wechsel verloren.
#define TILT_RING 32
volatile uint32_t tiltIsrT[TILT_RING];
volatile uint8_t  tiltIsrHead = 0;
volatile uint32_t tiltIsrLast = 0, tiltEdgeTotal = 0;
uint8_t  tiltTail = 0;
uint32_t vibeQuietUntil = 0;       // Sensor ignorieren, solange der eigene Motor vibriert

void IRAM_ATTR tiltIsr() {
  uint32_t t = millis();
  if (t - tiltIsrLast < 4) return;                     // Kontaktprellen < 4 ms zusammenfassen
  tiltIsrLast = t;
  tiltIsrT[tiltIsrHead % TILT_RING] = t;
  tiltIsrHead = tiltIsrHead + 1;
  tiltEdgeTotal = tiltEdgeTotal + 1;
}

void processTiltEdge(uint32_t now) {
  if ((int32_t)(now - vibeQuietUntil) < 0) return;     // eigene Vibration -> ignorieren
  tiltPos = (tiltPos + 1) % 16;
  tiltEdges[tiltPos] = now;
  static const uint8_t NEED[5] = {12, 9, 7, 5, 4};     // Wechsel pro Sekunde je Empfindlichkeit
  uint8_t need = NEED[constrain(cfg.shakeSens, 1, 5) - 1], cnt = 0;
  for (int i = 0; i < 16; i++) if (tiltEdges[i] && now - tiltEdges[i] <= SHAKE_WINDOW_MS) cnt++;
  if (cnt >= need && since(lastShake) > 1800) {
    for (int i = 0; i < 16; i++) tiltEdges[i] = 0;
    for (int i = 0; i < 8; i++) rockEvents[i] = 0;
    onShake();
    return;
  }
  // langsames Schaukeln: Wechsel zu Ereignissen zusammenfassen (Prellen/Nachrollen der Kugel)
  if (rockEvents[rockPos] && now - rockEvents[rockPos] < 150) return;
  rockPos = (rockPos + 1) % 8;
  rockEvents[rockPos] = now;
  uint8_t fast = 0, slow = 0;
  for (int i = 0; i < 16; i++) if (tiltEdges[i] && now - tiltEdges[i] <= 600) fast++;
  for (int i = 0; i < 8; i++) if (rockEvents[i] && now - rockEvents[i] <= 4000) slow++;
  if (slow >= 4 && fast <= 3 && since(lastShake) > 2000 && since(lastRock) > 1200) onRock();
}

// ---- Automatischer Emotions-Wechsel ----
bool emoSelected(int e) { return (cfg.emoMask >> e) & 1; }

int nextCycleEmotion() {
  int cnt = 0;
  for (int e = 0; e < E_COUNT; e++) if (emoSelected(e)) cnt++;
  if (!cnt) return -1;
  if (cfg.cycleOrder == 1 && cnt > 1) {                  // zufällig, aber nicht zweimal dieselbe
    int e;
    do { e = random(E_COUNT); } while (!emoSelected(e) || e == cycleIdx);
    return e;
  }
  for (int k = 1; k <= E_COUNT; k++) {                   // der Reihe nach
    int e = (cycleIdx + k + E_COUNT) % E_COUNT;
    if (emoSelected(e)) return e;
  }
  return -1;
}

void emoCycleLoop() {
  if (!cfg.cycleMode || quietNow || mode != M_FACE) return;
  uint32_t per = cfg.cycleSec * 1000UL;
  if (cfg.cycleMode == 1) {                              // Durchlauf: eine nach der anderen
    if (!cycleSet && emo != E_NEUTRAL) return;           // manuell gewählte Emotion erst ablaufen lassen
    if (cycleSet && since(cycleLast) < per) return;
    if (since(lastActivity) < 2500) return;              // gerade angetippt -> Reaktion ausspielen lassen
  } else {                                               // im Leerlauf: ab und zu eine Emotion
    if (emo != E_NEUTRAL || emoUntil) return;
    if (since(lastActivity) < per || (cycleLast && since(cycleLast) < per + 4000)) return;
  }
  static bool festTurn = false;
  festTurn = !festTurn;
  if (cfg.cycleMode == 1 && festTurn && cfg.festMode == 2 && festToday() >= 0) {   // Durchlauf: jedes zweite Mal das Festgesicht
    cycleLast = millis();
    setEmotion(E_NEUTRAL, per + 400, false);
    cycleSet = true;
    return;
  }
  int e = nextCycleEmotion();
  if (e < 0) return;
  cycleIdx = e;
  cycleLast = millis();
  setEmotion((Emotion)e, cfg.cycleMode == 1 ? per + 400 : 4000, false);
  cycleSet = true;
}

void pollTilt() {
  if (PIN_TILT < 0) return;
  if (mode == M_UPDATE) { tiltTail = tiltIsrHead; return; }
  tiltState = digitalRead(PIN_TILT) == HIGH;
  while (tiltTail != tiltIsrHead) {                     // neue Wechsel aus dem Interrupt abarbeiten
    if ((uint8_t)(tiltIsrHead - tiltTail) > TILT_RING) tiltTail = tiltIsrHead - TILT_RING;   // Überlauf
    uint32_t t = tiltIsrT[tiltTail % TILT_RING];
    tiltTail++;
    if (cfg.shakeOn) processTiltEdge(t);
  }
}

// Wechsel in der letzten Sekunde (für den Live-Sensor-Test)
uint8_t tiltEdgesLastSecond() {
  uint32_t now = millis(); uint8_t n = 0;
  for (int i = 0; i < TILT_RING; i++) { uint32_t t = tiltIsrT[i]; if (t && now - t <= 1000) n++; }
  return n;
}

// Touch-Auswertung mit Störfilter:
//  - ein Pegelwechsel zählt erst, wenn er TOUCH_STABLE_MS lang stabil ist
//  - Berührungen kürzer als TAP_MIN_MS sind Störimpulse (zählen nicht als Tippen)
//  - Berührungen, die beginnen, während der eigene Motor oder Summer läuft, werden ignoriert
//    (außer beim Klingeln – da muss Tippen immer gehen)
// Störimpulse ins Protokoll – höchstens ein Eintrag alle 10 s, damit nichts anderes verdrängt wird
void glitchLog(const char* why) {
  static uint32_t last = 0, pending = 0;
  pending++;
  if (last && since(last) < 10000) return;
  if (pending == 1) pwarn("[Touch] Störimpuls ignoriert (%s)", why);
  else pwarn("[Touch] %lu Störimpulse ignoriert (zuletzt %s)", (unsigned long)pending, why);
  last = millis(); pending = 0;
}

void pollTouch() {
  if (PIN_TOUCH < 0 || mode == M_UPDATE) return;
  uint32_t now = millis();
  bool raw = digitalRead(PIN_TOUCH) == (TOUCH_ACTIVE_HIGH ? HIGH : LOW);
  if (raw != tRawLast) { tRawLast = raw; tRawSince = now; }
  if (raw != tState && now - tRawSince >= TOUCH_STABLE_MS) {
    tState = raw; tChange = now;
    if (raw) {
      tPressAt = tRawSince; longFired = false; setupFired = false;
      tIgnore = !ringing() && (int32_t)(tRawSince - touchQuietUntil) < 0;
      if (tIgnore) { touchGlitches++; }   // der eigene Summer/Motor streut ein: erwartet, nur zählen
    } else {
      uint32_t dur = tRawSince - tPressAt;
      if (!tIgnore && !longFired) {
        if (dur >= TAP_MIN_MS) { tapCount++; tReleaseAt = tRawSince; }
        else { touchGlitches++; char w[24]; snprintf(w, sizeof(w), "%u ms kurz", (unsigned)dur); glitchLog(w); }
      }
      tIgnore = false;
    }
  }
  if (tState && !tIgnore && !longFired && now - tPressAt >= LONG_PRESS_MS) {
    longFired = true; tapCount = 0;
    gestureLong();
  }
  if (tState && !tIgnore && !setupFired && now - tPressAt >= SETUP_PRESS_MS) {
    setupFired = true;
    if (portalActive) stopPortal(); else startPortal();
  }
  // Auswertung erst, wenn nach dem letzten Loslassen keine weitere Berührung kam
  if (!tState && tapCount > 0 && now - tReleaseAt > TAP_DOUBLE_GAP) {
    uint8_t n = tapCount;
    tapCount = 0;
    if (n >= 3) gestureTriple();
    else if (n == 2) { infoSource = "Doppeltipp"; plog("[Touch] 2x getippt"); gestureDouble(); }
    else gestureTap();
  }
}

// =====================================================================
//  WLAN, Portal, mDNS
// =====================================================================

// =====================================================================
//  Firmware-Update per WLAN (Web-Upload + Arduino-IDE-OTA)
//  Voraussetzung: Partitionsschema mit zwei App-Bereichen,
//  z. B. "Minimal SPIFFS (1.9MB APP with OTA/128KB SPIFFS)".
// =====================================================================
bool     otaStarted = false;
uint8_t  updPct = 0;
bool     updOk = false;
String   updErr;
uint32_t updSize = 0, updDone = 0;

// Achtung: Bei nur EINEM App-Bereich (z. B. "Huge APP") liefert esp_ota_get_next_update_partition()
// den gerade laufenden Bereich zurück – das ist KEIN möglicher Update-Bereich.
bool otaPossible() {
  const esp_partition_t* next = esp_ota_get_next_update_partition(nullptr);
  const esp_partition_t* run  = esp_ota_get_running_partition();
  return next && run && next->address != run->address;
}

const char* runningPartition() {
  const esp_partition_t* p = esp_ota_get_running_partition();
  return p ? p->label : "?";
}

void drawUpdate() {
  d->setFont(u8g2_font_helvB10_tf);
  drawCentered("Firmware-Update", 16);
  if (updErr.length()) {
    d->setFont(u8g2_font_helvR08_tf);
    drawCentered("Fehler:", 34);
    drawCentered(updErr.c_str(), 48);
    return;
  }
  d->drawRFrame(8, 26, 112, 12, 3);
  d->drawRBox(10, 28, max(1, 108 * updPct / 100), 8, 2);
  char b[40];
  d->setFont(u8g2_font_helvR08_tf);
  if (updOk) drawCentered("Fertig - Neustart...", 54);
  else { snprintf(b, sizeof(b), "%u %%  -  nicht ausschalten!", updPct); drawCentered(b, 54); }
}

void updateScreenNow() {           // während des Updates direkt zeichnen (loop läuft dann kaum)
  setPanelLevel(max<int>(cfg.bright, 50));
  d->setPowerSave(0);
  d->clearBuffer(); drawUpdate(); d->sendBuffer();
}

// ---- Dashboard-Anmeldung (HTTP Basic Auth, Benutzer "admin") ----
#define WEB_USER "admin"
const String& otaPw() { return cfg.updPw.length() ? cfg.updPw : cfg.webPw; }   // Arduino-IDE-Update
void otaPwChanged() {
  if (otaStarted) ArduinoOTA.setPassword(otaPw().length() ? otaPw().c_str() : nullptr);
  if (wifiOk()) startMdns();
}
bool isPortalRequest();
// Im Setup-Portal (offenes TeddyBuddy-Setup-WLAN, startet nur ohne WLAN-Daten oder nach 5 s Touch)
// sind diese Seiten ohne Anmeldung erreichbar – so lässt sich ein vergessenes Passwort am Gerät neu setzen.
bool portalFree() {
  if (!isPortalRequest()) return false;
  String u = server.uri();
  return u == "/" || u == "/setup" || u == "/api/scan" || u == "/api/wifi" || u == "/api/status" ||
         (u == "/api/settings" && server.method() == HTTP_GET);
}
bool webAuthed() {
  if (!cfg.webPw.length() || server.method() == HTTP_OPTIONS || portalFree()) return true;
  return server.authenticate(WEB_USER, cfg.webPw.c_str());
}
bool authOk() {                                // false = Anmeldung angefordert (401 gesendet)
  if (webAuthed()) return true;
  static uint32_t lastFail = 0;
  if (server.hasHeader("Authorization") && since(lastFail) > 10000) {   // nur echte Fehlversuche, max. alle 10 s
    lastFail = millis();
    pwarn("[Zugang] falsches Passwort von %s (Aufruf %.40s)", server.client().remoteIP().toString().c_str(), server.uri().c_str());
  }
  server.requestAuthentication(BASIC_AUTH, DEVICE_NAME, "{\"ok\":false,\"err\":\"Anmeldung erforderlich\"}");
  return false;
}
// Fremde Webseiten sollen TeddyBuddy nicht heimlich steuern können: Schickt der Browser eine Herkunft (Origin) mit,
// muss sie zur eigenen Adresse passen. Skripte (curl, Home Assistant …) senden keine und gehen weiterhin.
bool originOk() {
#if WEB_CORS
  return true;
#else
  if (!server.hasHeader("Origin")) return true;
  String o = server.header("Origin");
  if (!o.length()) return true;
  int k = o.indexOf("://");
  return k > 0 && o.substring(k + 3).equalsIgnoreCase(server.hostHeader());
#endif
}
bool allowed() {
  if (!originOk()) { server.send(403, "application/json", "{\"ok\":false,\"err\":\"fremde Webseite\"}"); return false; }
  return authOk();
}
void webOn(const char* uri, WebServer::THandlerFunction fn) {
  server.on(uri, [fn, uri]() {
    if (strcmp(uri, "/api/status") && strcmp(uri, "/api/display") && strcmp(uri, "/api/log")) strlcpy(crashCtx.uri, uri, sizeof(crashCtx.uri));   // für den Absturzbericht
    crashCtx.inWeb = 1;
    if (allowed()) fn();
    crashCtx.inWeb = 0;
  });
}
void webOn(const char* uri, HTTPMethod m, WebServer::THandlerFunction fn) {
  server.on(uri, m, [fn]() { if (allowed()) fn(); });
}
void webOn(const char* uri, HTTPMethod m, WebServer::THandlerFunction fn, WebServer::THandlerFunction up) {
  server.on(uri, m, [fn]() { if (allowed()) fn(); }, up);
}

bool updPwOk() { return !cfg.updPw.length() || server.arg("pw") == cfg.updPw; }

// Erste Bytes prüfen: ESP32-C3-App-Image? (nullptr = in Ordnung)
const char* imageError(const uint8_t* b, size_t n) {
  if (n <= 40 || b[0] != 0xE9 || b[32] != 0x32 || b[33] != 0x54 || b[34] != 0xCD || b[35] != 0xAB) return "keine App-Firmware (.bin)";
  if (b[12] != 0x05 || b[13] != 0x00) return "nicht fuer ESP32-C3";
  return nullptr;
}

// =====================================================================
//  Online-Update: neueste Version aus den GitHub-Releases holen
//  - Prüfen: github.com/<Repo>/releases/latest leitet auf .../tag/vX.Y.Z weiter, daraus kommt die Versionsnummer.
//  - Laden: TeddyBuddy_update_vX.Y.Z.bin direkt in den zweiten App-Bereich; bei Abbrüchen wird dort fortgesetzt.
//  - Die HTTPS-Zertifikate werden geprüft (Stammzertifikate des ESP-IDF): Es kommt nur Firmware an, die wirklich von GitHub stammt.
//  Netzwerk und Flash laufen in einem eigenen Task, Anzeige und Neustart im loop().
// =====================================================================
enum OnlState : uint8_t { ON_IDLE, ON_CHECK, ON_NONE, ON_NEW, ON_LOAD, ON_DONE, ON_ERR };
struct Online {
  volatile OnlState st = ON_IDLE;
  volatile bool finished = false;                         // Task fertig: loop() räumt auf
  volatile bool install = false;
  char ver[16] = "";                                      // neueste Version, ohne "v"
  char err[72] = "";
  uint32_t checkedAt = 0;
} onl;

int verCmp(const char* a, const char* b) {                // >0: a ist neuer
  int x[3] = {0, 0, 0}, y[3] = {0, 0, 0};
  sscanf(a, "%d.%d.%d", &x[0], &x[1], &x[2]); sscanf(b, "%d.%d.%d", &y[0], &y[1], &y[2]);
  for (int i = 0; i < 3; i++) if (x[i] != y[i]) return x[i] - y[i];
  return 0;
}
bool onlNewer() { return onl.ver[0] && verCmp(onl.ver, FW_VERSION) > 0; }

// Weiterleitungsziel merken: nur die Versionsnummer hinter "/tag/v"
esp_err_t onlHeader(esp_http_client_event_t* e) {
  if (e->event_id == HTTP_EVENT_ON_HEADER && e->user_data && !strcasecmp(e->header_key, "Location")) {
    const char* p = strstr(e->header_value, "/releases/tag/v");
    int a, b, c;
    if (p && sscanf(p + 15, "%d.%d.%d", &a, &b, &c) == 3 && a >= 0 && b >= 0 && c >= 0 && a < 1000 && b < 1000 && c < 1000)
      snprintf((char*)e->user_data, 16, "%d.%d.%d", a, b, c);
  }
  return ESP_OK;
}

esp_http_client_handle_t onlClient(const char* url, char* ver) {
  esp_http_client_config_t c = {};
  c.url = url;
  c.crt_bundle_attach = esp_crt_bundle_attach;
  c.timeout_ms = 15000;
  c.user_agent = "TeddyBuddy/" FW_VERSION;
  c.buffer_size = 4096;                                   // GitHub leitet auf sehr lange Adressen weiter
  c.buffer_size_tx = 4096;
  c.event_handler = onlHeader;
  c.user_data = ver;
  c.disable_auto_redirect = ver != nullptr;
  c.max_redirection_count = 5;
  c.keep_alive_enable = true;
  return esp_http_client_init(&c);
}

bool onlCheck() {
  char ver[16] = "";
  for (int t = 0; t < 3 && !ver[0]; t++) {
    if (t) vTaskDelay(pdMS_TO_TICKS(3000));
    esp_http_client_handle_t h = onlClient("https://github.com/" UPDATE_REPO "/releases/latest", ver);
    if (!h) continue;
    esp_http_client_set_method(h, HTTP_METHOD_HEAD);
    esp_err_t e = esp_http_client_perform(h);
    int code = esp_http_client_get_status_code(h);
    esp_http_client_cleanup(h);
    if (e != ESP_OK) snprintf(onl.err, sizeof(onl.err), "GitHub nicht erreichbar (%s)", esp_err_to_name(e));
    else if (!ver[0]) snprintf(onl.err, sizeof(onl.err), "keine Version gefunden (HTTP %d)", code);
  }
  if (!ver[0]) return false;
  onl.err[0] = 0;
  strcpy(onl.ver, ver);
  onl.checkedAt = millis();
  return true;
}

// true = vollständig geschrieben und geprüft
bool onlInstall() {
  char url[180];
  snprintf(url, sizeof(url), "https://github.com/" UPDATE_REPO "/releases/download/v%s/TeddyBuddy_update_v%s.bin", onl.ver, onl.ver);
  const size_t N = 4096;
  uint8_t* buf = (uint8_t*)malloc(N);
  if (!buf) { strcpy(onl.err, "zu wenig Speicher"); return false; }
  uint32_t total = 0, done = 0;
  bool fatal = false;
  for (int t = 0; t < 6 && !fatal && (!total || done < total); t++) {
    if (t) { Serial.printf("[Update] Verbindung weg bei %lu Bytes, setze fort\n", (unsigned long)done); vTaskDelay(pdMS_TO_TICKS(4000)); }
    esp_http_client_handle_t h = onlClient(url, nullptr);
    if (!h) { strcpy(onl.err, "zu wenig Speicher"); continue; }
    char range[32];
    if (done) { snprintf(range, sizeof(range), "bytes=%lu-", (unsigned long)done); esp_http_client_set_header(h, "Range", range); }
    // open/fetch statt perform: Daten stückweise lesen; Weiterleitungen deshalb selbst verfolgen
    int code = 0; int64_t len = -1; esp_err_t e = ESP_OK;
    for (int hop = 0; hop < 5; hop++) {
      e = esp_http_client_open(h, 0);
      if (e != ESP_OK) break;
      len = esp_http_client_fetch_headers(h);
      code = esp_http_client_get_status_code(h);
      if (code != 301 && code != 302 && code != 303 && code != 307 && code != 308) break;
      e = esp_http_client_set_redirection(h);
      esp_http_client_close(h);
      if (e != ESP_OK) break;
    }
    if (e != ESP_OK) snprintf(onl.err, sizeof(onl.err), "Download nicht erreichbar (%s)", esp_err_to_name(e));
    else if (code != (done ? 206 : 200) || len <= 0) {
      snprintf(onl.err, sizeof(onl.err), "Download abgelehnt (HTTP %d)", code);
      if (code == 404) fatal = true;
    } else {
      if (!total) {
        total = (uint32_t)len;
        if (!Update.begin(total, U_FLASH)) {
          snprintf(onl.err, sizeof(onl.err), "%s", Update.getError() == UPDATE_ERROR_SIZE ? "Datei zu groß für den Update-Bereich" : Update.errorString());
          fatal = true;
        }
      } else if (done + (uint32_t)len != total) { strcpy(onl.err, "Datei hat sich geändert"); fatal = true; }
      while (!fatal && done < total) {
        int n = esp_http_client_read(h, (char*)buf, min<uint32_t>(N, total - done));
        if (n <= 0) { strcpy(onl.err, "Verbindung abgebrochen"); break; }
        if (!done) { const char* ie = imageError(buf, n); if (ie) { strcpy(onl.err, ie); fatal = true; break; } }
        if (Update.write(buf, n) != (size_t)n) { snprintf(onl.err, sizeof(onl.err), "%s", Update.errorString()); fatal = true; break; }
        done += n;
        updPct = min<uint32_t>(99, done * 100ULL / total);
        vTaskDelay(1);                                    // Anzeige und Webserver zum Zug kommen lassen
      }
    }
    esp_http_client_close(h);
    esp_http_client_cleanup(h);
  }
  free(buf);
  if (fatal || !total || done < total) { Update.abort(); return false; }
  if (!Update.end()) { snprintf(onl.err, sizeof(onl.err), "%s", Update.errorString()); return false; }
  onl.err[0] = 0;
  return true;
}

void onlTask(void*) {
  if (onl.install) onl.st = onlInstall() ? ON_DONE : ON_ERR;
  else onl.st = !onlCheck() ? ON_ERR : onlNewer() ? ON_NEW : ON_NONE;
  onl.finished = true;
  vTaskDelete(nullptr);
}

bool onlBusy() { return onl.st == ON_CHECK || onl.st == ON_LOAD || onl.st == ON_DONE || onl.finished; }

bool onlStart(bool install) {
  if (onlBusy()) return false;
  onl.install = install; onl.err[0] = 0;
  OnlState before = onl.st;
  onl.st = install ? ON_LOAD : ON_CHECK;
  if (install) { updErr = ""; updOk = false; updPct = 0; mode = M_UPDATE; quietScreen = false; plog("[Update] lade v%s von GitHub", onl.ver); }
  if (xTaskCreate(onlTask, "online", 10240, nullptr, 1, nullptr) == pdPASS) return true;
  onl.st = before; strcpy(onl.err, "zu wenig Speicher");
  if (install) setEmotion(E_NEUTRAL, 0, false);
  return false;
}

// im loop(): Ergebnis übernehmen, einmal am Tag nachsehen
void onlLoop() {
  if (onl.st == ON_LOAD) { mode = M_UPDATE; updOk = false; }   // nichts anderes auf dem Display, solange geladen wird
  if (onl.finished) {
    onl.finished = false;
    if (onl.install) {
      if (onl.st == ON_DONE) { mode = M_UPDATE; updOk = true; updPct = 100; plog("[Update] v%s installiert", onl.ver); restartAt = millis() + 2500; }
      else { showMsg("Update fehlgeschlagen", onl.err, "", 5000); perr("[Update] %s", onl.err); }
    } else if (onl.st == ON_NEW) plog("[Update] neue Version v%s verfügbar", onl.ver);
    else if (onl.st == ON_ERR) plog("[Update] Prüfung: %s", onl.err);
  }
  static uint32_t next = 120000;                          // 2 min nach dem Start, dann täglich; nach Fehlern in 1 h
  if (cfg.updAuto && !onlBusy() && (int32_t)(millis() - next) > 0 && wifiOk() && timeValid() && otaPossible() && mode != M_UPDATE) {
    if (onlStart(false)) next = millis() + 86400000UL;
  }
  static OnlState last = ON_IDLE;
  if (onl.st != last) { last = onl.st; if (last == ON_ERR && !onl.install) next = millis() + 3600000UL; }
}

String onlJson() {
  static const char* const N[] = {"idle", "check", "none", "new", "load", "done", "error"};
  String j = "{\"ok\":true,\"state\":\"" + String(N[onl.st]) + "\",\"fw\":\"" FW_VERSION "\",\"ver\":\"" + String(onl.ver) + "\"";
  j += ",\"newer\":" + String(onlNewer() ? "true" : "false") + ",\"pct\":" + String(updPct);
  j += ",\"err\":\"" + jsonEsc(String(onl.err)) + "\"}";
  return j;
}
void onlReject(const char* e, int code) { sendJson("{\"ok\":false,\"err\":\"" + jsonEsc(String(e)) + "\"}", code); }

void handleOnlCheck() {
  if (!wifiOk()) return onlReject("kein WLAN", 503);
  if (!onlBusy() && !onlStart(false)) return onlReject(onl.err, 500);
  sendJson(onlJson());
}
void handleOnlInstall() {
  if (!updPwOk()) { pwarn("[Update] falsches Update-Passwort"); return onlReject("Falsches Passwort", 403); }
  if (!otaPossible()) return onlReject("Kein Update-Bereich", 400);
  if (!wifiOk()) return onlReject("kein WLAN", 503);
  if (!onlNewer()) return onlReject("keine neuere Version bekannt, bitte erst suchen", 409);
  if (onlBusy() || mode == M_UPDATE) return onlReject("läuft schon", 409);
  if (!onlStart(true)) return onlReject(onl.err, 500);
  sendJson(onlJson());
}

void handleUpdateUpload() {
  HTTPUpload& up = server.upload();
  if (up.status == UPLOAD_FILE_START) {
    updErr = ""; updOk = false; updPct = 0; updDone = 0;
    updSize = server.hasArg("size") ? server.arg("size").toInt() : 0;
    if (!originOk()) { updErr = "fremde Webseite"; return; }
    if (onl.st == ON_LOAD || onl.st == ON_DONE) { updErr = "Online-Update läuft gerade"; return; }
    if (!webAuthed()) { updErr = "Nicht angemeldet"; return; }
    mode = M_UPDATE; quietScreen = false;
    if (!updPwOk()) { updErr = "Falsches Passwort"; return; }
    if (!otaPossible()) { updErr = "Kein Update-Bereich: einmal per USB mit 'Minimal SPIFFS (1.9MB APP with OTA/128KB SPIFFS)' flashen"; return; }
    plog("[Update] Start: %s (%lu Bytes)\n", up.filename.c_str(), (unsigned long)updSize);
    if (!Update.begin(updSize ? updSize : UPDATE_SIZE_UNKNOWN, U_FLASH)) {
      updErr = Update.errorString();
      if (Update.getError() == UPDATE_ERROR_NO_PARTITION) updErr = "Kein Update-Bereich (Partitionsschema)";
      else if (Update.getError() == UPDATE_ERROR_SIZE) updErr = "Datei zu groß für den Update-Bereich";
    }
    updateScreenNow();
  } else if (up.status == UPLOAD_FILE_WRITE) {
    if (updErr.length()) return;
    if (updDone == 0) {                                   // Erste Bytes prüfen: ESP32-C3-App-Image?
      const char* e = imageError(up.buf, up.currentSize);
      if (e) { updErr = e; Update.abort(); updateScreenNow(); return; }
    }
    if (Update.write(up.buf, up.currentSize) != up.currentSize) { updErr = Update.errorString(); updateScreenNow(); return; }
    updDone += up.currentSize;
    uint8_t pct = updSize ? min<uint32_t>(99, updDone * 100ULL / updSize) : 50;
    if (pct != updPct) { updPct = pct; updateScreenNow(); }
  } else if (onl.st == ON_LOAD || onl.st == ON_DONE) {    // Upload während eines Online-Updates: nichts anfassen
  } else if (up.status == UPLOAD_FILE_END) {
    if (!updErr.length()) {
      if (Update.end(true)) { updOk = true; updPct = 100; plog("[Update] OK, %lu Bytes\n", (unsigned long)updDone); }
      else updErr = Update.errorString();
    }
    updateScreenNow();
  } else if (up.status == UPLOAD_FILE_ABORTED) {
    Update.abort();
    updErr = "abgebrochen";
    updateScreenNow();
  }
}

void handleUpdateDone() {
  if (onl.st == ON_LOAD || onl.st == ON_DONE) { sendJson("{\"ok\":false,\"err\":\"Online-Update läuft gerade\"}", 409); return; }
  if (updOk) {
    sendJson("{\"ok\":true}");
    restartAt = millis() + 1500;
  } else {
    sendJson("{\"ok\":false,\"err\":\"" + jsonEsc(updErr.length() ? updErr : String("unbekannter Fehler")) + "\"}", 400);
    showMsg("Update fehlgeschlagen", updErr, "", 5000);
    perr("[Update] fehlgeschlagen: %s", updErr.length() ? updErr.c_str() : "unbekannt");
  }
}

void startArduinoOta() {
  if (otaStarted || !otaPossible()) return;
  ArduinoOTA.setHostname(cfg.host.c_str());
  ArduinoOTA.setMdnsEnabled(false);                       // mDNS machen wir selbst (s. startMdns)
  if (otaPw().length()) ArduinoOTA.setPassword(otaPw().c_str());
  ArduinoOTA.onStart([]() { mode = M_UPDATE; updErr = ""; updOk = false; updPct = 0; updateScreenNow(); });
  ArduinoOTA.onProgress([](unsigned int p, unsigned int t) {
    uint8_t pct = t ? p * 100ULL / t : 0;
    if (pct != updPct) { updPct = pct; updateScreenNow(); }
  });
  ArduinoOTA.onEnd([]() { updOk = true; updPct = 100; updateScreenNow(); });
  ArduinoOTA.onError([](ota_error_t e) { updErr = "OTA-Fehler " + String((int)e); perr("[Update] Arduino-OTA-Fehler %d", (int)e); updateScreenNow(); restartAt = millis() + 4000; });
  ArduinoOTA.begin();
  otaStarted = true;
  plog("[OTA] bereit: %s.local:3232\n", cfg.host.c_str());
}

void startMdns() {
  MDNS.end();
  if (MDNS.begin(cfg.host.c_str())) {
    MDNS.addService("http", "tcp", 80);
    if (otaPossible()) MDNS.enableArduino(3232, otaPw().length() > 0);   // Netzwerk-Port in der Arduino IDE
    mdnsStarted = true;
    plog("[mDNS] http://%s.local\n", cfg.host.c_str());
  }
  startArduinoOta();
}

bool setOledChoice(int v);
void startPortal() {
  if (portalActive) return;
  plog("[WLAN] Starte Setup-Portal");
  if (!wifiOk()) { WiFi.setAutoReconnect(false); WiFi.disconnect(); }   // ständige Verbindungsversuche stören das Setup-WLAN
  WiFi.mode(WIFI_AP_STA);
  if (strlen(AP_PASS) >= 8) WiFi.softAP(AP_SSID, AP_PASS); else WiFi.softAP(AP_SSID);
#if WIFI_TXPOWER_FIX
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
#endif
  delay(100);
  dns.setErrorReplyCode(DNSReplyCode::NoError);
  dns.start(53, "*", WiFi.softAPIP());
  portalActive = true;
  portalSince = millis();
  mode = M_PORTAL;
  quietScreen = false;
  playNotes(SND_NOTIFY, 3);
  vibrate(150);
}

void stopPortal() {
  if (!portalActive) return;
  dns.stop();
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_STA);
  portalActive = false;
  WiFi.setAutoReconnect(true);
  if (cfg.ssid.length()) WiFi.begin(cfg.ssid.c_str(), cfg.pass.c_str());
  setEmotion(E_NEUTRAL, 0);
}

void drawPortal() {
  d->setFont(u8g2_font_helvB08_tf);
  drawCentered("WLAN-Setup", 9);
  d->drawHLine(0, 12, 128);
  d->setFont(u8g2_font_helvR08_tf);
  d->drawUTF8(0, 25, "1. Verbinden mit WLAN:");
  d->setFont(u8g2_font_helvB08_tf);
  drawCentered(AP_SSID, 37);
  d->setFont(u8g2_font_helvR08_tf);
  d->drawUTF8(0, 50, "2. Im Browser öffnen:");
  d->setFont(u8g2_font_helvB08_tf);
  drawCentered(WiFi.softAPIP().toString().c_str(), 62);
}

void wifiPrepare();
void wifiBegin();
void wifiSetPower(bool safe);
void wifiMarkProven() {
  if (cfg.wifiProven) return;
  cfg.wifiProven = true;
  prefs.begin("teddybuddy", false); prefs.putBool("wifiOk", true); prefs.end();
}

bool connectWifi() {
  if (!cfg.ssid.length()) return false;
  WiFi.mode(WIFI_STA);
  wifiPrepare();
  wifiBegin();
  uint32_t t0 = millis();
  uint8_t dots = 0;
  while (!wifiOk() && millis() - t0 < WIFI_CONNECT_TIMEOUT) {
    d->clearBuffer();
    d->setFont(u8g2_font_helvB10_tf);
    drawCentered("Verbinde WLAN", 24);
    d->setFont(u8g2_font_helvR08_tf);
    drawCentered(cfg.ssid.c_str(), 40);
    for (int i = 0; i < 3; i++) {
      if (i == dots % 3) d->drawDisc(56 + i * 8, 54, 2); else d->drawCircle(56 + i * 8, 54, 2);
    }
    d->sendBuffer();
    dots++;
    if (dots == 30) wifiSetPower(true);                  // nach 7,5 s: verträgt das Board die höhere Leistung nicht?
    delay(250);
  }
  return wifiOk();
}

// =====================================================================
//  WLAN-Wächter
//  Die eingebaute Auto-Neuverbindung des ESP32 bleibt manchmal hängen (z. B. nach
//  Router-Neustart, DSL-Zwangstrennung, Kanalwechsel) oder er hält sich für verbunden,
//  obwohl nichts mehr geht. Darum in Stufen:
//   1. 10 s nach dem Abbruch: selbst neu verbinden (alle 15–60 s wiederholen)
//   2. jeder 4. Versuch: WLAN-Treiber komplett aus- und wieder einschalten
//   3. "verbunden", aber DNS geht 3x nicht: Verbindung bewusst neu aufbauen
//   4. nach WIFI_RESTART_AFTER_MS ohne Verbindung: Neustart des ESP32
// =====================================================================
#ifndef WIFI_RESTART_AFTER_MS
#define WIFI_RESTART_AFTER_MS (20UL * 60UL * 1000UL)
#endif
uint32_t wifiLostSince = 0, wifiLastTry = 0, wifiReconnects = 0;
uint8_t  wifiTries = 0;
volatile bool    wifiForce = false;       // vom DNS-Check gesetzt
volatile uint8_t dnsFails = 0;
volatile int     wifiLastReason = 0;
bool     wifiHardReset = false;

int8_t wifiLastRssi = 0;                  // Signal kurz vor einem Abbruch

// Abbruchgrund in Klartext
const char* wifiReasonText(int r) {
  switch (r) {
    case 2: case 15: case 202: case 204: return "Passwort falsch?";
    case 4:   return "wegen Funkstille getrennt";
    case 8:   return "Verbindung beendet";
    case 200: return "Router nicht zu hören";
    case 201: return "WLAN nicht gefunden";
    case 203: case 205: return "Aufbau gescheitert";
    default:  return "sonstiges";
  }
}

// Sendeleistung: 0 = niedrig (8,5 dBm, verträgt jedes Board), 1 = mittel, 2 = hoch.
// Kommt damit keine Verbindung zustande, wird vorübergehend wieder niedrig gesendet.
void wifiSetPower(bool safe) {
#if WIFI_TXPOWER_FIX
  WiFi.setTxPower(safe || cfg.txPow == 0 ? WIFI_POWER_8_5dBm : cfg.txPow == 1 ? WIFI_POWER_13dBm : WIFI_POWER_19_5dBm);
#endif
}

void wifiPrepare() {
  WiFi.setScanMethod(WIFI_ALL_CHANNEL_SCAN);              // mehrere Router/Repeater mit gleichem Namen:
  WiFi.setSortMethod(WIFI_CONNECT_AP_BY_SIGNAL);          // den stärksten nehmen, nicht den ersten
  WiFi.setHostname(cfg.host.c_str());
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(false);                   // Modem-Schlaf aus: stabiler und schneller erreichbar
}

void wifiBegin() {
  WiFi.begin(cfg.ssid.c_str(), cfg.pass.c_str());
  wifiSetPower(wifiTries >= 2);
}

bool wifiReallyOk() {
  return wifiOk() && WiFi.localIP() != IPAddress(0, 0, 0, 0);
}

void wifiWatchdog() {
  if (portalActive || !cfg.ssid.length() || mode == M_UPDATE) return;
  uint32_t now = millis();
  if (wifiForce) {                        // verbunden, aber tot -> neu aufbauen
    wifiForce = false;
    pwarn("[WLAN] verbunden, aber kein Netz (DNS) - baue neu auf");
    WiFi.disconnect(false);
    wifiLostSince = now - 10001;
    wifiLastTry = 0;
  }
  if (wifiReallyOk() && wifiLostSince == 0) {
    static uint32_t lastR = 0;
    if (since(lastR) > 3000) { lastR = now; int v = WiFi.RSSI(); if (v < 0) wifiLastRssi = v; }
    wifiTries = 0; return;
  }
  if (wifiReallyOk()) {                   // gerade wieder verbunden
    wifiLastRssi = WiFi.RSSI();
    pnote("[WLAN] wieder verbunden nach %s (Signal %d dBm, Kanal %d)", durText((now - wifiLostSince) / 1000).c_str(), wifiLastRssi, (int)WiFi.channel());
    wifiLostSince = 0; wifiTries = 0;
    return;
  }
  if (!wifiLostSince) { wifiLostSince = now; errs.wifi++; pwarn("[WLAN] weg: %s (%d, zuletzt %d dBm)", wifiReasonText(wifiLastReason), wifiLastReason, wifiLastRssi); return; }
  uint32_t lost = now - wifiLostSince;
  if (lost > WIFI_RESTART_AFTER_MS) {
    perr("[WLAN] seit langem keine Verbindung - Neustart");
    delay(100);
    safeRestart();
  }
  if (lost < 10000) return;               // erst der eingebauten Neuverbindung eine Chance geben
  uint32_t interval = min<uint32_t>(60000, 15000 + wifiTries * 5000);
  if (wifiLastTry && now - wifiLastTry < interval) return;
  wifiLastTry = now;
  wifiTries++;
  wifiReconnects++;
  if (wifiTries % 4 == 0) {               // Treiber hängt? komplett neu starten
    pwarn("[WLAN] seit %s ohne Verbindung, %d Versuche - Funkmodul neu starten", durText(lost / 1000).c_str(), (int)wifiTries);
    WiFi.disconnect(true);
    WiFi.mode(WIFI_OFF);
    delay(300);
    WiFi.mode(WIFI_STA);
    wifiPrepare();
    wifiHardReset = true;
  } else {
    plog("[WLAN] Neuverbindung, Versuch %u\n", wifiTries);
    WiFi.disconnect(false);
    delay(50);
  }
  wifiBegin();
}

// ---- nach erfolgreicher Neuverbindung ----
void wifiOnReconnected() {
  if (wifiHardReset) {                    // nach Treiber-Reset Dienste sauber neu starten
    wifiHardReset = false;
    server.close();
    server.begin();
    if (otaStarted) { ArduinoOTA.end(); otaStarted = false; }
  }
  wifiMarkProven();
  startMdns();                            // startet auch Arduino-OTA neu
  wxForce = true;
  dnsFails = 0;
}

// =====================================================================
//  Web-Server / API
// =====================================================================
void sendJson(const String& s, int code) { server.send(code, "application/json", s); }
void sendOk() { sendJson("{\"ok\":true}"); }

bool isPortalRequest() {
  return portalActive && server.client().localIP() == WiFi.softAPIP();
}

void handleRoot() {
  if (isPortalRequest() || !cfg.ssid.length()) server.send_P(200, "text/html", PORTAL_HTML);
  else server.send_P(200, "text/html", DASH_HTML);
}

void handleNotFound() {
  if (portalActive) {   // Captive-Portal: alles auf die Setup-Seite umleiten
    server.sendHeader("Location", String("http://") + WiFi.softAPIP().toString() + "/", true);
    server.send(302, "text/plain", "");
    return;
  }
  server.send(404, "text/plain", "Nicht gefunden");
}

void handleStatus() {
  String j; j.reserve(640);
  j += "{\"name\":\"" DEVICE_NAME "\",\"fw\":\"" FW_VERSION "\"";
  j += ",\"host\":\"" + jsonEsc(cfg.host) + "\"";
  j += ",\"ip\":\"" + (wifiOk() ? WiFi.localIP().toString() : (portalActive ? WiFi.softAPIP().toString() : String("-"))) + "\"";
  j += ",\"ssid\":\"" + (wifiOk() ? jsonEsc(WiFi.SSID()) : String("")) + "\"";
  j += ",\"rssi\":" + String(wifiOk() ? WiFi.RSSI() : 0);
  j += ",\"mode\":\"" + String(MODE_NAMES[mode]) + "\"";
  j += ",\"emotion\":\"" + String(EMO_NAMES[emo]) + "\"";
  j += ",\"portal\":" + String(portalActive ? "true" : "false");
  j += ",\"quiet\":" + String(quietNow ? "true" : "false");
  j += ",\"quiet_mode\":\"" + String(quietOverride < 0 ? "auto" : quietOverride ? "on" : "off") + "\"";
  j += ",\"cycle\":" + String(cfg.cycleMode);
  j += ",\"bright\":" + String(panelLevel);
  j += ",\"oled\":" + String(cfg.oled);
  j += ",\"oled_auto\":" + String(cfg.oledAuto ? "true" : "false") + ",\"oled_ok\":" + String(oledFound ? "true" : "false");
  j += ",\"wifi_fail\":" + String(cfg.ssid.length() && !cfg.wifiProven ? "true" : "false");
  j += ",\"uptime\":" + String(millis() / 1000);
  j += ",\"heap\":" + String(ESP.getFreeHeap());
  j += ",\"ota\":" + String(otaPossible() ? "true" : "false");
  j += ",\"wifi_reconnects\":" + String(wifiReconnects);
  j += ",\"wifi_reason\":" + String((int)wifiLastReason);
  j += ",\"part\":\"" + String(runningPartition()) + "\"";
  j += ",\"new_fw\":\"" + String(onlNewer() ? onl.ver : "") + "\"";
  j += ",\"upd_pw\":" + String(cfg.updPw.length() ? "true" : "false");
  j += ",\"web_pw\":" + String(cfg.webPw.length() ? "true" : "false");
  j += ",\"oled_heals\":" + String((unsigned long)oledHeals);
  j += ",\"warn\":" + String(bootWarn) + ",\"errors\":" + String(bootErr) + ",\"err_saved\":" + String(errs.count);
  j += ",\"city\":\"" + jsonEsc(cfg.city) + "\"";
  j += ",\"ringing\":\"" + String(ringKind == 1 ? "alarm" : ringKind == 2 ? "event" : "") + "\"";
  j += ",\"ring_test\":" + String(ringing() && ringTest ? "true" : "false");
  j += ",\"next_alarm\":\"" + nextAlarmText() + "\"";
  if (timeValid()) {
    char b[24]; time_t t = time(nullptr); struct tm tm; localtime_r(&t, &tm);
    strftime(b, sizeof(b), "%d.%m.%Y %H:%M:%S", &tm);
    j += ",\"time\":\"" + String(b) + "\"";
  } else j += ",\"time\":null";
  if (wxValid) {
    j += ",\"wx\":{\"temp\":" + String((float)wxTemp, 1) + ",\"code\":" + String((int)wxCode) +
         ",\"hum\":" + String((int)wxHum) + ",\"wind\":" + String((float)wxWind, 1) +
         ",\"text\":\"" + String(wxText(wxCode)) + "\"}";
  } else j += ",\"wx\":null";
  FcDay f[4]; int fn = fcGet(f, 4);
  int ft = cfg.festMode ? festToday() : -1;
  j += ",\"fest\":\"" + String(ft >= 0 ? FEST_DEF[ft].name : "") + "\"";
  j += ",\"forecast\":[";
  for (int i = 0; i < fn; i++) {
    if (i) j += ",";
    j += "{\"day\":\"" + String(fcDayName(f[i].day)) + "\",\"code\":" + String(f[i].code) + ",\"text\":\"" + String(wxText(f[i].code)) +
         "\",\"max\":" + String(f[i].hi) + ",\"min\":" + String(f[i].lo) + ",\"rain\":" + (f[i].rain < 0 ? String("null") : String(f[i].rain)) + "}";
  }
  j += "]";
  j += "}";
  sendJson(j);
}

void handleGetSettings() {
  String j; j.reserve(700);
  auto B = [](bool v) { return v ? "true" : "false"; };
  char hm[8];
  j += "{\"ssid\":\"" + jsonEsc(cfg.ssid) + "\"";
  j += ",\"web_pw\":" + String(cfg.webPw.length() ? "true" : "false");
  j += ",\"host\":\"" + jsonEsc(cfg.host) + "\"";
  j += ",\"city\":\"" + jsonEsc(cfg.city) + "\"";
  j += ",\"tz\":\"" + jsonEsc(cfg.tz) + "\"";
  j += ",\"oled\":" + String(cfg.oledAuto ? 2 : cfg.oled);
  j += ",\"tx_pow\":" + String(cfg.txPow);
  j += ",\"upd_auto\":" + String(B(cfg.updAuto));
  j += ",\"flip\":" + String(B(cfg.flip));
  j += ",\"bright\":" + String(cfg.bright);
  j += ",\"quiet_on\":" + String(B(cfg.quietOn));
  snprintf(hm, sizeof(hm), "%02u:%02u", cfg.quietFrom / 60, cfg.quietFrom % 60);
  j += ",\"quiet_from\":\"" + String(hm) + "\"";
  snprintf(hm, sizeof(hm), "%02u:%02u", cfg.quietTo / 60, cfg.quietTo % 60);
  j += ",\"quiet_to\":\"" + String(hm) + "\"";
  j += ",\"quiet_bright\":" + String(cfg.quietBright);
  j += ",\"quiet_mute\":" + String(B(cfg.quietMute));
  j += ",\"quiet_novibe\":" + String(B(cfg.quietNoVibe));
  j += ",\"quiet_disp\":" + String(cfg.quietDisp);
  j += ",\"lat\":" + String(cfg.lat, 4);
  j += ",\"lon\":" + String(cfg.lon, 4);
  j += ",\"sl_weather\":" + String(B(cfg.slWeather));
  j += ",\"fest_mode\":" + String(cfg.festMode) + ",\"fest\":\"" + festString() + "\"";
  j += ",\"sl_forecast\":" + String(B(cfg.slForecast));
  j += ",\"sl_clock\":" + String(B(cfg.slClock));
  j += ",\"sl_wifi\":" + String(B(cfg.slWifi));
  j += ",\"sl_ip\":" + String(B(cfg.slIp));
  j += ",\"sl_fw\":" + String(B(cfg.slFw));
  j += ",\"lock_info\":" + String(B(cfg.lockInfo));
  j += ",\"info_auto\":" + String(cfg.infoAuto);
  j += ",\"sound\":" + String(B(cfg.sound));
  j += ",\"vibe\":" + String(B(cfg.vibe));
  j += ",\"pac_sound\":" + String(B(cfg.pacSound));
  j += ",\"clock_style\":" + String(cfg.clockStyle);
  j += ",\"shake_on\":" + String(B(cfg.shakeOn));
  j += ",\"shake_sens\":" + String(cfg.shakeSens);
  j += ",\"cycle_mode\":" + String(cfg.cycleMode);
  j += ",\"cycle_order\":" + String(cfg.cycleOrder);
  j += ",\"cycle_sec\":" + String(cfg.cycleSec);
  j += ",\"emo_mask\":" + String((unsigned long)cfg.emoMask);
  j += ",\"mq_speed\":" + String(cfg.mqSpeed);
  j += ",\"sleep_min\":" + String(cfg.sleepMin);
  j += ",\"alarm_max\":" + String(cfg.alarmMax);
  j += ",\"ev_quiet\":" + String(B(cfg.evQuiet));
  j += ",\"sl_events\":" + String(B(cfg.slEvents));
  j += ",\"sp_on\":" + String(B(cfg.spOn));
  snprintf(hm, sizeof(hm), "%02u:%02u", cfg.spFrom / 60, cfg.spFrom % 60);
  j += ",\"sp_from\":\"" + String(hm) + "\"";
  snprintf(hm, sizeof(hm), "%02u:%02u", cfg.spTo / 60, cfg.spTo % 60);
  j += ",\"sp_to\":\"" + String(hm) + "\"";
  j += ",\"sp_every\":" + String(cfg.spEvery);
  j += ",\"sp_mode\":" + String(cfg.spMode);
  j += ",\"sl_spruch\":" + String(B(cfg.slSpruch));
  j += ",\"sl_fuel\":" + String(B(cfg.slFuel));
  j += ",\"fuel_rad\":" + String(cfg.fuelRad, 0);
  j += ",\"fuel_key_set\":" + String(cfg.fuelKey.length() ? "true" : "false");
  j += ",\"fuel_key_end\":\"" + (cfg.fuelKey.length() >= 4 ? cfg.fuelKey.substring(cfg.fuelKey.length() - 4) : String("")) + "\"";
  j += ",\"sp_list\":\"" + jsonEsc(cfg.spList) + "\"}";
  sendJson(j);
}

uint16_t parseHM(const String& s, uint16_t def) {   // "22:30" -> Minuten
  int c = s.indexOf(':');
  if (c < 1) return def;
  int h = s.substring(0, c).toInt(), m = s.substring(c + 1).toInt();
  if (h < 0 || h > 23 || m < 0 || m > 59) return def;
  return h * 60 + m;
}

bool argBool(const char* k, bool& v) {
  if (!server.hasArg(k)) return false;
  String a = server.arg(k);
  v = (a == "1" || a == "true" || a == "on");
  return true;
}

// 0 = 0,96", 1 = 1,3", 2 = automatisch erkennen. true = geändert (Neustart nötig)
bool setOledChoice(int v) {
  bool a = v == 2; uint8_t o = a ? cfg.oled : v == 1 ? 1 : 0;
  bool ch = a != cfg.oledAuto || o != cfg.oled;
  cfg.oledAuto = a; cfg.oled = o;
  return ch;
}

// Besondere Tage: Liste mit dem laufenden bzw. nächsten Zeitraum; ?show=N zeigt ein Gesicht 20 s lang
String dayText(int32_t day) {
  time_t t = (time_t)day * 86400; struct tm tm; gmtime_r(&t, &tm);
  char b[12]; snprintf(b, sizeof(b), "%02d.%02d.%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
  return b;
}
void handleFest() {
  if (server.hasArg("show")) {
    int i = server.arg("show").toInt();
    if (i < 0 || i >= FE_COUNT) { sendJson("{\"ok\":false,\"err\":\"unbekannt\"}", 400); return; }
    setEmotion(E_NEUTRAL, 0);
    festPreview = i; festPreviewUntil = millis() + 20000;
    sendOk();
    return;
  }
  int32_t today = fcToday(); int year = 0;
  if (today) { time_t t = time(nullptr); struct tm tm; localtime_r(&t, &tm); year = tm.tm_year + 1900; }
  String j = "{\"ok\":true,\"mode\":" + String(cfg.festMode) + ",\"today\":" + String(festToday()) + ",\"days\":[";
  for (int i = 0; i < FE_COUNT; i++) {
    const FestCfg& c = festCfg[i];
    if (i) j += ",";
    j += "{\"name\":\"" + String(FEST_DEF[i].name) + "\",\"en\":" + (c.en ? "true" : "false") + ",\"auto\":" + (FEST_DEF[i].movable ? "true" : "false");
    j += ",\"from\":" + String(c.m1 * 100 + c.d1) + ",\"to\":" + String(c.m2 * 100 + c.d2);
    int32_t a = 0, b = 0;
    if (year) for (int y = year - 1; y <= year + 1; y++) if (festRange(i, y, a, b) && b >= today) {
      j += ",\"next\":\"" + (a == b ? dayText(a) : dayText(a) + " – " + dayText(b)) + "\"";
      break;
    }
    j += "}";
  }
  j += "]}";
  sendJson(j);
}

void handleSaveSettings() {
  bool restart = false, mdnsChange = false;
  if (server.hasArg("fest") && !festParse(server.arg("fest"))) { sendJson("{\"ok\":false,\"err\":\"Besondere Tage: Datum ungültig\"}", 400); return; }
  if (server.hasArg("host")) {
    String h = sanitizeHost(server.arg("host"));
    if (h != cfg.host) { cfg.host = h; mdnsChange = true; }
  }
  if (server.hasArg("oled")) {
    if (setOledChoice(server.arg("oled").toInt())) restart = true;
  }
  argBool("upd_auto", cfg.updAuto);
  if (server.hasArg("tx_pow")) { cfg.txPow = constrain(server.arg("tx_pow").toInt(), 0, 2); wifiSetPower(false); }
  if (argBool("flip", cfg.flip)) d->setFlipMode(cfg.flip ? 1 : 0);
  if (server.hasArg("bright")) cfg.bright = constrain(server.arg("bright").toInt(), 1, 100);
  argBool("quiet_on", cfg.quietOn);
  if (server.hasArg("quiet_from")) cfg.quietFrom = parseHM(server.arg("quiet_from"), cfg.quietFrom);
  if (server.hasArg("quiet_to"))   cfg.quietTo   = parseHM(server.arg("quiet_to"), cfg.quietTo);
  if (server.hasArg("quiet_bright")) cfg.quietBright = constrain(server.arg("quiet_bright").toInt(), 1, 100);
  argBool("quiet_mute", cfg.quietMute);
  argBool("quiet_novibe", cfg.quietNoVibe);
  if (server.hasArg("quiet_disp")) cfg.quietDisp = constrain(server.arg("quiet_disp").toInt(), 0, 3);
  if (server.hasArg("city")) { cfg.city = server.arg("city"); cfg.city.trim(); if (cfg.city.length() > 32) cfg.city = cfg.city.substring(0, 32); }
  bool locChange = false;
  if (server.hasArg("lat")) { float v = server.arg("lat").toFloat(); if (v >= -90 && v <= 90 && v != cfg.lat) { cfg.lat = v; locChange = true; } }
  if (server.hasArg("lon")) { float v = server.arg("lon").toFloat(); if (v >= -180 && v <= 180 && v != cfg.lon) { cfg.lon = v; locChange = true; } }
  if (server.hasArg("tz") && server.arg("tz").length() && server.arg("tz") != "custom") {
    String tz = server.arg("tz"); tz.trim();
    if (tz != cfg.tz && tz.length() < 64) { cfg.tz = tz; setenv("TZ", cfg.tz.c_str(), 1); tzset(); pcLastDraw = 0; }
  }
  argBool("sl_weather", cfg.slWeather);
  argBool("sl_forecast", cfg.slForecast);
  if (server.hasArg("fest_mode")) cfg.festMode = constrain(server.arg("fest_mode").toInt(), 0, 2);
  argBool("sl_clock", cfg.slClock);
  argBool("sl_wifi", cfg.slWifi);
  argBool("sl_ip", cfg.slIp);
  argBool("sl_fw", cfg.slFw);
  argBool("lock_info", cfg.lockInfo);
  const uint32_t spOld = (cfg.spOn ? 1u << 31 : 0) | cfg.spFrom << 19 | cfg.spTo << 8 | cfg.spEvery;
  argBool("sp_on", cfg.spOn);
  if (server.hasArg("sp_from")) cfg.spFrom = parseHM(server.arg("sp_from"), cfg.spFrom);
  if (server.hasArg("sp_to"))   cfg.spTo   = parseHM(server.arg("sp_to"), cfg.spTo);
  if (server.hasArg("sp_every")) cfg.spEvery = constrain(server.arg("sp_every").toInt(), 0, 240);
  if (spOld != ((cfg.spOn ? 1u << 31 : 0) | cfg.spFrom << 19 | cfg.spTo << 8 | cfg.spEvery)) spReset();   // neue Zeiten gelten sofort
  if (server.hasArg("sp_mode")) { cfg.spMode = constrain(server.arg("sp_mode").toInt(), 0, 2); spCurDay = 0; }
  if (server.hasArg("sp_list")) {
    String l = server.arg("sp_list");
    l.replace("\r", "");
    if (l.length() > SP_LIST_MAX) l = l.substring(0, SP_LIST_MAX);
    cfg.spList = l;
  }
  if (server.hasArg("info_auto")) cfg.infoAuto = constrain(server.arg("info_auto").toInt(), 0, 120);
  argBool("sound", cfg.sound);
  argBool("vibe", cfg.vibe);
  argBool("pac_sound", cfg.pacSound);
  if (server.hasArg("clock_style")) { cfg.clockStyle = constrain(server.arg("clock_style").toInt(), 0, CS_COUNT - 1); ckPreview = -1; }
  argBool("shake_on", cfg.shakeOn);
  if (server.hasArg("shake_sens")) cfg.shakeSens = constrain(server.arg("shake_sens").toInt(), 1, 5);
  if (server.hasArg("cycle_mode"))  { cfg.cycleMode = constrain(server.arg("cycle_mode").toInt(), 0, 2); cycleLast = 0; }
  if (server.hasArg("cycle_order")) cfg.cycleOrder = server.arg("cycle_order").toInt() ? 1 : 0;
  if (server.hasArg("cycle_sec"))   cfg.cycleSec = constrain(server.arg("cycle_sec").toInt(), 2, 60);
  if (server.hasArg("emo_mask"))    cfg.emoMask = strtoul(server.arg("emo_mask").c_str(), nullptr, 10);
  if (server.hasArg("mq_speed")) cfg.mqSpeed = constrain(server.arg("mq_speed").toInt(), 1, 10);
  if (server.hasArg("sleep_min")) cfg.sleepMin = constrain(server.arg("sleep_min").toInt(), 0, 240);
  if (server.hasArg("alarm_max")) cfg.alarmMax = constrain(server.arg("alarm_max").toInt(), 1, 60);
  argBool("ev_quiet", cfg.evQuiet);
  argBool("sl_events", cfg.slEvents);
  argBool("sl_spruch", cfg.slSpruch);
  argBool("sl_fuel", cfg.slFuel);
  if (server.hasArg("fuel_rad")) { float r = constrain(server.arg("fuel_rad").toFloat(), 1.0f, 25.0f); if (r != cfg.fuelRad) { cfg.fuelRad = r; locChange = true; } }
  if (server.hasArg("fuel_key")) {                     // leer = unverändert, "-" = löschen
    String k = server.arg("fuel_key"); k.trim();
    if (k == "-") { cfg.fuelKey = ""; fuelReset(); }
    else if (k.length() >= 8 && k.length() <= 64 && k != cfg.fuelKey) { cfg.fuelKey = k; locChange = true; }
  }
  if (server.hasArg("upd_pw")) {                          // leer = kein Passwort
    String pw = server.arg("upd_pw");
    if (pw.length() > 32) pw = pw.substring(0, 32);
    if (pw != cfg.updPw) { cfg.updPw = pw; otaPwChanged(); }
  }
  saveSettings();
  plog("[Einstellungen] gespeichert (%d Felder)", server.args());
  if (locChange) { portENTER_CRITICAL(&fcMux); fcCount = 0; portEXIT_CRITICAL(&fcMux); wxValid = false; wxForce = true; fuelReset(); }
  if (mode == M_INFO) { buildSlides(); slideIdx = 0; }
  if (mdnsChange && wifiOk() && !restart) startMdns();
  sendJson(String("{\"ok\":true,\"restart\":") + (restart ? "true" : "false") + ",\"host\":\"" + jsonEsc(cfg.host) + "\"}");
  if (restart) restartAt = millis() + 800;
}

void handleScan() {
  int n = WiFi.scanComplete();
  if (n == WIFI_SCAN_FAILED) { WiFi.scanNetworks(true); sendJson("{\"status\":\"scanning\"}"); return; }
  if (n == WIFI_SCAN_RUNNING) { sendJson("{\"status\":\"scanning\"}"); return; }
  String j = "{\"status\":\"done\",\"networks\":[";
  bool first = true;
  for (int i = 0; i < n; i++) {
    String s = WiFi.SSID(i);
    if (!s.length()) continue;
    bool dup = false;
    for (int k = 0; k < i; k++) if (WiFi.SSID(k) == s) { dup = true; break; }
    if (dup) continue;
    if (!first) j += ",";
    first = false;
    j += "{\"ssid\":\"" + jsonEsc(s) + "\",\"rssi\":" + String(WiFi.RSSI(i)) +
         ",\"open\":" + (WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? "true" : "false") + "}";
  }
  j += "]}";
  WiFi.scanDelete();
  sendJson(j);
}

void handleWifiSave() {
  String ssid = server.arg("ssid"); ssid.trim();
  if (!ssid.length() || ssid.length() > 32) { sendJson("{\"ok\":false,\"err\":\"SSID fehlt\"}", 400); return; }
  String pass = server.arg("pass");
  if (pass.length() && pass.length() < 8) { sendJson("{\"ok\":false,\"err\":\"Passwort muss mind. 8 Zeichen haben\"}", 400); return; }
  cfg.ssid = ssid;
  cfg.pass = pass;
  cfg.wifiProven = false;
  if (server.hasArg("host")) cfg.host = sanitizeHost(server.arg("host"));
  if (server.hasArg("oled")) setOledChoice(server.arg("oled").toInt());
  String wp = server.arg("webpw");
  if (wp.length() && (wp.length() < 4 || wp.length() > 32)) { sendJson("{\"ok\":false,\"err\":\"Dashboard-Passwort: 4 bis 32 Zeichen\"}", 400); return; }
  if (wp.length()) cfg.webPw = wp;                       // leer = unverändert (bei Ersteinrichtung: keins)
  else if (server.arg("webpw_clear") == "1") cfg.webPw = "";
  saveSettings();
  sendJson("{\"ok\":true,\"host\":\"" + jsonEsc(cfg.host) + "\"}");
  showMsg("Gespeichert", "Neustart...", cfg.ssid, 5000);
  restartAt = millis() + 1500;
}


// ---- API: Wecker & Termine ----
int argEmotion(int def) {
  if (!server.hasArg("emo")) return def;
  String a = server.arg("emo");
  if (a.length() && isDigit(a[0])) { int v = a.toInt(); return v >= 0 && v < E_COUNT ? v : def; }
  int e = parseEmotion(a);
  return e < 0 ? def : e;
}

int argInt(const char* k, int def, int lo, int hi) {
  if (!server.hasArg(k)) return def;
  return constrain((int)server.arg(k).toInt(), lo, hi);
}

void handlePlans() {
  String j; j.reserve(2600);
  time_t now = timeValid() ? time(nullptr) : 0;
  char b[16];
  j += "{\"time_ok\":" + String(now ? "true" : "false");
  j += ",\"max_alarms\":" + String(MAX_ALARMS) + ",\"max_events\":" + String(MAX_EVENTS);
  j += ",\"ringing\":\"" + String(ringKind == 1 ? "alarm" : ringKind == 2 ? "event" : "") + "\"";
  j += ",\"ring_label\":\"" + jsonEsc(ringLabel) + "\"";
  j += ",\"ring_test\":" + String(ringing() && ringTest ? "true" : "false");
  j += ",\"snooze\":\"";
  if (snoozeAt) { struct tm lt; localtime_r(&snoozeAt, &lt); snprintf(b, sizeof(b), "%02d:%02d", lt.tm_hour, lt.tm_min); j += b; }
  j += "\",\"snooze_idx\":" + String(snoozeAt ? snoozeIdx : -1);
  j += ",\"sounds\":[";
  for (uint8_t i = 0; i < MELODY_COUNT; i++) { if (i) j += ","; j += "\"" + jsonEsc(MELODIES[i].name) + "\""; }
  j += "],\"alarms\":[";
  for (uint8_t i = 0; i < alarmCount; i++) {
    const AlarmEntry& a = alarms[i];
    if (i) j += ",";
    snprintf(b, sizeof(b), "%02u:%02u", a.h, a.m);
    time_t nt = now ? ((snoozeAt && snoozeIdx == i) ? snoozeAt : nextAlarmTime(a, now)) : 0;
    j += "{\"i\":" + String(i) + ",\"en\":" + String(a.en ? "true" : "false") + ",\"time\":\"" + b + "\"";
    j += ",\"days\":" + String(a.days) + ",\"emo\":\"" + EMO_NAMES[a.emo] + "\",\"snd\":" + String(a.snd);
    j += ",\"vibe\":" + String(a.vibe ? "true" : "false") + ",\"snooze\":" + String(a.snooze);
    j += ",\"label\":\"" + jsonEsc(a.label) + "\",\"next\":\"" + (now ? whenText(nt, now) : String("")) + "\"}";
  }
  j += "],\"events\":[";
  for (uint8_t i = 0; i < eventCount; i++) {
    const EventEntry& e = events[i];
    if (i) j += ",";
    char dt[12]; snprintf(dt, sizeof(dt), "%04u-%02u-%02u", e.y, e.mo, e.day);
    snprintf(b, sizeof(b), "%02u:%02u", e.h, e.mi);
    time_t nt = now ? nextEventTime(e, now) : 0;
    j += "{\"i\":" + String(i) + ",\"en\":" + String(e.en ? "true" : "false") + ",\"date\":\"" + dt + "\",\"time\":\"" + b + "\"";
    j += ",\"rep\":" + String(e.rep) + ",\"lead\":" + String(e.lead) + ",\"emo\":\"" + EMO_NAMES[e.emo] + "\"";
    j += ",\"snd\":" + String(e.snd) + ",\"vibe\":" + String(e.vibe ? "true" : "false");
    j += ",\"label\":\"" + jsonEsc(e.label) + "\",\"next\":\"" + (now ? whenText(nt, now) : String("")) + "\"}";
  }
  j += "]}";
  sendJson(j);
}

// Felder aus der Anfrage in einen Wecker übernehmen (i >= 0: bestehenden als Grundlage)
void alarmFromArgs(AlarmEntry& a, int i) {
  if (i >= 0) a = alarms[i];
  else { memset(&a, 0, sizeof(a)); a.en = 1; a.h = 7; a.days = 0x1F; a.emo = E_CUTE; a.snd = 3; a.vibe = 1; a.snooze = 5; }
  if (server.hasArg("time")) { uint16_t hm = parseHM(server.arg("time"), a.h * 60 + a.m); a.h = hm / 60; a.m = hm % 60; }
  bool en = a.en; if (argBool("en", en)) a.en = en;
  a.days = argInt("days", a.days, 0, 127);
  a.emo = argEmotion(a.emo);
  a.snd = argInt("snd", a.snd, 0, MELODY_COUNT - 1);
  bool vb = a.vibe; if (argBool("vibe", vb)) a.vibe = vb;
  a.snooze = argInt("snooze", a.snooze, 0, 30);
  if (server.hasArg("label")) copyLabel(a.label, sizeof(a.label), server.arg("label"));
  sanitizeAlarm(a);
}

void handleAlarmSet() {
  int i = server.hasArg("i") ? server.arg("i").toInt() : -1;
  if (i >= alarmCount) i = -1;
  if (i < 0 && alarmCount >= MAX_ALARMS) { sendJson("{\"ok\":false,\"err\":\"Maximal " + String(MAX_ALARMS) + " Wecker\"}", 400); return; }
  AlarmEntry a;
  alarmFromArgs(a, i);
  if (i >= 0 && ringKind == 1 && ringIdx == i) stopRing(false, true);
  if (i >= 0 && snoozeIdx == i) { snoozeAt = 0; snoozeIdx = -1; }
  if (i < 0) i = alarmCount++;
  alarms[i] = a;
  savePlans();
  sendJson("{\"ok\":true,\"i\":" + String(i) + "}");
}

void handleAlarmDel() {
  int i = server.arg("i").toInt();
  if (!server.hasArg("i") || i < 0 || i >= alarmCount) { sendJson("{\"ok\":false,\"err\":\"unbekannter Wecker\"}", 400); return; }
  if (ringKind == 1) { if (ringIdx == i) stopRing(false, true); else if (ringIdx > i && ringIdx < TEST_ALARM) ringIdx--; }
  if (snoozeIdx == i) { snoozeAt = 0; snoozeIdx = -1; } else if (snoozeIdx > i) snoozeIdx--;
  for (int k = i; k < alarmCount - 1; k++) alarms[k] = alarms[k + 1];
  alarmCount--;
  savePlans();
  sendOk();
}

bool eventFromArgs(EventEntry& e, int i) {       // false = Datum ungültig
  if (i >= 0) e = events[i];
  else {
    memset(&e, 0, sizeof(e)); e.en = 1; e.h = 12; e.emo = E_STAR; e.snd = 2; e.vibe = 1;
    time_t t = time(nullptr); struct tm lt; localtime_r(&t, &lt);
    e.y = lt.tm_year + 1900; e.mo = lt.tm_mon + 1; e.day = lt.tm_mday;
  }
  if (server.hasArg("date")) {                         // JJJJ-MM-TT oder TT.MM.JJJJ
    String dt = server.arg("date"); int y = 0, mo = 0, dd = 0;
    if (sscanf(dt.c_str(), "%d-%d-%d", &y, &mo, &dd) != 3) { if (sscanf(dt.c_str(), "%d.%d.%d", &dd, &mo, &y) != 3) y = 0; }
    if (y < 1900 || y > 2099 || mo < 1 || mo > 12 || dd < 1 || dd > 31) return false;
    e.y = y; e.mo = mo; e.day = dd;
  }
  if (server.hasArg("time")) { uint16_t hm = parseHM(server.arg("time"), e.h * 60 + e.mi); e.h = hm / 60; e.mi = hm % 60; }
  bool en = e.en; if (argBool("en", en)) e.en = en;
  e.rep = argInt("rep", e.rep, 0, 4);
  e.lead = argInt("lead", e.lead, 0, 240);
  e.emo = argEmotion(e.emo);
  e.snd = argInt("snd", e.snd, 0, MELODY_COUNT - 1);
  bool vb = e.vibe; if (argBool("vibe", vb)) e.vibe = vb;
  if (server.hasArg("label")) copyLabel(e.label, sizeof(e.label), server.arg("label"));
  sanitizeEvent(e);
  return true;
}

void handleEventSet() {
  int i = server.hasArg("i") ? server.arg("i").toInt() : -1;
  if (i >= eventCount) i = -1;
  if (i < 0 && eventCount >= MAX_EVENTS) { sendJson("{\"ok\":false,\"err\":\"Maximal " + String(MAX_EVENTS) + " Termine\"}", 400); return; }
  EventEntry e;
  if (!eventFromArgs(e, i)) { sendJson("{\"ok\":false,\"err\":\"Datum ungültig\"}", 400); return; }
  if (i >= 0 && ringKind == 2 && ringIdx == i) stopRing(false, true);
  if (i < 0) i = eventCount++;
  events[i] = e;
  savePlans();
  sendJson("{\"ok\":true,\"i\":" + String(i) + "}");
}

void handleEventDel() {
  int i = server.arg("i").toInt();
  if (!server.hasArg("i") || i < 0 || i >= eventCount) { sendJson("{\"ok\":false,\"err\":\"unbekannter Termin\"}", 400); return; }
  if (ringKind == 2) { if (ringIdx == i) stopRing(false, true); else if (ringIdx > i && ringIdx < TEST_EVENT) ringIdx--; }
  if (pendingEvent == i) pendingEvent = -1; else if (pendingEvent > i) pendingEvent--;
  for (int k = i; k < eventCount - 1; k++) events[k] = events[k + 1];
  eventCount--;
  savePlans();
  sendOk();
}

void clockArgs() {
  if (!server.hasArg("style")) return;
  int v = constrain((int)server.arg("style").toInt(), 0, CS_COUNT - 1);
  if (server.hasArg("save")) { cfg.clockStyle = v; saveSettings(); ckPreview = -1; }
  else ckPreview = v != CS_AUTO ? v : -1;
}

uint32_t argMs(uint32_t def) { return server.hasArg("ms") ? (uint32_t)server.arg("ms").toInt() : def; }

void setupServer() {
#if WEB_CORS
  server.enableCORS(true);
#endif
  static const char* HDR[] = {"Origin"};
  server.collectHeaders(HDR, 1);
  webOn("/", HTTP_GET, handleRoot);
  webOn("/dashboard", HTTP_GET, []() { server.send_P(200, "text/html", DASH_HTML); });
  webOn("/setup", HTTP_GET, []() { server.send_P(200, "text/html", PORTAL_HTML); });
  webOn("/api/status", HTTP_GET, handleStatus);
  webOn("/faces.png", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "max-age=604800");
    server.send_P(200, "image/png", (const char*)FACES_PNG, sizeof(FACES_PNG));
  });
  // Aktuelles Displaybild: 1024 Byte, 8 Zeilen zu je 128 Spalten, Bit 0 = oben
  webOn("/api/screen", HTTP_GET, []() {
    static const uint8_t dark[1024] = {0};
    server.sendHeader("Cache-Control", "no-store");
    server.send_P(200, "application/octet-stream", (const char*)(panelOff ? dark : d->getBufferPtr()), 1024);
  });
  webOn("/api/settings", HTTP_GET, handleGetSettings);
  webOn("/api/settings", HTTP_POST, handleSaveSettings);
  webOn("/api/scan", HTTP_GET, handleScan);
  webOn("/api/wifi", HTTP_POST, handleWifiSave);

  webOn("/api/emotion", []() {
    int e = parseEmotion(server.arg("name"));
    if (e < 0) { sendJson("{\"ok\":false,\"err\":\"unbekannte Emotion\"}", 400); return; }
    setEmotion((Emotion)e, argMs(10000));
    sendOk();
  });
  webOn("/api/testbild", HTTP_POST, []() { showTestImage(); sendOk(); });
  webOn("/api/tap",    []() { gestureTap(); sendOk(); });
  webOn("/api/shake",  []() { onShake(); sendOk(); });
  webOn("/api/rock",   []() { onRock(); sendOk(); });
  webOn("/api/cycle",  []() {                   // ?mode=off|run|idle  [&sec=6] [&order=seq|random]
    String m = server.arg("mode");
    if (m == "off" || m == "0") cfg.cycleMode = 0;
    else if (m == "idle" || m == "2") cfg.cycleMode = 2;
    else if (m.length()) cfg.cycleMode = 1;
    if (server.hasArg("sec")) cfg.cycleSec = constrain(server.arg("sec").toInt(), 2, 60);
    if (server.hasArg("order")) cfg.cycleOrder = server.arg("order") == "random" ? 1 : 0;
    cycleLast = 0;
    if (!cfg.cycleMode && mode == M_FACE) setEmotion(E_NEUTRAL, 0);
    saveSettings();
    sendJson("{\"ok\":true,\"cycle\":" + String(cfg.cycleMode) + "}");
  });
  webOn("/api/sensor", HTTP_GET, []() {             // Live-Sensor-Test
    String j = "{\"tilt\":" + String(PIN_TILT >= 0 ? (tiltState ? 1 : 0) : -1) +
               ",\"edges\":" + String((unsigned long)tiltEdgeTotal) +
               ",\"per_sec\":" + String(tiltEdgesLastSecond()) +
               ",\"touch\":" + String(tState ? 1 : 0) +
               ",\"glitches\":" + String((unsigned long)touchGlitches) +
               ",\"last\":\"" + String(since(lastShake) < 4000 ? "schuetteln" : since(lastRock) < 4000 ? "schaukeln" : "") + "\"}";
    sendJson(j);
  });
  webOn("/api/double", []() { gestureDouble(); sendOk(); });
  webOn("/api/long",   []() { gestureLong(); sendOk(); });
  webOn("/api/fest", handleFest);
  webOn("/api/forecast", []() { showForecast(); sendOk(); });
  webOn("/api/info",   []() { enterInfo(); sendOk(); });
  // ?style=0…7 zeigt ein Design als Vorschau (bis die Uhr geschlossen wird), &save=1 speichert es
  webOn("/api/clock",  []() { clockArgs(); showClock(); sendOk(); });
  webOn("/api/clock/demo", []() { clockArgs(); showClock(); clockDemo(); sendOk(); });
  webOn("/api/sleep",  []() { enterSleep(); sendOk(); });
  webOn("/api/wake",   []() { wakeUp(); if (mode != M_FACE) setEmotion(E_NEUTRAL, 0); sendOk(); });
  webOn("/api/vibrate", []() { vibrate(constrain((int)argMs(300), 10, 3000)); sendOk(); });
  webOn("/api/beep", []() {
    uint16_t f = server.hasArg("f") ? constrain(server.arg("f").toInt(), 100, 8000) : 2800;
    beep(f, constrain((int)argMs(120), 10, 2000));
    sendOk();
  });
  auto textHandler = []() {
    String t = server.arg("text");
    if (!t.length()) { sendJson("{\"ok\":false,\"err\":\"text fehlt\"}", 400); return; }
    if (server.hasArg("speed")) cfg.mqSpeed = constrain(server.arg("speed").toInt(), 1, 10);
    String m = server.arg("mode");
    if (m == "static") showText(t, argMs(15000));
    else startMarquee(t, m == "loop");
    sendOk();
  };
  webOn("/api/text", textHandler);
  webOn("/api/marquee", textHandler);
  // Spruch des Tages: GET = heutiger Spruch, ?show=1 = jetzt als Lauftext zeigen, ?date=TT.MM. = Spruch für ein Datum
  webOn("/api/spruch", []() {
    uint8_t src = 0; String s;
    int dd = 0, mo = 0;
    if (server.hasArg("date") && sscanf(server.arg("date").c_str(), "%d.%d", &dd, &mo) == 2 && dd >= 1 && dd <= 31 && mo >= 1 && mo <= 12) {
      time_t t = time(nullptr); struct tm lt; localtime_r(&t, &lt);
      s = spruchFor(lt.tm_year + 1900, mo, dd, &src);
    } else s = spruchHeute(&src);
    if (server.hasArg("show") && s.length()) { spShow(); if (!server.hasArg("date")) s = spruchHeute(&src); }   // Zufallsmodus: neu gezogen
    static const char* const SRC[3] = {"eingebaut", "eigene Liste", "eigene Liste (Datum)"};
    sendJson("{\"ok\":true,\"on\":" + String(cfg.spOn ? "true" : "false") + ",\"text\":\"" + jsonEsc(s) +
             "\",\"source\":\"" + SRC[src] + "\",\"status\":\"" + jsonEsc(spStatus()) + "\"}");
  });
  webOn("/api/notify", []() {
    String t = server.arg("text");
    if (!t.length()) t = "Neue Nachricht";
    notify(t);
    sendOk();
  });
  webOn("/api/dim", []() {            // ?level=1..100 [&save=1]
    if (!server.hasArg("level")) { sendJson("{\"ok\":false,\"err\":\"level fehlt\"}", 400); return; }
    int lv = constrain(server.arg("level").toInt(), 1, 100);
    if (quietNow) cfg.quietBright = lv; else cfg.bright = lv;
    if (server.arg("save") == "1") saveSettings();
    sendOk();
  });
  webOn("/api/quiet", []() {          // ?state=on|off|auto|toggle
    String st = server.arg("state");
    if (st == "on") setQuiet(1);
    else if (st == "off") setQuiet(0);
    else if (st == "auto") setQuiet(-1);
    else setQuiet(quietNow ? 0 : 1);
    if (!quietNow && quietScreen) wakeUp();
    sendJson(String("{\"ok\":true,\"quiet\":") + (quietNow ? "true" : "false") + "}");
  });
  webOn("/api/alarms", HTTP_GET, handlePlans);
  webOn("/api/alarm/set", handleAlarmSet);
  webOn("/api/alarm/del", handleAlarmDel);
  webOn("/api/event/set", handleEventSet);
  webOn("/api/event/del", handleEventDel);
  webOn("/api/alarm/stop",   []() { stopRing(false); sendOk(); });
  webOn("/api/alarm/snooze", []() { stopRing(true); sendOk(); });
  // Probelauf: ?i=Nr. testet den gespeicherten Eintrag. Mitgeschickte Felder (time, snd, emo …) gelten nur für den
  // Test, ohne i wird ein neuer, noch nicht gespeicherter Eintrag getestet. Gespeichert wird dabei nichts.
  webOn("/api/alarm/test", []() {
    int i = server.hasArg("i") ? server.arg("i").toInt() : -1;
    if (i >= alarmCount) { sendJson("{\"ok\":false,\"err\":\"unbekannter Wecker\"}", 400); return; }
    if (ringing()) stopRing(false, true);
    alarmFromArgs(alarms[TEST_ALARM], i);
    startRing(1, TEST_ALARM, true); sendOk();
  });
  webOn("/api/event/test", []() {
    int i = server.hasArg("i") ? server.arg("i").toInt() : -1;
    if (i >= eventCount) { sendJson("{\"ok\":false,\"err\":\"unbekannter Termin\"}", 400); return; }
    if (!eventFromArgs(events[TEST_EVENT], i)) { sendJson("{\"ok\":false,\"err\":\"Datum ungültig\"}", 400); return; }
    if (ringing()) stopRing(false, true);
    startRing(2, TEST_EVENT, true); sendOk();
  });
  webOn("/api/sound", []() {                         // Melodie probehören: ?id=0..10, ?stop=1
    if (ringing()) { sendJson("{\"ok\":false,\"err\":\"klingelt gerade\"}", 409); return; }
    if (server.hasArg("stop")) { stopMelody(); sendOk(); return; }
    int id = server.arg("id").toInt();
    if (id < 0 || id >= MELODY_COUNT) { sendJson("{\"ok\":false,\"err\":\"unbekannter Ton\"}", 400); return; }
    playMelody(id, 1); sendOk();
  });
  webOn("/api/portal", HTTP_POST, []() { sendOk(); startPortal(); });
  webOn("/api/webpw", HTTP_POST, []() {                    // Dashboard-Passwort setzen (leer = entfernen)
    String pw = server.arg("pw");
    if (pw.length() && (pw.length() < 4 || pw.length() > 32)) { sendJson("{\"ok\":false,\"err\":\"Passwort: 4 bis 32 Zeichen\"}", 400); return; }
    cfg.webPw = pw; saveSettings(); otaPwChanged();
    plog("[Zugang] Dashboard-Passwort %s\n", pw.length() ? "gesetzt" : "entfernt");
    sendOk();
  });
  webOn("/api/update/check", HTTP_POST, handleOnlCheck);
  webOn("/api/update/online", HTTP_POST, handleOnlInstall);
  webOn("/api/update/online", HTTP_GET, []() { sendJson(onlJson()); });
  webOn("/api/update", HTTP_POST, handleUpdateDone, handleUpdateUpload);
  webOn("/api/restart", HTTP_POST, []() { plog("[System] Neustart per Dashboard"); sendOk(); restartAt = millis() + 500; });
  webOn("/api/log", handleLog);
  webOn("/api/fuel", handleFuel);
  webOn("/api/reset", HTTP_POST, []() {
    sendOk();
    factoryReset();
    showMsg("Zurückgesetzt", "Neustart...", "", 3000);
    restartAt = millis() + 800;
  });
  server.onNotFound(handleNotFound);
  server.begin();
}

// =====================================================================
//  USB-Seriell-Befehle
// =====================================================================
void handleSerialCmd(String line) {
  line.trim();
  if (!line.length()) return;
  int sp = line.indexOf(' ');
  String cmd = sp < 0 ? line : line.substring(0, sp);
  String arg = sp < 0 ? "" : line.substring(sp + 1);
  cmd.toLowerCase(); arg.trim();

  if (cmd == "emotion" || cmd == "emo") {
    int s2 = arg.indexOf(' ');
    String name = s2 < 0 ? arg : arg.substring(0, s2);
    uint32_t ms = s2 < 0 ? 10000 : arg.substring(s2 + 1).toInt();
    int e = parseEmotion(name);
    if (e < 0) { Serial.println("ERR unbekannte Emotion"); return; }
    setEmotion((Emotion)e, ms);
  }
  else if (cmd == "text")   startMarquee(arg, false);
  else if (cmd == "loop")   startMarquee(arg, true);
  else if (cmd == "show")   showText(arg, 15000);
  else if (cmd == "speed")  cfg.mqSpeed = constrain((int)arg.toInt(), 1, 10);
  else if (cmd == "notify") notify(arg.length() ? arg : String("Neue Nachricht"));
  else if (cmd == "beep")   beep(arg.length() ? arg.toInt() : 2800, 120);
  else if (cmd == "vibe")   vibrate(arg.length() ? arg.toInt() : 300);
  else if (cmd == "dim")    { int lv = constrain((int)arg.toInt(), 1, 100); if (quietNow) cfg.quietBright = lv; else cfg.bright = lv; }
  else if (cmd == "quiet")  { if (arg == "on") setQuiet(1); else if (arg == "off") setQuiet(0); else if (arg == "auto") setQuiet(-1); else setQuiet(quietNow ? 0 : 1); }
  else if (cmd == "tap")    gestureTap();
  else if (cmd == "shake")  onShake();
  else if (cmd == "rock")   onRock();
  else if (cmd == "cycle")  { cfg.cycleMode = arg == "off" ? 0 : arg == "idle" ? 2 : 1; cycleLast = 0; saveSettings(); }
  else if (cmd == "double") gestureDouble();
  else if (cmd == "long")   gestureLong();
  else if (cmd == "info")   enterInfo();
  else if (cmd == "vorhersage" || cmd == "forecast") showForecast();
  else if (cmd == "clock")  {
    if (arg.length() && isDigit(arg[0])) { ckPreview = constrain((int)arg.toInt(), 0, CS_COUNT - 1); if (ckPreview == CS_AUTO) ckPreview = -1; }
    showClock();
    if (arg.endsWith("demo")) clockDemo();
  }
  else if (cmd == "sleep")  enterSleep();
  else if (cmd == "wake")   wakeUp();
  else if (cmd == "alarm" || cmd == "wecker") {
    if (arg == "stop" || arg == "aus") stopRing(false);
    else if (arg == "snooze") stopRing(true);
    else if (arg.startsWith("test")) {
      int i = arg.substring(4).toInt();
      if (i >= 0 && i < alarmCount) { if (ringing()) stopRing(false, true); alarms[TEST_ALARM] = alarms[i]; startRing(1, TEST_ALARM, true); }
      else { Serial.println("ERR unbekannter Wecker"); return; }
    }
    else if (arg.startsWith("event")) {
      int i = arg.substring(5).toInt();
      if (i >= 0 && i < eventCount) { if (ringing()) stopRing(false, true); events[TEST_EVENT] = events[i]; startRing(2, TEST_EVENT, true); }
      else { Serial.println("ERR unbekannter Termin"); return; }
    }
    else {
      time_t now = time(nullptr);
      for (uint8_t i = 0; i < alarmCount; i++)
        Serial.printf("W%u %s %02u:%02u Tage=%02X Ton=%u %s  next=%s\n", i, alarms[i].en ? "an " : "aus", alarms[i].h, alarms[i].m,
                      alarms[i].days, alarms[i].snd, alarms[i].label, whenText(nextAlarmTime(alarms[i], now), now).c_str());
      for (uint8_t i = 0; i < eventCount; i++)
        Serial.printf("T%u %s %04u-%02u-%02u %02u:%02u %s -%umin %s  next=%s\n", i, events[i].en ? "an " : "aus", events[i].y, events[i].mo,
                      events[i].day, events[i].h, events[i].mi, REP_NAMES[events[i].rep], events[i].lead, events[i].label,
                      whenText(nextEventTime(events[i], now), now).c_str());
      return;
    }
  }
  else if (cmd == "sound")  { if (!ringing()) playMelody(constrain((int)arg.toInt(), 0, MELODY_COUNT - 1), 1); }
  else if (cmd == "passwort" || cmd == "webpw") {          // passwort <neu> | passwort aus
    if (arg == "aus" || arg == "off" || arg == "-") cfg.webPw = "";
    else if (arg.length() >= 4 && arg.length() <= 32) cfg.webPw = arg;
    else { Serial.println("ERR passwort <4-32 Zeichen> | passwort aus"); return; }
    saveSettings(); otaPwChanged();
    plog("[Zugang] Dashboard-Passwort %s\n", cfg.webPw.length() ? "gesetzt (Benutzer admin)" : "entfernt");
    return;
  }
  else if (cmd == "spruch") { if (arg == "show" || arg == "zeigen") spShow(); else Serial.println(spruchHeute()); return; }
  else if (cmd == "oled" || cmd == "display") {           // Display-Typ umschalten (gespeichert, Neustart)
    String a = arg; a.replace(",", "."); a.replace("\"", ""); a.replace(" ", ""); a.toLowerCase();
    int o = (a == "0.96" || a == "096" || a == "0" || a == "ssd1306") ? 0 : (a == "1.3" || a == "13" || a == "1" || a == "sh1106") ? 1 : a.startsWith("auto") ? 2 : -1;
    if (o < 0) {
      Serial.printf("Display: %s%s, %s\nUmschalten: oled auto | oled 0.96 | oled 1.3\n", oledName(),
                    cfg.oledAuto ? " (automatisch)" : "", oledFound ? "gefunden" : "NICHT gefunden");
      return;
    }
    if (setOledChoice(o)) saveSettings();
    plog("[OLED] Display-Typ per USB auf %s gesetzt - Neustart\n", o == 2 ? "automatisch" : o ? "1,3\" SH1106" : "0,96\" SSD1306");
    Serial.println("OK - Neustart");
    Serial.flush(); delay(200); safeRestart();
    return;
  }
  else if (cmd == "wlan" || cmd == "wifi") {              // WLAN ohne Setup-Portal setzen: wlan Name;Passwort
    int c = arg.indexOf(';');
    String n = c < 0 ? arg : arg.substring(0, c), pw = c < 0 ? String("") : arg.substring(c + 1);
    n.trim();
    if (!n.length() || n.length() > 32 || (pw.length() && pw.length() < 8)) { Serial.println("ERR wlan <Name>;<Passwort, mind. 8 Zeichen>"); return; }
    cfg.ssid = n; cfg.pass = pw; cfg.wifiProven = false; saveSettings();
    Serial.println("OK - Neustart"); Serial.flush(); delay(200); safeRestart();
    return;
  }
  else if (cmd == "portal") startPortal();
  else if (cmd == "restart") safeRestart();
  else if (cmd == "status") {
    Serial.printf("fw=%s mode=%s emotion=%s ip=%s host=%s.local quiet=%d bright=%d display=%s wlan=%s portal=%d\n", FW_VERSION, MODE_NAMES[mode],
                  EMO_NAMES[emo], WiFi.localIP().toString().c_str(), cfg.host.c_str(), quietNow, panelLevel,
                  oledFound ? "ok" : "fehlt", wifiOk() ? "ok" : "nein", portalActive);
    return;
  }
  else if (cmd == "help") {
    Serial.println("Befehle: emotion <name> [ms] | text <t> | loop <t> | show <t> | speed <1-10> | notify <t>");
    Serial.println("         beep [f] | vibe [ms] | dim <1-100> | quiet on|off|auto|toggle | clock [0-7] [demo]");
    Serial.println("         tap | double | long | shake | info | sleep | wake | portal | restart | status");
    Serial.println("         alarm [stop|snooze|test <i>|event <i>] | sound <0-10>");
    Serial.println("         passwort <neu> | passwort aus   (Dashboard, Benutzer admin)");
    Serial.println("         spruch | spruch zeigen   (Spruch des Tages)");
    Serial.println("         oled auto | oled 0.96 | oled 1.3   (Display-Typ, startet neu)");
    Serial.println("         wlan <Name>;<Passwort>   (WLAN setzen, startet neu)");
    Serial.print("Emotionen:");
    for (int i = 0; i < E_COUNT; i++) { Serial.print(' '); Serial.print(EMO_NAMES[i]); }
    Serial.println();
    return;
  }
  else { Serial.println("ERR unbekannter Befehl (help)"); return; }
  Serial.println("OK");
}

void pollSerial() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') { if (serBuf.length()) handleSerialCmd(serBuf); serBuf = ""; }
    else if (serBuf.length() < 220) serBuf += c;
  }
}

// =====================================================================
//  Rendern
// =====================================================================
void drawMsg() {
  d->setFont(u8g2_font_helvB10_tf);
  drawCentered(msgL1.c_str(), 20);
  d->setFont(u8g2_font_helvR08_tf);
  drawCentered(msgL2.c_str(), 38);
  drawCentered(msgL3.c_str(), 52);
}

// Testbild: Rahmen auf den äußersten Pixeln. Fehlt links oder rechts die Linie, ist der falsche Display-Typ eingestellt.
uint32_t testUntil = 0;
void showTestImage() { showMsg("Testbild", "", "", 20000); testUntil = msgUntil; }
void drawTestImage() {
  d->clearBuffer();
  d->drawFrame(0, 0, 128, 64);
  d->drawFrame(3, 3, 122, 58);
  d->setFont(u8g2_font_helvB08_tf);
  drawCentered("Testbild", 20);
  d->setFont(u8g2_font_helvR08_tf);
  drawCentered("2 Rahmen ringsum", 35);
  drawCentered("ganz zu sehen?", 48);
}

void render(uint32_t now) {
  if ((mode == M_OFF) != panelOff) { panelOff = (mode == M_OFF); d->setPowerSave(panelOff ? 1 : 0); }
  if (panelOff) return;
  d->clearBuffer();
  switch (mode) {
    case M_FACE:
    case M_SLEEP:   drawFace(now); break;
    case M_INFO:    drawInfo(now); break;
    case M_MARQUEE: drawMarquee(); break;
    case M_PORTAL:  drawPortal(); break;
    case M_MSG:     drawMsg(); break;
    case M_TEXT:    drawText(); break;
    case M_CLOCK:   drawClockScreen(now); break;
    case M_OFF:     break;
    case M_UPDATE:  drawUpdate(); break;
    case M_ALARM:
    case M_EVENT:   drawRing(now); break;
  }
  if (testUntil) { if (mode == M_MSG && (int32_t)(testUntil - millis()) > 0) drawTestImage(); else testUntil = 0; }
  // Fortschrittsbalken beim Halten für das Setup-Portal
  if (tState && since(tPressAt) > 1500 && !setupFired) {
    int w = map(min<uint32_t>(since(tPressAt), SETUP_PRESS_MS), 1500, SETUP_PRESS_MS, 0, 124);
    d->setDrawColor(0); d->drawBox(0, 48, 128, 16); d->setDrawColor(1);
    d->setFont(u8g2_font_helvR08_tf);
    drawCentered(portalActive ? "Halten: Setup beenden" : "Halten: WLAN-Setup", 56);
    d->drawFrame(0, 58, 128, 6);
    d->drawBox(2, 60, w, 2);
  }
  applyDimMask();
  d->sendBuffer();
}

void bootAnimation() {
  if (!oledFound) { playNotes(SND_BOOT, 2); return; }
  for (int i = 0; i <= 12; i++) {
    d->clearBuffer();
    float h = 2 + i * 2.0f;
    drawEyeBox(64 - FACE_GAP / 2, 20, 20, h);
    drawEyeBox(64 + FACE_GAP / 2, 20, 20, h);
    if (i > 5) drawMuzzle(64, 37, MO_SMILE);
    d->setFont(u8g2_font_helvB08_tf);
    drawCentered(DEVICE_NAME, 63);
    d->sendBuffer();
    delay(30);
  }
  playNotes(SND_BOOT, 2);
}

// =====================================================================
//  setup / loop
// =====================================================================
// Reserve für verschachtelte Aufrufe (Webseite, Protokoll, Speichern); Standard wären 8 KB
SET_LOOP_TASK_STACK_SIZE(16 * 1024);

void setup() {
  Serial.begin(115200);
#if ARDUINO_USB_CDC_ON_BOOT
  Serial.setTxTimeoutMs(20);                              // liest am PC niemand mit, nicht lange warten
#endif
  delay(50);
  Serial.println();
  logInit();
  logBoot();

  // Pulldown: ist der Sensor lose oder die Leitung offen, gibt es keine Geister-Berührungen
  if (PIN_TOUCH >= 0)  pinMode(PIN_TOUCH, TOUCH_ACTIVE_HIGH ? INPUT_PULLDOWN : INPUT_PULLUP);
  if (PIN_TILT >= 0)   {
    pinMode(PIN_TILT, INPUT_PULLUP);
    tiltState = digitalRead(PIN_TILT) == HIGH;
    attachInterrupt(digitalPinToInterrupt(PIN_TILT), tiltIsr, CHANGE);
  }
  if (PIN_VIBRO >= 0)  { pinMode(PIN_VIBRO, OUTPUT); digitalWrite(PIN_VIBRO, LOW); }
  if (PIN_BUZZER >= 0) { pinMode(PIN_BUZZER, OUTPUT); digitalWrite(PIN_BUZZER, LOW); }

  loadSettings();
  loadPlans();
#ifdef STARTTEST
  cfg.sound = false;                                      // Tonausgabe kennt der Emulator nicht
#endif
  randomSeed(esp_random());
  initDisplay();
  bootAnimation();

#ifdef STARTTEST                                          // Emulator (tools/starttest.sh): dort gibt es kein Funkmodul
  lastActivity = millis();
  nextBlink = millis() + 2000;
  return;
#endif
  plog("[WLAN] Funkmodul starten");
  WiFi.persistent(false);
  WiFi.onEvent([](WiFiEvent_t, WiFiEventInfo_t info) { wifiLastReason = info.wifi_sta_disconnected.reason; },
               ARDUINO_EVENT_WIFI_STA_DISCONNECTED);
  WiFi.mode(WIFI_STA);
  setenv("TZ", cfg.tz.c_str(), 1);
  tzset();
  configTzTime(cfg.tz.c_str(), "pool.ntp.org", "time.google.com");

  if (!cfg.ssid.length()) {
    startPortal();
  } else if (connectWifi()) {
    wifiMarkProven();
    plog("[WLAN] Verbunden: %s  IP %s\n", cfg.ssid.c_str(), WiFi.localIP().toString().c_str());
    startMdns();
    showMsg("Verbunden!", WiFi.localIP().toString(), cfg.host + ".local", 4000);
  } else if (!cfg.wifiProven) {            // neue Zugangsdaten haben noch nie geklappt: wohl vertippt
    perr("[WLAN] '%s' klappt nicht: %s (Grund %d) - Setup-Portal offen", cfg.ssid.c_str(), wifiReasonText(wifiLastReason), wifiLastReason);
    startPortal();
  } else {
    perr("[WLAN] '%s' beim Start nicht erreichbar: %s (Grund %d) - Offline-Modus", cfg.ssid.c_str(), wifiReasonText(wifiLastReason), wifiLastReason);
    showMsg("Offline-Modus", "WLAN nicht erreichbar", "5 s halten = Setup", 4000);
  }

  setupServer();
  xTaskCreate(weatherTask, "weather", 12288, nullptr, 1, nullptr);
  lastActivity = millis();
  nextBlink = millis() + 2000;
}

void loop() {
#ifdef STARTTEST
  static uint32_t loops = 0, t0 = millis(); loops++;
  if (millis() - t0 >= 5000) { Serial.printf("[Test] %lu Durchläufe in 5 s, %u Byte frei, Modus %s\n", (unsigned long)loops, (unsigned)ESP.getFreeHeap(), MODE_NAMES[mode]); loops = 0; t0 = millis();
    static uint8_t k = 0; setEmotion((Emotion)(k++ * 3 % E_COUNT), 0); if (k == 3) enterInfo(); if (k == 5) showClock();
    if (k == 6) { for (int i = 0; i < FE_COUNT; i++) { d->clearBuffer(); drawFest(millis(), i); } Serial.println("[Test] Festgesichter gezeichnet");
      int8_t a[4] = {1, 9, 5, 9}, b[4] = {2, 0, 0, 0}; uint32_t worst = 0;      // Baustellen-Uhr: alle vier Ziffern, langsamstes Bild messen
      for (int ph = 1; ph <= 2; ph++) for (int t = 0; t < 9000; t += 250) {
        for (int i = 0; i < 4; i++) { ckOld[i] = a[i]; ckShown[i] = ph == 1 ? a[i] : b[i]; ckTarget[i] = b[i]; ckChg[i] = true; }
        ckPhase = ph; ckT0 = millis() - t; d->clearBuffer(); uint32_t u = micros(); buDraw(millis()); worst = max<uint32_t>(worst, micros() - u);
      }
      ckPhase = 0; ckActive = 0xFF; Serial.printf("[Test] Baustellen-Uhr gezeichnet, langsamstes Bild %lu us\n", (unsigned long)worst); }
    if (k == 7) { Serial.println("[Test] Absturz ausloesen"); Serial.flush(); *(volatile int*)4 = 1; } }
#else
  server.handleClient();
#endif
  if (otaStarted) ArduinoOTA.handle();
  if (portalActive) dns.processNextRequest();
  pollTouch();
  pollTilt();
  pollSerial();
  soundLoop();
  melodyLoop();
  vibeLoop();
  displayHealth();

  // WICHTIG: Zeit erst NACH den Eingaben lesen – Handler setzen Zeitstempel mit millis(),
  // die sonst "in der Zukunft" lägen und bei uint32-Differenzen überlaufen würden.
  uint32_t now = millis();

  wifiWatchdog();
  onlLoop();
  static bool wasOk = wifiOk();
  bool ok = wifiOk();
  if (ok && !wasOk) wifiOnReconnected();
  wasOk = ok;

  if (portalActive && cfg.ssid.length() && since(portalSince) > 600000UL) safeRestart();

  // Ruhemodus nach Zeitplan / manuell
  static uint32_t lastQuietCheck = 0;
  if (since(lastQuietCheck) > 1000) {
    lastQuietCheck = now;
    bool was = quietNow;
    updateQuiet();
    if (quietNow && !was && mode == M_FACE) enterQuietScreen();
    if (!quietNow && was && quietScreen) setEmotion(E_NEUTRAL, 0, false);
  }

  switch (mode) {
    case M_MSG:
      if ((int32_t)(now - msgUntil) > 0) {
        if (msgReturn == M_INFO || msgReturn == M_CLOCK) { mode = msgReturn; msgReturn = M_FACE; }
        else setEmotion(E_NEUTRAL, 0, false);
      }
      break;
    case M_TEXT:    if (txtUntil && (int32_t)(now - txtUntil) > 0) setEmotion(E_NEUTRAL, 0, false); break;
    // Info-Folien und Uhr bleiben offen, bis doppelt getippt wird
    case M_MARQUEE: marqueeLoop(); break;
    case M_FACE:
      emoCycleLoop();
      if (quietNow && cfg.quietDisp > 0 && !emoUntil && since(lastActivity) > 20000) enterQuietScreen();
      else if (!quietNow && cfg.sleepMin && emo == E_NEUTRAL && since(lastActivity) > cfg.sleepMin * 60000UL) enterSleep();
      break;
    default: break;
  }
  planLoop();
  spruchLoop();
  { static bool tLogged = false; if (!tLogged && timeValid()) { tLogged = true; plog("[Zeit] Uhrzeit synchronisiert"); } }
  logLoop();
  ringLoop(now);
  if (ckPreview >= 0 && mode != M_CLOCK && mode != M_MSG) ckPreview = -1;   // Vorschau endet mit der Uhr
  fuelVisible = mode == M_INFO && slideCount && slides[slideIdx] == S_FUEL;
  if (mode == M_INFO && cfg.infoAuto && since(infoOpenedAt) > cfg.infoAuto * 60000UL) {
    plog("[Info] automatisch geschlossen");
    setEmotion(E_NEUTRAL, 0, false);
  }
  if (mode == M_FACE || mode == M_SLEEP) updateFace(now);
  else if (mode == M_ALARM || mode == M_EVENT) { Mode sv = mode; mode = M_FACE; updateFace(now); mode = sv; }
  updateBrightness();

  static uint32_t lastFrame = 0;
  if (since(lastFrame) >= 33) { lastFrame = now; render(now); }

  if (restartAt && (int32_t)(now - restartAt) > 0) { delay(100); safeRestart(); }
  delay(1);
}
