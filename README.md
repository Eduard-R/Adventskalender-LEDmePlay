# 🎄 LED-Matrix-Adventskalender

Ein digitaler Adventskalender auf einer **32×32 RGB-LED-Matrix**, gesteuert von einem **Arduino Mega 2560**. Jedes der 24 Türchen zeigt seine Nummer als weihnachtliche **Zuckerstange** (diagonale rot-weiße Streifen) vor einem winterlichen Hintergrund mit Schneeflocken, Stern, Schneedecke und einer Tannengirlande mit bunten Kugeln. Mit einem einzigen Taster wird zwischen den Türchen gewechselt.

<!-- Foto oder GIF des Kalenders hier einfügen, z. B.: -->
<!-- ![Adventskalender auf der LED-Matrix](docs/foto.jpg) -->

## Funktionen

- 24 Türchen in **einem einzigen Sketch**, kein Neuaufspielen pro Tag nötig
- Zahlen werden zur Laufzeit aus einem Font berechnet, es müssen keine 24 Pixelbilder gepflegt werden
- Zuckerstangen-Muster über die Formel `(x + y) % 6`, leicht anpassbar
- Bedienung mit **einem Taster**:
  - kurzer Druck: nächstes Türchen (nach 24 wieder 1)
  - langer Druck (ab 0,8 s): ein Türchen zurück
- Das aktuelle Türchen wird im **EEPROM** gespeichert und nach einem Stromausfall wieder angezeigt
- Doppelpufferung (`swapBuffers`), dadurch flackerfreier Bildwechsel

## Hardware

| Bauteil | Hinweis |
|---|---|
| Arduino Mega 2560 | Flash und RAM reichen deutlich aus |
| 32×32 RGB-LED-Matrix (HUB75) | kompatibel zur Bibliothek `RGBmatrixPanel` |
| Taster | zwischen Pin 42 und GND |
| 5-V-Netzteil | ausreichend dimensioniert: helle Bilder mit viel Weiß ziehen mehrere Ampere |

### Pinbelegung

| Signal | Arduino-Pin |
|---|---|
| CLK | 50 |
| LAT | 10 |
| OE | 51 |
| A / B / C / D | A0 / A1 / A2 / A3 |
| Taster | 42 (interner Pullup, Taster gegen GND) |

Die RGB-Datenpins richten sich nach der verwendeten Version der Bibliothek `RGBmatrixPanel` für den Mega. Bitte dort nachsehen und die Matrix entsprechend anschließen.

## Software

Benötigte Bibliotheken (über den Bibliotheksverwalter der Arduino-IDE installierbar):

- [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library)
- [RGBmatrixPanel](https://github.com/adafruit/RGB-matrix-Panel)
- `EEPROM` (Teil der Arduino-Installation)

## Installation

1. Repository klonen oder als ZIP herunterladen.
2. Der Sketch-Ordner muss **genauso heißen wie die `.ino`-Datei** darin, zum Beispiel `Adventskalender/Adventskalender.ino`. Liegen mehrere `.ino`-Dateien im selben Ordner, fasst die Arduino-IDE sie zu einem Sketch zusammen und der Compiler meldet „redefinition“-Fehler.
3. In der Arduino-IDE als Board **Arduino Mega or Mega 2560** und Prozessor **ATmega2560** wählen.
4. Den richtigen **COM-Port** des Boards auswählen (nicht COM1) und hochladen.

## Anpassen

| Was | Wo |
|---|---|
| Anzahl der Türchen | `#define ANZAHL 24` |
| Dauer des langen Tastendrucks | `#define LANG_MS 800` |
| Taster-Pin | `#define TASTER_PIN 42` |
| Streifenmuster der Zuckerstange | Funktion `streifenFarbe()` |
| Menge an Schneeflocken | Funktion `zeichneHintergrund()`, Modulo-Wert `41` (kleiner = mehr Flocken) |
| Schriftart der Zahlen | Include `Fonts/FreeSansBold12pt7b.h` und `canvas.setFont(...)` |
| Helligkeit / Stromverbrauch | Farbwerte in `Color333(r, g, b)` (Werte 0 bis 7 je Kanal) |

## So funktioniert es

Die Zahl des Türchens wird mit einem Adafruit-GFX-Font zunächst in einen unsichtbaren 1-Bit-Puffer (`GFXcanvas1`) gezeichnet. Anschließend wird jedes gesetzte Pixel mit dem diagonalen Streifenmuster eingefärbt und auf die Matrix übertragen. Hintergrund (Schnee, Stern, Schneedecke, Girlande) wird rein rechnerisch erzeugt. So belegt der Sketch kaum Speicher und lässt sich einfach verändern.

## Mögliche Erweiterungen

- Echtzeituhr (z. B. DS3231), damit automatisch das Türchen des aktuellen Tages angezeigt wird
- Zusätzliche Animationen, etwa fallender Schnee oder blinkende Girlandenlichter
- Eigene Motive pro Türchen

## Lizenz
[MIT](https://choosealicense.com/licenses/mit/).
