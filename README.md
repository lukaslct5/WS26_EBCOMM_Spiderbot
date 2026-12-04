# SpideyLeg

Mit `walk 3` macht der Hexapod drei Vorwärtsschritte. Die Beine 1, 3 und 5 bilden eine Dreiergruppe, die Beine 2, 4 und 6 die andere. Eine Gruppe hebt die Füße an und setzt sie nach vorne, während die andere den Roboter trägt. Vor und nach den gezählten Schritten bringt jeweils eine Übergangsbewegung die Füße in die passende Position.

Mit einer einzelnen Zahl von 1 bis 6 lässt sich weiterhin ein einzelnes Bein testen. In C++ stehen dafür `walkForward(3);` und `moveLeg(3);` in `LegControl.h`.

## Auf dem Raspberry Pi

Du brauchst Debian oder Raspberry Pi OS mit aktiviertem I²C und Zugriff auf `/dev/i2c-1`. Die I²C-Kommunikation verwendet `libi2c` aus dem Paket `libi2c-dev`. Stütze den Roboter beim ersten Test so ab, dass die Beine frei beweglich sind, und starte mit einem Schritt.

```bash
sudo apt install cmake g++ libi2c-dev
bash build/build-linux.sh
./build/native/spidey-leg --dry-run walk 2
./build/native/spidey-leg walk 1
```

Das Skript erzeugt den CMake-Build unter `build/native` und führt die Tests aus. In `build/linux-arm64` und `build/linux-armhf` liegen die mit glibc 2.28 als Ziel gebauten Programme für 64-Bit-Linux und 32-Bit-Linux (ARMv7, Hard Float). Für den direkten Start dieser Programme genügt die Laufzeitbibliothek aus `sudo apt install libi2c0`.

Das Archiv `build/SpideyLeg-linux.tar.gz` enthält Projekt, Programme und Skript mit Linux-Dateirechten. Wenn du die Dateien einzeln von Windows kopierst, kannst du das Skript mit `bash build/build-linux.sh` starten.

Bei `walk` ohne Zahl ist ein Schritt voreingestellt. Erlaubt sind 1 bis 100 Schritte. Ohne Unterbefehl und ohne Nummer fragt das Programm nach dem Bein. `--dry-run` gibt Controlleradresse, lokalen Kanal und Winkel jedes Servobefehls aus und funktioniert auch unter Windows.

CTest prüft den Wechsel der Dreiergruppen, die Kanalfolge aller sechs Beine, die Rückkehr in die Standposition und die I²C-Registerzugriffe am simulierten Bus. Die Tests benötigen weder den Roboter noch ein angeschlossenes Shield.

| Bein | Position | Globale Kanäle für innen, Mitte und außen |
| --- | --- | --- |
| 1 | vorne links | 15, 14, 13 |
| 2 | Mitte links | 12, 11, 10 |
| 3 | hinten links | 9, 8, 31 |
| 4 | vorne rechts | 16, 17, 18 |
| 5 | Mitte rechts | 19, 20, 21 |
| 6 | hinten rechts | 22, 23, 27 |

Die Zuordnung folgt `Spider/Spider.md` und der Servo-Demo `Samples/TestApp/src/PCA9685test.cpp` im ursprünglichen RaspiLib-Projekt. Kanäle 0–15 liegen auf `0x41`, Kanäle 16–31 auf `0x40`. Bein 3 nutzt beide Controller. Prüfe die Zuordnung beim ersten Lauf an deiner Verdrahtung.

Die Demo betreibt die PCA9685 mit 50 Hz. Die Winkel entsprechen wie im ursprünglichen Treiber einem Pulsbereich von 500 bis 2500 µs. Ausgangs- und Hubstellung sind aus `SpiderTest/LegTest.cpp` abgeleitet. SpideyLeg überträgt die Registerdaten über den Linux-I²C-Bus.

Die PWM-Frequenz gilt pro Controller. Wenn ein Controller erst auf 50 Hz umgestellt werden muss, unterbricht das kurz alle seine PWM-Ausgänge. Nach dem Lauf hält der Controller die zuletzt angeforderte Stellung.
