#pragma once
// =====================================================================
//  Uhr-Design "Baustelle": Segment-Uhr, an der Bauarbeiter mit Leitern die Segmente umhängen.
//  Je geänderter Ziffer kommt ein Trupp. Vor dem Minutenwechsel (Phase 1) werden die überflüssigen Segmente von unten nach oben
//  abgenommen, danach (Phase 2) die fehlenden von oben nach unten aufgehängt. Abgenommene Segmente liegen unten bereit und werden
//  wiederverwendet; was fehlt, bringt der Trupp mit, was übrig bleibt, nimmt er wieder mit.
//  Alles wird aus der Zeit seit Phasenbeginn berechnet. Wird aus TeddyBuddy.ino eingebunden.
// =====================================================================
const int BU_X[4] = {6, 34, 74, 102}, BU_Y = 3, BU_GND = 62;   // Ziffern 20 x 45 px, Boden
const uint16_t BU_OUT = 8000, BU_IN = 9000;                    // Dauer der Phasen
const uint16_t BU_WALK = 2300, BU_RAISE = 500;
//                             a  b  c  d  e  f  g  = Bit 0 … 6
const uint8_t BU_SEG[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};
const uint8_t BU_UP[7] = {3, 4, 2, 6, 1, 5, 0};                // Reihenfolge von unten nach oben: d e c g b f a

void buPx(int x, int y) { x += ckOX; y += ckOY; if (x >= 0 && x < 128 && y >= 0 && y < 64) d->drawPixel(x, y); }

// Mitte, halbe Länge und Lage eines Segments
void buSegGeo(int dig, int s, float& cx, float& cy, float& half, bool& vert) {
  static const uint8_t GX[7] = {10, 18, 18, 10, 2, 2, 10}, GY[7] = {2, 12, 33, 43, 33, 12, 22};
  cx = BU_X[dig] + GX[s]; cy = BU_Y + GY[s];
  vert = s == 1 || s == 2 || s == 4 || s == 5;
  half = vert ? 8 : 6;
}
void buSegment(int dig, int s) {                               // hängendes Segment, 4 px dick mit spitzen Enden
  float cx, cy, h; bool v; buSegGeo(dig, s, cx, cy, h, v);
  for (int k = -2; k < 2; k++) {
    int in = (k == -2 || k == 1) ? 1 : 0, n = (int)h * 2 - 2 * in;
    if (v) d->drawVLine(ckOX + (int)cx + k, ckOY + (int)(cy - h) + in, n);
    else   d->drawHLine(ckOX + (int)(cx - h) + in, ckOY + (int)cy + k, n);
  }
}
void buBox(int x, int y, int w, int h) {                       // wie drawBox, am Bildrand sauber abgeschnitten
  x += ckOX; y += ckOY;
  int x2 = min(x + w, 128), y2 = min(y + h, 64); x = max(x, 0); y = max(y, 0);
  if (x2 > x && y2 > y) d->drawBox(x, y, x2 - x, y2 - y);
}
void buStack(int x, int k) {                                   // liegendes Segment k eines Stapels, unterstes bei y = 60/61
  d->setDrawColor(0); buBox(x - 7, BU_GND - 3 - k * 3, 14, 4);
  d->setDrawColor(1); buBox(x - 6, BU_GND - 2 - k * 3, 12, 2);
}
// Segment unterwegs, beliebig gedreht. Festkomma (1/256), weil der ESP32-C3 keine Gleitkomma-Einheit hat
void buBar(float fx, float fy, float half, float ang) {
  const int32_t X = (int32_t)(fx * 256), Y = (int32_t)(fy * 256), c = (int32_t)(cosf(ang) * 128), s = (int32_t)(sinf(ang) * 128);
  for (int pass = 0; pass < 2; pass++) {                       // erst schwarzer Rand, dann hell
    d->setDrawColor(pass);
    const int L = (int)(half * 2) + (pass ? 0 : 2), W = pass ? 4 : 6;   // in halben Pixeln
    for (int u = -L; u <= L; u++) for (int v = -W; v < W; v++) buPx((X + c * u - s * v) >> 8, (Y + s * u + c * v) >> 8);
  }
}

// Bauarbeiter mit Helm, 7 x 10 px, Füße bei fy. pose: 0/1 laufen, 2 stehen, 3/4 klettern, 5 Arme hoch, 6 sitzen
void buWorker(int x, int fy, int dir, int pose) {
  static const uint8_t TOP[3] = {0b0011100, 0b0111110, 0b1111111};
  uint8_t m[10] = {TOP[0], TOP[1], TOP[2], 0b0011010, 0b0011100, 0b0111110, 0b1011101, 0b0011100, 0b0010100, 0b0110110};
  switch (pose) {
    case 0: m[8] = 0b0010010; m[9] = 0b0100011; m[6] = 0b0111101; break;
    case 1: m[8] = 0b0011000; m[9] = 0b0011100; m[6] = 0b0111100; break;
    case 3: m[3] = 0b1011000; m[4] = 0b1011100; m[6] = 0b0011101; m[9] = 0b0100000; break;
    case 4: m[3] = 0b0011001; m[4] = 0b0011101; m[6] = 0b1011100; m[9] = 0b0000010; break;
    case 5: m[3] = 0b1011001; m[4] = 0b1011101; m[6] = 0b0011100; break;
    case 6: m[7] = 0b0011111; m[8] = 0b0000011; m[9] = 0; break;
  }
  for (int pass = 0; pass < 2; pass++) {
    d->setDrawColor(pass);
    for (int r = 0; r < 10; r++) for (int c = 0; c < 7; c++) {
      if (!((m[r] >> (dir >= 0 ? 6 - c : c)) & 1)) continue;
      int px = x - 3 + c, py = fy - 9 + r;
      if (pass) buPx(px, py);
      else for (int a = -1; a <= 1; a++) for (int b = -1; b <= 1; b++) buPx(px + a, py + b);
    }
  }
}
void buLadder(int cx, int top) {                               // stehende Leiter vom Boden bis top
  for (int y = top; y <= BU_GND; y++) { buPx(cx - 3, y); buPx(cx + 3, y); if ((BU_GND - y) % 4 == 2) for (int x = -2; x <= 2; x++) buPx(cx + x, y); }
}
void buLadderCarried(int x, int y) {                           // Leiter quer über der Schulter
  for (int k = -11; k <= 11; k++) { buPx(x + k, y); buPx(x + k, y + 3); if (k % 4 == 0) { buPx(x + k, y + 1); buPx(x + k, y + 2); } }
}
void buSpark(float x, float y, uint32_t now) {                 // Hammerschlag
  int r = 2 + (now / 60) % 3;
  for (int k = 0; k < 6; k++) { float a = k * 1.047f + (now / 60 % 2) * 0.5f; buPx((int)(x + cosf(a) * (r + 2)), (int)(y + sinf(a) * (r + 2))); }
}

struct BuPlan { uint8_t rem[7], add[7], nRem, nAdd, extra; };  // Arbeitsliste einer Ziffer
BuPlan buPlan(int8_t from, int8_t to) {
  BuPlan p; memset(&p, 0, sizeof(p));
  uint8_t a = from >= 0 && from <= 9 ? BU_SEG[from] : 0, b = to >= 0 && to <= 9 ? BU_SEG[to] : 0;
  for (int k = 0; k < 7; k++) { uint8_t s = BU_UP[k];     if ((a & ~b) >> s & 1) p.rem[p.nRem++] = s; }
  for (int k = 0; k < 7; k++) { uint8_t s = BU_UP[6 - k]; if ((b & ~a) >> s & 1) p.add[p.nAdd++] = s; }
  p.extra = p.nAdd > p.nRem ? p.nAdd - p.nRem : 0;
  return p;
}
// Fußhöhe auf der Leiter, um Segment s zu erreichen
float buFeet(int s) {
  float cx, cy, h; bool v; buSegGeo(0, s, cx, cy, h, v);
  return min((float)BU_GND, cy + (v ? 5 : 13));
}
uint32_t buSlot(int n, uint32_t room, uint32_t most) { return n ? min(most, room / n) : 0; }

void buPile(int cx, int n) { for (int k = 0; k < n; k++) buStack(cx - 8 + (k % 2), k); }
void buPileXY(int cx, int k, float& x, float& y) { x = cx - 8 + (k % 2); y = BU_GND - 0.5f - k * 3; }

// Eine Ziffer mitsamt Trupp. helper = zweiter Mann am Boden
void buDigit(int i, uint32_t now, uint32_t el, bool helper) {
  if (!ckChg[i] || ckPhase == 0) {
    int8_t dg = ckShown[i];
    if (dg >= 0 && dg <= 9) for (int s = 0; s < 7; s++) if (BU_SEG[dg] >> s & 1) buSegment(i, s);
    return;
  }
  int8_t from = ckPhase == 1 ? ckShown[i] : ckOld[i], to = ckPhase == 1 ? ckTarget[i] : ckShown[i];
  BuPlan p = buPlan(from, to);
  const int cx = BU_X[i] + 10, side = i < 2 ? -1 : 1;          // linke Ziffern: Trupp von links, rechte von rechts
  const int startX = side < 0 ? -18 - (1 - i) * 6 : 146 + (i - 2) * 6;
  const int TOPY = BU_Y + 9;
  uint8_t keep = BU_SEG[from] & BU_SEG[to];
  int walkPose = (now / 140) & 1;
  float feet = BU_GND, wx = cx; int pose = 2, dir = -side;
  int pile = 0, ladTop = BU_GND + 1; bool onLadder = false;
  int hammer = -1;                                             // Segment, an dem gerade gearbeitet wird
  float mvX = 0, mvY = 0, mvH = 6, mvA = 0; bool moving = false;

  if (ckPhase == 1) {
    const uint32_t t0 = BU_WALK + BU_RAISE, slot = buSlot(p.nRem, BU_OUT - t0 - 300, 1300);
    const uint32_t late = BU_OUT - t0 - p.nRem * slot > 1300 ? BU_OUT - t0 - p.nRem * slot - 1300 : 0;   // wenig zu tun: später kommen
    if (el < late) { for (int k = 0; k < p.nRem; k++) buSegment(i, p.rem[k]); for (int s = 0; s < 7; s++) if (keep >> s & 1) buSegment(i, s); return; }
    el -= late;
    for (int s = 0; s < 7; s++) if (keep >> s & 1) buSegment(i, s);
    if (el < BU_WALK) {                                        // Anmarsch
      wx = startX + (cx - startX) * (el / (float)BU_WALK); pose = walkPose;
      for (int k = 0; k < p.nRem; k++) buSegment(i, p.rem[k]);
      buLadderCarried((int)wx, BU_GND - 6);
      for (int k = 0; k < p.extra; k++) buStack((int)wx, k + 4);
      buWorker((int)wx, BU_GND, dir, pose);
      if (helper) buWorker((int)wx + side * 15, BU_GND, dir, 1 - walkPose);
      return;
    }
    pile = p.extra;
    if (el < t0) ladTop = BU_GND - (int)((BU_GND - TOPY) * (el - BU_WALK) / (float)BU_RAISE);
    else ladTop = TOPY;
    uint32_t t = el >= t0 ? el - t0 : 0;
    for (int k = 0; k < p.nRem; k++) {
      uint32_t det = k * slot + slot * 65 / 100;               // hier löst es sich
      if (el < t0 || t < det) { buSegment(i, p.rem[k]); continue; }
      float f = (t - det) / 450.0f;
      if (f >= 1) { pile++; continue; }
      float x0, y0, h, x1, y1; bool v; buSegGeo(i, p.rem[k], x0, y0, h, v); buPileXY(cx, pile, x1, y1);
      moving = true; mvX = x0 + (x1 - x0) * f; mvY = y0 + (y1 - y0) * f * f; mvH = h + (6 - h) * f; mvA = v ? PI / 2 * (1 - f) : f * PI;
    }
    if (el >= t0) {
      onLadder = true;
      int k = slot ? min((int)(t / slot), (int)p.nRem) : 0;
      float a = k == 0 ? BU_GND : buFeet(p.rem[k - 1]);        // von … nach
      bool work = k < p.nRem;
      float b = work ? buFeet(p.rem[k]) : buFeet(p.nAdd ? p.add[0] : 0);
      float f = work ? (t - k * slot) / (slot * 0.4f) : (t - p.nRem * slot) / 900.0f;
      f = constrain(f, 0.0f, 1.0f);
      feet = a + (b - a) * f;
      pose = f < 1 ? 3 + ((now / 130) & 1) : 2;
      if (f >= 1 && work && t < k * slot + slot * 65 / 100) { hammer = p.rem[k]; pose = 5; }
    }
  } else {
    const uint32_t t0 = 250, slot = buSlot(p.nAdd, 5400, 1300), done = t0 + p.nAdd * slot, down = done + 700, fold = down + 400;
    for (int s = 0; s < 7; s++) if (keep >> s & 1) buSegment(i, s);
    pile = p.nRem + p.extra;
    uint32_t t = el > t0 ? el - t0 : 0;
    for (int k = 0; k < p.nAdd; k++) {
      uint32_t a = k * slot, fix = a + slot * 55 / 100;
      if (el < t0 || t < a) continue;
      pile--;
      if (t >= fix) { if (t > fix + 260 || (t / 65) & 1) buSegment(i, p.add[k]); continue; }   // hängt, flackert kurz an
      float f = ckEase((t - a) / (float)(fix - a)), x0, y0, h, x1, y1; bool v;
      buSegGeo(i, p.add[k], x0, y0, h, v); buPileXY(cx, pile, x1, y1);
      moving = true; mvX = x1 + (x0 - x1) * f; mvY = y1 + (y0 - y1) * f; mvH = 6 + (h - 6) * f; mvA = v ? PI / 2 * f : 0;
    }
    if (el >= fold) {                                          // Abmarsch, Reste mitnehmen
      float f = min(1.0f, (el - fold) / (float)BU_WALK);
      if (f >= 1) return;
      wx = cx + (startX - cx) * f;
      buLadderCarried((int)wx, BU_GND - 6);
      for (int k = 0; k < pile; k++) buStack((int)wx, k + 4);
      buWorker((int)wx, BU_GND, side, walkPose);
      if (helper) buWorker((int)wx - side * 13, BU_GND, side, 1 - walkPose);
      return;
    }
    ladTop = el < down ? TOPY : TOPY + (int)((BU_GND - TOPY) * (el - down) / 400.0f);
    onLadder = el < down;
    float start = buFeet(p.nAdd ? p.add[0] : 0);
    if (el < done) {
      int k = slot ? min((int)(t / slot), (int)p.nAdd - 1) : 0;
      float a = k == 0 ? start : buFeet(p.add[k - 1]), b = buFeet(p.add[k]), f = constrain((t - k * slot) / (slot * 0.45f), 0.0f, 1.0f);
      feet = a + (b - a) * f;
      pose = f < 1 && a != b ? 3 + ((now / 130) & 1) : 5;
      if (t >= k * slot + slot * 55 / 100 && t < k * slot + slot * 90 / 100) hammer = p.add[k];
    } else if (el < down) {
      float a = p.nAdd ? buFeet(p.add[p.nAdd - 1]) : start;
      feet = a + (BU_GND - a) * (el - done) / 700.0f; pose = 3 + ((now / 130) & 1);
    }
  }
  if (ladTop <= BU_GND) buLadder(cx, ladTop);
  buPile(cx, pile);
  if (moving) buBar(mvX, mvY, mvH, mvA);
  if (helper) buWorker(cx + 9, BU_GND, -1, moving ? 5 : 2);
  buWorker(cx, (int)lroundf(onLadder ? feet : BU_GND), dir, pose);
  if (hammer >= 0) {
    float x, y, h; bool v; buSegGeo(i, hammer, x, y, h, v);
    buSpark(x, y, now);
  }
}

// Zwischen den Einsätzen: Schubkarre und Kaffeepause
void buIdle(uint32_t now, int ms) {                            // ms = Millisekunden in der Minute
  int pose = (now / 140) & 1;
  if (ms >= 12000 && ms < 21000) {                             // Schubkarre voller Segmente fährt durch
    int x = -20 + (ms - 12000) * 168 / 9000;
    buWorker(x, BU_GND, 1, pose);
    for (int k = 0; k < 9; k++) for (int r = 0; r < 4; r++) if (k >= r / 2 && k < 9 - r / 2) buPx(x + 6 + k, BU_GND - 6 + r);
    for (int k = 0; k < 4; k++) buPx(x + 3 + k, BU_GND - 4);
    for (int k = 0; k < 7; k++) buPx(x + 7 + k, BU_GND - 8);
    buPx(x + 9, BU_GND); buPx(x + 11, BU_GND); buPx(x + 10, BU_GND - 1); buPx(x + 10, BU_GND + 1); buPx(x + 7, BU_GND - 1);
  } else if (ms >= 25000 && ms < 48000) {                      // Kaffeepause unter dem Doppelpunkt
    int t = ms - 25000;
    if (t < 4000)       buWorker(-6 + t * 66 / 4000, BU_GND, 1, pose);
    else if (t > 19000) buWorker(60 - (t - 19000) * 66 / 4000, BU_GND, -1, pose);
    else {
      bool sip = (t / 700) % 5 == 0;
      buWorker(60, BU_GND + 1, 1, 6);
      int mx = sip ? 65 : 67, my = sip ? BU_GND - 6 : BU_GND - 3;
      for (int k = 0; k < 3; k++) { buPx(mx + k, my); buPx(mx + k, my + 1); buPx(mx + k, my + 2); }
      if (!sip) for (int k = 0; k < 4; k++) buPx(mx + 1 + (int)lroundf(sinf(now / 250.0f + k * 1.3f)), my - 2 - k);   // Dampf
    }
  }
}

void buDraw(uint32_t now) {
  struct timeval tv; gettimeofday(&tv, nullptr);
  struct tm tm; localtime_r(&tv.tv_sec, &tm);
  uint32_t el = since(ckT0);
  int n = 0; for (int i = 0; i < 4; i++) n += ckChg[i] ? 1 : 0;
  if (tm.tm_sec % 2 == 0) { d->drawBox(ckOX + 62, ckOY + BU_Y + 12, 4, 4); d->drawBox(ckOX + 62, ckOY + BU_Y + 30, 4, 4); }
  for (int x = 0; x < 128; x++) buPx(x, BU_GND + 1);           // Boden
  for (int i = 0; i < 4; i++) if (ckPhase == 0 || !ckChg[i]) buDigit(i, now, el, false);
  if (ckPhase == 0) { buIdle(now, tm.tm_sec * 1000 + tv.tv_usec / 1000); return; }
  for (int i = 0; i < 4; i++) if (ckChg[i]) buDigit(i, now, el, n <= 2);
  static const Note FX[] = {{1200, 15}, {0, 90}, {1200, 15}, {0, 90}, {1500, 25}};
  if (ckPhase == 2) ckSound(1, FX, 5);
}
