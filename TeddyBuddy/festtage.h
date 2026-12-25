#pragma once
// =====================================================================
//  Besondere Tage: Zu Weihnachten, Silvester usw. bekommt TeddyBuddy ein eigenes Gesicht.
//  Es ersetzt im eingestellten Zeitraum das Ruhegesicht ("neutral"); Reaktionen, Uhr, Wecker usw. laufen normal weiter.
//  Wird aus TeddyBuddy.ino eingebunden (benutzt d, cfg, offX/offY, blinkScale() und die Zeichenhilfen dort).
//  Alle Bewegungen werden nur aus der Uhrzeit berechnet, es gibt keinen gespeicherten Zustand.
// =====================================================================
enum Fest : uint8_t { FE_BDAY1, FE_BDAY2, FE_NEWYEAR, FE_XMAS, FE_VALENTINE, FE_HALLOWEEN, FE_CARNIVAL, FE_EASTER, FE_MOTHER, FE_ADVENT, FE_COUNT };
// Reihenfolge = Vorrang, falls sich Zeiträume überschneiden. Monat 0 = beweglich, wird berechnet; Geburtstage sind anfangs leer.
struct FestDef { const char* name; bool movable; uint8_t m1, d1, m2, d2; };
const FestDef FEST_DEF[FE_COUNT] = {
  {"Geburtstag 1",          false, 0, 0, 0, 0},
  {"Geburtstag 2",          false, 0, 0, 0, 0},
  {"Silvester & Neujahr",   false, 12, 31, 1, 1},
  {"Weihnachten",           false, 12, 24, 12, 26},
  {"Valentinstag",          false, 2, 14, 2, 14},
  {"Halloween",             false, 10, 31, 10, 31},
  {"Karneval",              true,  0, 0, 0, 0},           // Weiberfastnacht bis Veilchendienstag
  {"Ostern",                true,  0, 0, 0, 0},           // Karfreitag bis Ostermontag
  {"Muttertag",             true,  0, 0, 0, 0},           // 2. Sonntag im Mai
  {"Advent",                true,  0, 0, 0, 0},           // 1. Advent bis 23.12.
};
struct FestCfg { bool en; uint8_t m1, d1, m2, d2; };
FestCfg  festCfg[FE_COUNT];
int8_t   festPreview = -1;                                // Vorschau aus dem Dashboard
uint32_t festPreviewUntil = 0;

// ---- Kalender ----
int32_t easterDay(int y) {                                // Ostersonntag (Gauß/Meeus)
  int a = y % 19, b = y / 100, c = y % 100, dd = b / 4, e = b % 4, f = (b + 8) / 25, g = (b - f + 1) / 3;
  int h = (19 * a + b - dd - g + 15) % 30, i = c / 4, k = c % 4, l = (32 + 2 * e + 2 * i - h - k) % 7;
  int m = (a + 11 * h + 22 * l) / 451, mo = (h + l - 7 * m + 114) / 31, da = (h + l - 7 * m + 114) % 31 + 1;
  return dayNumber(y, mo, da);
}
int weekdayOf(int32_t day) { return (day + 3) % 7; }      // 0 = Montag … 6 = Sonntag
int32_t advent1(int y) { int32_t x = dayNumber(y, 12, 24); return x - (weekdayOf(x) + 1) % 7 - 21; }   // 4. Advent = Sonntag am/vor dem 24.12.

// Zeitraum im Jahr y (Beginn). false = kein Datum eingestellt
bool festRange(int i, int y, int32_t& from, int32_t& to) {
  switch (i) {
    case FE_CARNIVAL: from = easterDay(y) - 52; to = easterDay(y) - 47; return true;
    case FE_EASTER:   from = easterDay(y) - 2;  to = easterDay(y) + 1;  return true;
    case FE_MOTHER:   { int32_t x = dayNumber(y, 5, 1); from = to = x + (6 - weekdayOf(x)) + 7; return true; }
    case FE_ADVENT:   from = advent1(y); to = dayNumber(y, 12, 23); return true;
  }
  const FestCfg& c = festCfg[i];
  if (!c.m1 || !c.d1) return false;
  uint8_t m2 = c.m2 ? c.m2 : c.m1, d2 = c.m2 ? c.d2 : c.d1;
  from = dayNumber(y, c.m1, c.d1);
  to   = dayNumber(y + (m2 * 32 + d2 < c.m1 * 32 + c.d1 ? 1 : 0), m2, d2);   // über den Jahreswechsel
  return true;
}
int festOnDay(int32_t day, int year) {                    // -1 = kein besonderer Tag
  for (int i = 0; i < FE_COUNT; i++) {
    if (!festCfg[i].en) continue;
    int32_t a, b;
    for (int y = year - 1; y <= year; y++) if (festRange(i, y, a, b) && day >= a && day <= b) return i;
  }
  return -1;
}
int festToday() {
  if (!timeValid()) return -1;
  static int32_t lastDay = -1; static int8_t res = -1; static uint32_t at = 0; static bool init = false;
  if (init && since(at) < 1000) return res;               // einmal pro Sekunde genügt
  init = true; at = millis();
  time_t t = time(nullptr); struct tm tm; localtime_r(&t, &tm);
  lastDay = dayNumber(tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
  return res = festOnDay(lastDay, tm.tm_year + 1900);
}
// Welches Festgesicht jetzt gezeichnet wird (-1 = keins)
int festFace(uint32_t now) {
  if (festPreview >= 0) {
    if ((int32_t)(festPreviewUntil - now) > 0) return festPreview;
    festPreview = -1;
  }
  if (cfg.festMode == 0 || (cfg.festMode == 1 && now / 1000 % 120 >= 20)) return -1;   // 1 = ab und zu: 20 s alle 2 min
  return festToday();
}

// Speicherform: je Tag "an.MMTT.MMTT", durch Komma getrennt
void festDefaults() {
  for (int i = 0; i < FE_COUNT; i++) festCfg[i] = {true, FEST_DEF[i].m1, FEST_DEF[i].d1, FEST_DEF[i].m2, FEST_DEF[i].d2};
}
bool festDateOk(int md) {
  static const uint8_t L[12] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  int m = md / 100, dd = md % 100;
  return md == 0 || (m >= 1 && m <= 12 && dd >= 1 && dd <= L[m - 1]);
}
bool festParse(const String& s) {
  FestCfg n[FE_COUNT]; const char* p = s.c_str();
  for (int i = 0; i < FE_COUNT; i++) {
    int en, a, b, used = 0;
    if (sscanf(p, "%d.%d.%d%n", &en, &a, &b, &used) != 3 || !used || a < 0 || b < 0 || !festDateOk(a) || !festDateOk(b)) return false;
    n[i] = {en != 0, (uint8_t)(a / 100), (uint8_t)(a % 100), (uint8_t)(b / 100), (uint8_t)(b % 100)};
    p += used;
    if (*p == ',') p++; else if (i < FE_COUNT - 1) return false;
  }
  memcpy(festCfg, n, sizeof(n));
  return true;
}
String festString() {
  String s; char b[20];
  for (int i = 0; i < FE_COUNT; i++) {
    const FestCfg& c = festCfg[i];
    snprintf(b, sizeof(b), "%s%d.%04d.%04d", i ? "," : "", c.en ? 1 : 0, c.m1 * 100 + c.d1, c.m2 * 100 + c.d2);
    s += b;
  }
  return s;
}

// ---- Zeichenhilfen ----
uint32_t fHash(uint32_t x) { x ^= x >> 15; x *= 0x2C1B3C6Du; x ^= x >> 12; x *= 0x297A2D39u; return x ^ (x >> 15); }

void fSnow(uint32_t now, int n) {
  for (int i = 0; i < n; i++) {
    uint32_t h = fHash(i + 11);
    int sp = 9 + h % 11;
    int y = (int)((now * sp / 1000 + (h >> 8)) % 70) - 3;
    int x = (int)(((h >> 16) + (int)(4 * sinf(now / 1100.0f + i))) & 127);
    if (y < 1 || x < 1) continue;
    if (i % 3 == 0) drawSparkle(x, y, 1); else d->drawPixel(x, y);
  }
}
void fConfetti(uint32_t now, int n) {
  for (int i = 0; i < n; i++) {
    uint32_t h = fHash(i + 77);
    int sp = 16 + h % 16;
    int y = (int)((now * sp / 1000 + (h >> 8)) % 70) - 3, x = (h >> 16) & 127, ph = (now / 160 + i) % 4;
    if (y < 1 || y > 62 || x < 1 || x > 126) continue;     // u8g2 schneidet negative Koordinaten nicht sauber ab
    if (ph == 0) d->drawHLine(x - 1, y, 3);
    else if (ph == 1) d->drawLine(x - 1, y - 1, x + 1, y + 1);
    else if (ph == 2) d->drawVLine(x, y - 1, 3);
    else d->drawLine(x - 1, y + 1, x + 1, y - 1);
  }
}
void fHearts(uint32_t now, int n) {
  for (int i = 0; i < n; i++) {
    uint32_t h = fHash(i + 31);
    int y = 68 - (int)((now * (10 + h % 8) / 1000 + (h >> 8)) % 76);
    int x = i % 2 ? 7 + (h >> 16) % 4 : 117 + (h >> 16) % 4;        // nur am Rand, das Gesicht bleibt frei
    if (y < 26) continue;                                 // unter der Girlande bleiben
    drawHeart(x + 2 * sinf(now / 500.0f + i), y, 3 + h % 2);
  }
}
void fClear(int x, int y, int w, int h) { d->setDrawColor(0); d->drawBox(x, y, w, h); d->setDrawColor(1); }

void fEyes(float ex, float ey, float w, float h, float bl, bool happy = false) {
  float hh = max(2.0f, h * bl);
  for (int s = -1; s <= 1; s += 2) {
    drawEyeBox(ex + s * 28, ey, w, hh);
    if (happy && bl > 0.5f) cutHappy(ex + s * 28, ey, w, hh);
  }
}

void fSantaHat(int hx) {                                  // Krempe y 14..20, Zipfel fällt nach rechts
  d->setDrawColor(0); d->drawBox(hx - 36, 0, 82, 22); d->setDrawColor(1);
  for (int x = -29; x <= 38; x++) {
    float t = x <= 6 ? 15 - 14.5f * sinf((x + 29) / 35.0f * PI / 2) : 0.5f + 9.5f * ((x - 6) / 32.0f) * ((x - 6) / 32.0f);
    int top = (int)lroundf(t), bot = x <= 26 ? 15 : min(15, top + 6);
    for (int y = top; y <= bot; y++) if (y <= top + 1 || ((x + y) & 1) || (x > 26 && y == bot)) d->drawPixel(hx + x, y);
  }
  d->setDrawColor(0); d->drawDisc(hx + 40, 14, 5); d->drawRBox(hx - 35, 13, 70, 9, 4);
  d->setDrawColor(1); d->drawDisc(hx + 40, 14, 4); d->drawRBox(hx - 34, 14, 68, 7, 3);
}

void fPartyHat(int hx, uint32_t now) {                    // spitzer Hut mit Streifen
  fClear(hx - 17, 0, 35, 20);
  for (int y = 4; y <= 18; y++) {
    int w = (y - 3) * 14 / 15;
    for (int x = -w; x <= w; x++) if (abs(x) >= w - 1 || ((x + y * 2 + 60) / 5) % 2) d->drawPixel(hx + x, y);
  }
  d->drawRBox(hx - 16, 18, 33, 3, 1);
  float a = now / 400.0f;
  for (int i = 0; i < 4; i++) d->drawLine(hx, 3, hx + (int)lroundf(4 * cosf(a + i * PI / 2)), 3 + (int)lroundf(3 * sinf(a + i * PI / 2)));
}

void fFirework(uint32_t now, int slot, int x0, int xr) {  // Rakete steigt auf und zerplatzt
  uint32_t per = 2100 + slot * 370, t = (now + slot * 810) % per, k = (now + slot * 810) / per;
  uint32_t h = fHash(k * 7 + slot);
  int x = x0 + h % xr, y = 10 + (h >> 8) % 14;
  if (t < 600) { int yy = 64 - (int)((64 - y) * t / 600); d->drawVLine(x, yy, 3); d->drawPixel(x + ((now / 60) & 1), yy + 5); return; }
  float p = (t - 600) / 1100.0f;
  if (p >= 1) return;
  float r = 15 * sqrtf(p);
  for (int i = 0; i < 12; i++) {
    if (p > 0.65f && ((now / 70 + i) & 1)) continue;      // Funken flackern aus
    float a = i * PI / 6 + (h & 3), c = cosf(a), s = sinf(a);
    int gx = x + (int)lroundf(c * r), gy = y + (int)lroundf(s * r + 7 * p * p);
    if (p < 0.5f) d->drawLine(x + (int)(c * r * 0.6f), y + (int)(s * r * 0.6f), gx, gy);
    else { d->drawPixel(gx, gy); d->drawPixel(gx + 1, gy); }
  }
}

void fCandle(int x, int top, bool lit, uint32_t now, int seed) {
  d->drawBox(x - 3, top, 7, 64 - top);
  d->setDrawColor(0); d->drawPixel(x - 3, top); d->drawLine(x - 1, top + 3, x - 1, top + 8); d->setDrawColor(1);
  d->drawVLine(x, top - 3, 3);
  if (!lit) return;
  int f = (int)lroundf(1.2f * sinf(now / 90.0f + seed * 2));
  d->drawDisc(x, top - 6, 2);
  d->drawTriangle(x - 2, top - 6, x + 3, top - 6, x + f, top - 12);
  d->setDrawColor(0); d->drawPixel(x, top - 5); d->setDrawColor(1);
}

void fFlower(int x, int y, int r, float rot) {            // Blüte mit 5 Blättern
  for (int i = 0; i < 5; i++) d->drawDisc(x + (int)lroundf(cosf(rot + i * 1.2566f) * r), y + (int)lroundf(sinf(rot + i * 1.2566f) * r), r - 2);
  d->setDrawColor(0); d->drawDisc(x, y, max(1, r - 3)); d->setDrawColor(1); d->drawPixel(x, y);
}
void fStemFlower(int x, uint32_t now, int seed) {
  int sway = (int)lroundf(2.5f * sinf(now / 700.0f + seed));
  d->drawLine(x, 63, x + sway, 49); d->drawLine(x + 1, 63, x + sway + 1, 49);
  d->drawEllipse(x + 5, 57, 4, 2); d->drawEllipse(x - 4, 60, 4, 2);
  fFlower(x + sway, 42, 5, sway * 0.1f);
}
void fEgg(int x, int y, uint32_t now, int seed) {         // bemaltes Ei, wackelt
  int s = (int)lroundf(1.5f * sinf(now / 350.0f + seed));
  d->drawFilledEllipse(x, y, 8, 10);
  d->setDrawColor(0);
  for (int k = -6; k < 6; k += 3) {                       // Zickzackband
    int a = (k / 3) & 1;
    d->drawLine(x + k + s, y - 1 + (a ? 2 : -1), x + k + 3 + s, y - 1 + (a ? -1 : 2));
  }
  for (int k = -4; k <= 4; k += 4) { d->drawPixel(x + k + s, y - 6); d->drawBox(x + k + s, y + 5, 2, 2); }
  d->setDrawColor(1);
}
void fBat(int x, int y, uint32_t now) {
  static const uint16_t UP[7] = {0x2001, 0x3123, 0x3CCF, 0x1FFE, 0x0FFC, 0x03F0, 0x00C0};   // 14 px breit, Flügel oben
  static const uint16_t DN[7] = {0x0120, 0x01E0, 0x07F8, 0x1FFE, 0x3FFF, 0x33F3, 0x20C1};            // Flügel unten
  const uint16_t* m = (now / 130) & 1 ? UP : DN;
  for (int r = 0; r < 7; r++) for (int c = 0; c < 14; c++) if ((m[r] >> (13 - c)) & 1) { int px = x + c - 7; if (px >= 0 && px < 128) d->drawPixel(px, y + r - 3); }
}
void fBalloon(int x, uint32_t now) {
  int y = 27 + (int)lroundf(3 * sinf(now / 600.0f));
  d->drawFilledEllipse(x, y, 8, 10); d->drawTriangle(x - 2, y + 12, x + 3, y + 12, x, y + 9);
  d->setDrawColor(0); d->drawLine(x - 4, y - 5, x - 5, y - 1); d->setDrawColor(1);
  for (int k = y + 13; k < 64; k++) d->drawPixel(x + (int)lroundf(1.5f * sinf(k * 0.4f + now / 500.0f)), k);
}
void fCake(int x, uint32_t now) {                         // Torte mit Kerze, unten
  d->drawBox(x - 10, 53, 21, 11);
  d->setDrawColor(0); d->drawHLine(x - 10, 58, 21);
  for (int k = -8; k <= 8; k += 4) d->drawPixel(x + k, 55 + ((k / 4) & 1));
  d->setDrawColor(1);
  d->drawBox(x - 1, 46, 3, 7);
  int f = (int)lroundf(sinf(now / 90.0f));
  d->drawTriangle(x - 2, 44, x + 3, 44, x + f, 38); d->drawHLine(x - 1, 44, 3);
}

// ---- Die Gesichter ----
void drawFest(uint32_t now, int f) {
  float bl = blinkScale(now);
  float ox = offX * 0.5f, oy = offY * 0.35f;              // ruhiger als sonst, damit Hüte und Beiwerk ins Bild passen
  float ex = 64 + ox;
  int   hx = (int)lroundf(64 + ox);
  time_t t = time(nullptr); struct tm tm; localtime_r(&t, &tm);
  char b[12];
  switch (f) {
    case FE_XMAS:
      fSnow(now, 22);
      fEyes(ex, 34 + oy, 18, 19, bl);
      drawMuzzle(64 + offX * 0.4f, 47 + oy, MO_BIG);
      drawBlush((int)ex - 30, 51); drawBlush((int)ex + 30, 51);
      fSantaHat(hx);
      break;
    case FE_ADVENT: {
      fSnow(now, 14);
      int lit = 4;
      if (timeValid()) { int32_t dn = dayNumber(tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday); lit = constrain((int)((dn - advent1(tm.tm_year + 1900)) / 7 + 1), 1, 4); }
      const int CX[4] = {7, 121, 20, 108}, CT[4] = {44, 44, 51, 51};
      fEyes(ex, 22 + oy, 19, 24, bl);
      drawMuzzle(64 + offX * 0.4f, 43 + oy, MO_SMILE);
      for (int i = 0; i < 4; i++) { fClear(CX[i] - 5, CT[i] - 13, 11, 64); fCandle(CX[i], CT[i], i < lit, now, i); }
      break;
    }
    case FE_NEWYEAR: {
      fFirework(now, 0, 6, 26); fFirework(now, 1, 96, 26); fFirework(now, 2, 30, 68);
      bool jan = timeValid() && tm.tm_mon == 0, count = timeValid() && tm.tm_mon == 11 && tm.tm_mday == 31 && tm.tm_hour == 23;
      d->setDrawColor(0); d->drawRBox(hx - 41, 21, 82, 43, 8); d->setDrawColor(1);     // Gesicht freihalten
      fEyes(ex, 34 + oy, 18, 19, bl);
      drawMuzzle(64 + offX * 0.4f, 47 + oy, MO_BIG);
      if (jan || count) {                                  // Neujahr: Jahreszahl, letzte Stunde: Countdown
        if (jan) snprintf(b, sizeof(b), "%d", tm.tm_year + 1900);
        else { int s = 3600 - tm.tm_min * 60 - tm.tm_sec; snprintf(b, sizeof(b), "%02d:%02d", s / 60, s % 60); }
        d->setFont(u8g2_font_helvB18_tf);
        int w = d->getStrWidth(b);
        fClear(64 - w / 2 - 3, 0, w + 6, 21);
        d->drawStr(64 - w / 2, 19, b);
      } else fPartyHat(hx, now);
      break;
    }
    case FE_VALENTINE: {
      fHearts(now, 6);
      for (int x = 0; x < 128; x++) d->drawPixel(x, (int)lroundf(3 + 5 * fabsf(sinf(x * PI / 32))));   // Girlande
      for (int i = 0; i < 4; i++) drawHeart(16 + i * 32 + sinf(now / 500.0f + i), 13, 4);
      float s = 11.0f * (1 + 0.10f * sinf(now / 170.0f));
      drawHeart(ex - 26, 33 + oy, s); drawHeart(ex + 26, 33 + oy, s);
      drawMuzzle(64 + offX * 0.4f, 46 + oy, MO_BIG);
      break;
    }
    case FE_HALLOWEEN: {                                  // Kürbisgesicht mit Fledermaus
      int fl = (int)(1.5f * sinf(now / 75.0f) + 1.0f * sinf(now / 47.0f));           // Kerzenflackern
      int y0 = 12, h = max(2, (int)((17 + fl) * bl));
      for (int s = -1; s <= 1; s += 2) {
        int cx = (int)ex + s * 28;
        d->drawTriangle(cx - 13, y0 + 18, cx + 14, y0 + 18, cx + s * -3, y0 + 18 - h);
      }
      d->drawTriangle(hx - 4, 38, hx + 5, 38, hx, 32);
      for (int x = -40; x <= 40; x++) {                   // gezacktes Grinsen
        float c = 1 - (x / 40.0f) * (x / 40.0f);
        int top = 43 + (int)(4 * c), bot = 43 + (int)((17 + fl * 0.5f) * c);
        int zt = (x + 48) % 16; if (zt < 6) top += min(5, (3 - abs(zt - 3)) * 2);
        int zb = (x + 56) % 16; if (zb < 6) bot -= min(5, (3 - abs(zb - 3)) * 2);
        if (bot >= top) d->drawVLine(hx + x, top, bot - top + 1);
      }
      int bx = (int)(now / 28 % 190) - 30;
      fBat(bx, 6 + (int)(3 * sinf(now / 300.0f)), now);
      break;
    }
    case FE_CARNIVAL: {                                   // Clown
      fConfetti(now, 22);
      fClear(hx - 43, 12, 86, 52);
      for (int s = -1; s <= 1; s += 2) {
        int cx = (int)ex + s * 28, cy = (int)(30 + oy);
        d->drawTriangle(cx - 4, cy - 8, cx + 5, cy - 8, cx, cy - 18);
        d->drawTriangle(cx - 4, cy + 8, cx + 5, cy + 8, cx, cy + 18);
        d->setDrawColor(0); d->drawFilledEllipse(cx, cy, 11, 11); d->setDrawColor(1);
      }
      fEyes(ex, 30 + oy, 17, 17, bl);
      int nx = (int)lroundf(64 + offX * 0.4f), ny = (int)(41 + oy);
      d->drawDisc(nx, ny, 7); d->setDrawColor(0); d->drawDisc(nx - 2, ny - 3, 1); d->setDrawColor(1);
      const uint8_t LO = U8G2_DRAW_LOWER_LEFT | U8G2_DRAW_LOWER_RIGHT;
      d->drawFilledEllipse(nx, ny + 9, 17, 11, LO);
      d->setDrawColor(0); d->drawFilledEllipse(nx, ny + 9, 13, 6, LO); d->setDrawColor(1);
      d->drawBox(hx - 11, 0, 22, 11); d->drawRBox(hx - 18, 11, 36, 3, 1);            // kleiner Hut mit Blume
      d->setDrawColor(0); d->drawHLine(hx - 11, 8, 22); d->setDrawColor(1);
      d->drawLine(hx + 12, 9, hx + 17, 5); d->drawDisc(hx + 18, 4, 2);
      break;
    }
    case FE_EASTER: {                                     // Hasenohren, Hasenzähne, Eier
      int w = (int)lroundf(1.5f * sinf(now / 800.0f));
      for (int s = -1; s <= 1; s += 2) {
        int cx = hx + s * 13 + w;
        d->drawFilledEllipse(cx, 8, 8, 18);
        d->setDrawColor(0); d->drawFilledEllipse(cx, 9, 4, 13); d->setDrawColor(1);
      }
      fClear(hx - 22, 23, 44, 6);
      fEyes(ex, 34 + oy, 18, 19, bl);
      int mx = (int)lroundf(64 + offX * 0.4f), ny = (int)(43 + oy);
      drawMuzzle(mx, ny, MO_BIG);
      d->setDrawColor(0); d->drawBox(mx - 5, ny + 10, 11, 9); d->setDrawColor(1);
      d->drawHLine(mx - 5, ny + 10, 11); d->drawBox(mx - 4, ny + 11, 4, 6); d->drawBox(mx + 1, ny + 11, 4, 6);
      for (int s = -1; s <= 1; s += 2) for (int k = 0; k < 2; k++) d->drawLine(mx + s * 13, ny + 3 + k * 4, mx + s * 22, ny + 1 + k * 7);
      fEgg(9, 53, now, 0); fEgg(118, 53, now, 2);
      break;
    }
    case FE_MOTHER:
      fEyes(ex, 24 + oy, 21, 21, bl, true);
      drawMuzzle(64 + offX * 0.4f, 42 + oy, MO_BIG);
      drawBlush((int)ex - 27, 40); drawBlush((int)ex + 27, 40);
      fStemFlower(11, now, 0); fStemFlower(116, now, 2);
      drawHeart(64, 9 + sinf(now / 400.0f), 7);
      break;
    default:                                              // Geburtstag
      fConfetti(now, 16);
      fClear(hx - 41, 21, 82, 43);
      fEyes(ex, 34 + oy, 18, 19, bl, (now / 4000) % 2);
      drawMuzzle(64 + offX * 0.4f, 47 + oy, MO_BIG);
      fPartyHat(hx, now);
      fClear(0, 12, 20, 52); fBalloon(9, now);
      fClear(105, 36, 23, 28); fCake(116, now);
      break;
  }
}
