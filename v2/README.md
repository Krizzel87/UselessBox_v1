# UselessBox v2, Etappe 1: der Körper

Die Box legt den Schalter zurück, liest ihre Sensoren, schreibt ein Debug-Log und nimmt Befehle am PC an. Stimmungen, Szenen und Funk kommen in späteren Etappen.

**Stand:** kompiliert für den ESP32-S3, Kernlogik am PC getestet, **noch nicht auf Hardware ausprobiert.**

## Anschließen

Alle GND-Leitungen (Board, Servo-Netzteil, Module) verbinden. Nicht alles muss dran sein, fehlende I2C-Module meldet das Log.

| Bauteil | Anschluss | Darauf achten |
|---|---|---|
| Schalter | GPIO 4 und GND | kein Widerstand nötig, Pull-up ist intern |
| Touch | Schaltergehäuse an GPIO 1 | nur dieser eine Draht |
| Servo Deckel / Arm / Truhe | Signal an GPIO 5 / 6 / 10 | **eigene 5 V** (Wandler mit 3 A), nicht vom 3V3-Pin; dicker Elko (ca. 1000 µF) hinter dem Stromschalter |
| Servo-Stromschalter | GPIO 12 → 1 kΩ → Basis NPN; Kollektor an Gate des P-MOSFET | siehe unten |
| Netzteil-Erkennung | 5 V vom Lade-/USB-Eingang → 10 kΩ → GPIO 14 → 20 kΩ → GND | optional; ohne gilt „Akku“ |
| RGB-LED WS2812B | DIN an GPIO 7, VCC an 3V3 | |
| OLED, APDS-9960, MPU6050 | SDA 8, SCL 9, VCC 3V3 | Adressen 0x3C, 0x39, 0x68 |
| Verstärker MAX98357A | BCLK 15, LRC 16, DIN 17, SD 13 | SD schaltet den Verstärker ab |
| Vibrationsmotor | GPIO 11 → 1 kΩ → Basis eines NPN-Transistors | Freilaufdiode über den Motor, 10 kΩ von Basis nach GND. **Nie direkt an den Pin.** |
| Akkumessung | Akku+ → 100 kΩ → GPIO 2 → 100 kΩ → GND | nur für eine Li-Ion-Zelle (max. 4,2 V). Ohne Teiler zeigt der Wert Unsinn. |

### Servo-Stromschalter (High-Side)

- P-Kanal-MOSFET (Logic-Level, mind. 3 A): **Source** an +5 V, **Drain** an die Plusleitung der Servos.
- **Gate** über 10 kΩ an +5 V (dadurch standardmäßig aus) und an den Kollektor des NPN.
- NPN: Emitter an GND, 10 kΩ von der Basis nach GND.
- Fertige „MOSFET-Module“ schalten meist die Masse und passen hier **nicht**.

Ohne MOSFET zum Ausprobieren: Servos direkt an 5 V, GPIO 12 bleibt frei.

**Alle Pins, Schwellwerte und Zeiten stehen in `include/config.h`.** Für Werte, die du auch in der Box ändern kannst (`eich`, `schwelle`, `kurve`), gewinnt die zuletzt geänderte Angabe. `vorgaben` verwirft alles Gespeicherte.

## Erster Start

1. VS Code mit der Erweiterung **pioarduino** installieren, diesen Ordner öffnen.
2. Board am USB-Anschluss **„UART"** anstecken.
3. `pio run -t upload`, dann `pio device monitor`.
4. Beim Start nicht den Schalter anfassen (Touch wird geeicht).

**Zuerst ohne montierte Servohebel testen.** Die Startwinkel stammen aus v1 und müssen zu deiner Mechanik passen.

## Servos einstellen

```
auto aus
deckel 100          fährt auf den "auf"-Winkel
eich deckel auf 55  Winkel ändern, bis es passt
arm 100 1000        geht nur bei offenem Deckel
eich arm auf 140    in kleinen Schritten, nicht gegen den Anschlag
arm 0
deckel 0
eich deckel zu 100
auto an
```

## Befehle

`hilfe` zeigt alle. Die wichtigsten: `status`, `kurve 0..13`, `led R G B`, `ton 440`, `brumm`, `touch eichen`, `touch schwelle 15 8`, `naehe schwelle 160`.

**Log:** `log sensor 4`, `log alle 2`, `log zeigen`. Stufen 0 (aus) bis 5 (alles), Bereiche: servo, sensor, regie, funk, ton, akku, system.

**Ruhe:** Nach 5 Minuten geht das Display aus und die LED wird gedimmt (`dimmen 300`). Dösen ist zusätzlich möglich: `schlaf an`, `schlaf nach 600`. Standard ist aus, am Netzteil döst die Box nie. Beide Zeiten gelten bis zum Neustart. Schalter weckt sofort, Hand und Berührung nach etwa 0,3 s, Klopfen beim Dösen noch nicht zuverlässig. Befehle beim Dösen können verloren gehen: erst eine leere Zeile schicken.

**Update per WLAN:** `wlan name X`, `wlan pass X`, `otapass X` (mind. 8 Zeichen), `wartung an`. IP aus dem Log in `platformio.ini` eintragen, Umgebungsvariable `UBOX_OTAPASS` setzen, `pio run -e box_ota -t upload`.

## Code lesen, in dieser Reihenfolge

| Datei | Was du lernst |
|---|---|
| `src/main.cpp` | Hauptschleife ohne `delay`-Warten, Neustartgrund |
| `lib/kern/entprellen.h` | warum Schalter prellen |
| `lib/kern/schalterfahrt.cpp` | Zustandsautomat: ein Schritt nach dem anderen |
| `lib/kern/mechanik.cpp` | Bewegungen über die Zeit, Armsperre |
| `src/servos.cpp` | PWM: Impulsbreite wird Winkel |
| `src/sensoren.cpp` | I2C-Register, Hysterese, Touch-Ruhewert |
| `lib/kern/touch.h`, `lib/kern/ruhe.h` | Hysterese und Zeitstufen |
| `src/schlaf.cpp` | Light Sleep und Weckquellen |

Tests am PC: `pio test -e pc`.

## Übung: eine neue Bewegung

In `src/konsole.cpp`, Funktion `befehl`, vor dem letzten `else` einfügen:

```cpp
} else if (w == "linsen") {
  mechanik.fahre(DECKEL, 30, 1500, einst.kurve, millis());
```

Hochladen, `auto aus`, `linsen`. Dann Höhe, Dauer und Kurve ändern. Frage zum Knobeln: Warum fährt `arm 50` nicht, wenn der Deckel zu ist? (Antwort in `mechanik.cpp`.)

## Prüfpunkt vor Etappe 2

- [ ] 100-mal schalten ohne Neustart (`status` zeigt „Erfolge" und Laufzeit)
- [ ] Touch und Näherung reagieren zuverlässig
- [ ] Kein „Spannungseinbruch" im Start-Log
- [ ] Servo-Strom geht 1 s nach der Fahrt aus (`log servo 4`)
- [ ] `schlaf an`: Box wacht durch Schalter, Hand und Berührung auf
