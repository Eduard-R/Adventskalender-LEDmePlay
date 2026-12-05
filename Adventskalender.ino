#include <Adafruit_GFX.h>
#include <RGBmatrixPanel.h>
#include <EEPROM.h>
#include <avr/pgmspace.h>
#include <Fonts/FreeSansBold12pt7b.h>

// ---------------- Matrix-Pins (wie in deiner Vorlage) ----------------
#define CLK 50
#define LAT 10
#define OE  51
#define A   A0
#define B   A1
#define C   A2
#define D   A3

// ---------------- Einstellungen ----------------
#define TASTER_PIN   43      // Taster gegen GND (interner Pullup)
#define ANZAHL       24      // Anzahl Tuerchen
#define EEPROM_ADR   0       // hier wird das aktuelle Tuerchen gespeichert
#define ENTPRELL_MS  40
#define LANG_MS      800     // ab dieser Dauer gilt ein Druck als "lang"

RGBmatrixPanel matrix(A, B, C, D, CLK, LAT, OE, true);

uint8_t tuer = 1;

// ---------------- Zeichenfunktionen ----------------

void zeichneHintergrund() {
  uint16_t weiss = matrix.Color333(7, 7, 7);
  uint16_t grau  = matrix.Color333(2, 2, 2);
  uint16_t gelb  = matrix.Color333(7, 7, 0);

  // Schneeflocken (feste, pseudozufaellige Verteilung)
  for (int y = 0; y < 27; y++) {
    for (int x = 0; x < 32; x++) {
      unsigned int h = ((unsigned int)x * 73u + (unsigned int)y * 151u
                        + (unsigned int)x * y * 31u) % 41u;
      if (h == 0) matrix.drawPixel(x, y, weiss);
      else if (h == 1) matrix.drawPixel(x, y, grau);
    }
  }

  // Stern oben rechts
  for (int y = 0; y <= 4; y++) matrix.drawPixel(29, y, gelb);
  for (int x = 27; x <= 31; x++) matrix.drawPixel(x, 2, gelb);
  matrix.drawPixel(29, 2, weiss);

  // Schneedecke (Zeile 27)
  for (int x = 0; x < 32; x++) {
    matrix.drawPixel(x, 27, (x * 5 % 11 == 0) ? grau : weiss);
  }

  // Tannengirlande (Zeilen 28-31) mit bunten Kugeln
  uint16_t gruen  = matrix.Color333(0, 7, 0);
  uint16_t dgruen = matrix.Color333(0, 3, 0);
  uint16_t rot    = matrix.Color333(7, 0, 0);
  uint16_t blau   = matrix.Color333(0, 0, 7);
  uint16_t magenta = matrix.Color333(7, 0, 5);

  for (int x = 0; x < 32; x++) {
    matrix.drawPixel(x, 28, (x & 1) ? gruen : dgruen);

    int m = x % 8;
    bool gerade = ((x / 8) % 2 == 0);
    uint16_t farbe = gruen;
    if (m == 2) farbe = gerade ? rot : blau;
    else if (m == 5) farbe = gerade ? gelb : magenta;
    matrix.drawPixel(x, 29, farbe);

    matrix.drawPixel(x, 30, (x & 1) ? dgruen : gruen);
    matrix.drawPixel(x, 31, dgruen);
  }
}

GFXcanvas1 canvas(32, 32);   // unsichtbarer Puffer fuer die Zahl

// Zuckerstange: 2 Pixel weiss, 4 Pixel rot, diagonal
uint16_t streifenFarbe(int x, int y) {
  return ((x + y) % 6 < 2) ? matrix.Color333(7, 7, 7)
                           : matrix.Color333(7, 0, 0);
}

void zeichneZahl(uint8_t n) {
  char text[3];
  itoa(n, text, 10);

  canvas.fillScreen(0);
  canvas.setFont(&FreeSansBold12pt7b);
  canvas.setTextColor(1);
  canvas.setTextWrap(false);

  // Zahl mittig in den Bereich zwischen Stern (oben) und Schneedecke (unten)
  int16_t x1, y1;
  uint16_t tw, th;
  canvas.getTextBounds(text, 0, 0, &x1, &y1, &tw, &th);
  int16_t cx = (32 - (int16_t)tw) / 2 - x1;
  int16_t cy = (15 - (int16_t)(th / 2)) - y1;
  canvas.setCursor(cx, cy);
  canvas.print(text);

  // Jedes gesetzte Pixel mit dem Streifenmuster auf die Matrix uebertragen
  for (int y = 0; y < 32; y++) {
    for (int x = 0; x < 32; x++) {
      if (canvas.getPixel(x, y)) {
        matrix.drawPixel(x, y, streifenFarbe(x, y));
      }
    }
  }
}

void zeichneTuerchen(uint8_t n) {
  matrix.fillScreen(0);
  zeichneHintergrund();
  zeichneZahl(n);
  matrix.swapBuffers(false);
}

void zeigeTuer(uint8_t n) {
  tuer = n;
  EEPROM.update(EEPROM_ADR, tuer);
  zeichneTuerchen(tuer);
}

// ---------------- Setup / Loop ----------------
void setup() {
  pinMode(TASTER_PIN, INPUT_PULLUP);
  matrix.begin();

  uint8_t gespeichert = EEPROM.read(EEPROM_ADR);
  if (gespeichert < 1 || gespeichert > ANZAHL) gespeichert = 1;
  zeigeTuer(gespeichert);
}

bool gedrueckt = false;
bool langErkannt = false;
unsigned long tDruck = 0;
unsigned long tLoslassen = 0;

void loop() {
  bool unten = (digitalRead(TASTER_PIN) == LOW);
  unsigned long jetzt = millis();

  if (unten && !gedrueckt && (jetzt - tLoslassen > ENTPRELL_MS)) {
    gedrueckt = true;
    langErkannt = false;
    tDruck = jetzt;
  }
  else if (unten && gedrueckt && !langErkannt && (jetzt - tDruck >= LANG_MS)) {
    langErkannt = true;                                   // langer Druck: zurueck
    zeigeTuer(tuer <= 1 ? ANZAHL : tuer - 1);
  }
  else if (!unten && gedrueckt && (jetzt - tDruck > ENTPRELL_MS)) {
    gedrueckt = false;
    tLoslassen = jetzt;
    if (!langErkannt) {                                   // kurzer Druck: weiter
      zeigeTuer(tuer >= ANZAHL ? 1 : tuer + 1);
    }
  }
}