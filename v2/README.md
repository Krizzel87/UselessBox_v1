# UselessBox v2

Keine Box mit vielen Funktionen, sondern **ein kleines Wesen, das in einer Kiste wohnt**. Es hat Launen, ein Gedächtnis und Freunde. Du legst den Schalter um, die Box legt ihn zurück, und wie sie das tut, hängt davon ab, was du vorher mit ihr gemacht hast.

Der vollständige Plan mit allen Tabellen steht in [MASTERPLAN.md](MASTERPLAN.md).

## Stand

**Etappe 1 (der Körper) ist programmiert:** Die Box legt den Schalter zurück, liest ihre Sensoren, steuert Servos, Licht, Ton, Vibration und Display, schreibt ein Debug-Log, ruht und lässt sich per WLAN aktualisieren. Die Firmware kompiliert, die Kernlogik ist am PC getestet, **auf echter Hardware ist noch nichts ausprobiert.**

**Etappe 2 (die Seele) ist angefangen:** Die Box hat sieben Wutstufen, reagiert auf Schalter, Berührung und Annäherung mit Szenen aus Dateien und beruhigt sich wieder.

Alles andere unter „Was die Box einmal kann“ ist **geplant und noch nicht programmiert**, auch die anderen Modi, die Beziehung, das Menü und verzweigte Abläufe.

## Fünf Regeln

1. **Der Schalter gewinnt immer.**
2. **Die Pause macht den Witz:** zögern, anschauen, dann zuschlagen.
3. **Erst Körper, dann Ton, dann Display:** auch stumm muss es komisch sein.
4. **Selten bleibt selten:** nie vorhersehbar.
5. **Nichts blockiert:** Jedes Warten hat ein Ende.

## Was die Box einmal kann

| Bereich | Inhalt |
|---|---|
| Modi | Ärger, Verliebt, Party, Freude, Traurig, Angst, je 7 Stufen |
| Gefühle | kurze Zwischentöne wie Neugier, Stolz, Trotz oder Eifersucht |
| Themes | Handwerker, Katze, Roboter, Pirat, Zauberer, Stickman, Retro-Angler, Feuerwehr, Dieb |
| Minispiele | Timing, Abstand, Nachmachen; Start durch dreimal Umlegen auf dem Höhepunkt |
| Geheimnisse | Truhe und SpaceTrash |
| Freunde | Boxen finden sich per ESP-NOW und spielen miteinander |
| Szenen | Abläufe als Dateien, mit Verzweigungen, ohne neuen Code |
| Netzwerk | MQTT für Wetter, RSS, YouTube-Zahlen und Stream-Ereignisse |

## Etappen

| Etappe | Inhalt | Fertig, wenn | Stand |
|---|---|---|---|
| 1 Körper | Treiber, Testprogramm, Armsperre, Log, Stromschalter, Dösen | 100 Schaltvorgänge ohne Neustart, Touch und Abstand zuverlässig | programmiert, Hardwaretest offen |
| 2 Seele | Szenendateien, Ärger und Verliebt, Beziehung, Menü | eine halbe Stunde spielen ohne Eintönigkeit | Regie, Szenendateien und Ärger fertig, Rest offen |
| 3 Handwerker | Gesichter, Sprüche, erstes Spiel | jemand Fremdes lacht | offen |
| 4 Geheimnisse | Truhe, SpaceTrash, Freude, Traurig, Angst | wird gefunden, aber nicht sofort | offen |
| 5 Freunde | zwei, dann fünf Boxen, Party, Tiefschlaf | Begegnung und Abschied klappen | offen |
| 6 Themes | acht weitere Themes | neues Theme ohne Codeänderung | offen |
| 7 Netzwerk | MQTT und Anzeigen | Box läuft auch ohne Netz | offen |

## Etappe 1 aufbauen

### Anschließen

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

#### Servo-Stromschalter (High-Side)

- P-Kanal-MOSFET (Logic-Level, mind. 3 A): **Source** an +5 V, **Drain** an die Plusleitung der Servos.
- **Gate** über 10 kΩ an +5 V (dadurch standardmäßig aus) und an den Kollektor des NPN.
- NPN: Emitter an GND, 10 kΩ von der Basis nach GND.
- Fertige „MOSFET-Module“ schalten meist die Masse und passen hier **nicht**.

Ohne MOSFET zum Ausprobieren: Servos direkt an 5 V, GPIO 12 bleibt frei.

**Alle Pins, Schwellwerte und Zeiten stehen in `include/config.h`.** Für Werte, die du auch in der Box ändern kannst (`eich`, `schwelle`, `kurve`), gewinnt die zuletzt geänderte Angabe. `vorgaben` verwirft alles Gespeicherte.

### Erster Start

1. VS Code mit der Erweiterung **pioarduino** installieren, diesen Ordner öffnen.
2. Board am USB-Anschluss **„UART"** anstecken.
3. `pio run -t upload` (Programm), `pio run -t uploadfs` (Szenen), dann `pio device monitor`.
4. Beim Start nicht den Schalter anfassen (Touch wird geeicht).

**Zuerst ohne montierte Servohebel testen.** Die Startwinkel stammen aus v1 und müssen zu deiner Mechanik passen.

### Servos einstellen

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

### Szenen

Jede Szene ist eine Datei in `data/szenen/`, benannt nach Auslöser, Wutstufe und Variante, z. B. `schalter_3_a.json`. Gibt es mehrere Varianten, wählt die Box zufällig, nie zweimal dieselbe hintereinander.

```json
{"schritte":[
  {"licht":"gelb"},
  {"deckel":100,"ms":400,"kurve":"quadratic_in"},
  {"druecken":500},
  {"deckel":0,"ms":120}
]}
```

| Schritt | Wirkung |
|---|---|
| `deckel`, `arm`, `truhe` | Ziel in Prozent, `ms` Dauer, `kurve` optional, `"mit":true` wartet nicht |
| `druecken` | Arm fährt in so vielen ms zum Schalter und bleibt, bis er umgelegt ist |
| `warten` | Pause in ms |
| `warte_auf` | `nah`, `weg` oder `touch`, mit `max_ms` |
| `licht` | aus, blau, cyan, gruen, gelb, magenta, rot, weiss |
| `ton`, `brumm` | Hertz mit `ms` bzw. Vibration in ms |
| `wiederhole` | Anzahl, mit eigener Liste `schritte` |

Jede `schalter`-Szene braucht ein `druecken`. Armsperre, Zeitlimit und Schaltervorrang stehen im Code und gelten für jede Datei. Fehlerhafte Dateien meldet das Log, dann läuft eine Standardszene. Nach jeder Änderung: `pio run -t uploadfs`.

**Wut:** Schalten und Necken (anfassen und loslassen) steigern sie, alle 20 s Ruhe sinkt sie um eine Stufe. Die Werte stehen unter `wut` in `config.h`.

### Befehle

`hilfe` zeigt alle. Die wichtigsten: `status`, `wut 5`, `szene schalter 5`, `kurve 0..13`, `led R G B`, `ton 440`, `brumm`, `touch eichen`, `touch schwelle 15 8`, `naehe schwelle 160`.

**Log:** `log sensor 4`, `log alle 2`, `log zeigen`. Stufen 0 (aus) bis 5 (alles), Bereiche: servo, sensor, regie, funk, ton, akku, system.

**Ruhe:** Nach 5 Minuten geht das Display aus und die LED wird gedimmt (`dimmen 300`). Dösen ist zusätzlich möglich: `schlaf an`, `schlaf nach 600`. Standard ist aus, am Netzteil döst die Box nie. Beide Zeiten gelten bis zum Neustart. Schalter weckt sofort, Hand und Berührung nach etwa 0,3 s, Klopfen beim Dösen noch nicht zuverlässig. Befehle beim Dösen können verloren gehen: erst eine leere Zeile schicken.

**Update per WLAN:** `wlan name X`, `wlan pass X`, `otapass X` (mind. 8 Zeichen), `wartung an`. IP aus dem Log in `platformio.ini` eintragen, Umgebungsvariable `UBOX_OTAPASS` setzen, `pio run -e box_ota -t upload` (Szenen: `-t uploadfs`).

### Code lesen, in dieser Reihenfolge

| Datei | Was du lernst |
|---|---|
| `src/main.cpp` | Hauptschleife ohne `delay`-Warten, Neustartgrund |
| `lib/kern/entprellen.h` | warum Schalter prellen |
| `lib/kern/regie.cpp` | Zustandsautomat und Schrittkette |
| `lib/kern/stimmung.h` | Wutstufen mit Zufall |
| `lib/kern/szene.cpp` | JSON lesen und prüfen |
| `src/verhalten.cpp` | Auslöser, Dateisystem, Szenenwahl |
| `lib/kern/mechanik.cpp` | Bewegungen über die Zeit, Armsperre |
| `src/servos.cpp` | PWM: Impulsbreite wird Winkel |
| `src/sensoren.cpp` | I2C-Register, Hysterese, Touch-Ruhewert |
| `lib/kern/touch.h`, `lib/kern/ruhe.h` | Hysterese und Zeitstufen |
| `src/schlaf.cpp` | Light Sleep und Weckquellen |

Tests am PC: `pio test -e pc`.

### Übung: eine neue Bewegung

In `src/konsole.cpp`, Funktion `befehl`, vor dem letzten `else` einfügen:

```cpp
} else if (w == "linsen") {
  mechanik.fahre(DECKEL, 30, 1500, einst.kurve, millis());
```

Hochladen, `auto aus`, `linsen`. Dann Höhe, Dauer und Kurve ändern. Frage zum Knobeln: Warum fährt `arm 50` nicht, wenn der Deckel zu ist? (Antwort in `mechanik.cpp`.)

### Übung: eine eigene Szene

Lege `data/szenen/naehe_1_b.json` an, lade sie mit `uploadfs` hoch und probiere `wut 1`, dann die Hand nähern.

### Prüfpunkt für Etappe 1

- [ ] 100-mal schalten ohne Neustart (`status` zeigt „Erfolge" und Laufzeit)
- [ ] Touch und Näherung reagieren zuverlässig
- [ ] Kein „Spannungseinbruch" im Start-Log
- [ ] Servo-Strom geht 1 s nach der Fahrt aus (`log servo 4`)
- [ ] `schlaf an`: Box wacht durch Schalter, Hand und Berührung auf
