# SpideyLeg

Wähle eine Beinnummer von 1 bis 6. Das ausgewählte Bein geht in Ausgangsstellung, hebt sich kurz, schwenkt vor und zurück und kehrt zur Ausgangsstellung zurück. Aus C++ genügt `moveLeg(3);` aus `LegControl.h`.

## Auf dem Raspberry Pi

Du brauchst Raspberry Pi OS mit aktiviertem I²C und Zugriff auf `/dev/i2c-1`. Die I²C-Kommunikation verwendet `libi2c` aus dem Paket `libi2c-dev`. Stütze den Roboter beim ersten Lauf so ab, dass das ausgewählte Bein frei beweglich ist.

```bash
sudo apt install cmake g++ libi2c-dev
./build/build-linux.sh
./build/native/spidey-leg --dry-run 3
./build/native/spidey-leg 3
```

Das Skript erzeugt den CMake-Build unter `build/native` und führt die Tests aus. In `build/linux-arm64` und `build/linux-armhf` liegen die mit glibc 2.28 als Ziel gebauten Programme für 64-Bit-Linux und 32-Bit-Linux (ARMv7, Hard Float). Für den direkten Start dieser Programme genügt die Laufzeitbibliothek aus `sudo apt install libi2c0`.

Das Archiv `build/SpideyLeg-linux.tar.gz` enthält Projekt, Programme und Skript mit Linux-Dateirechten. Wenn du die Dateien einzeln von Windows kopierst, kannst du das Skript mit `bash build/build-linux.sh` starten.

Wenn du die Nummer weglässt, fragt das Programm nach dem Bein. Mit `--dry-run` gibt es für alle fünf Positionen die Controlleradresse, den lokalen Kanal und den Servowinkel aus. Der Probelauf funktioniert auch unter Windows.

CTest prüft die Bewegung für alle sechs Beine und simuliert I²C-Registerzugriffe. Dabei prüft es auch, dass Bein 3 keine Bewegungsbefehle erhält, wenn einer seiner beiden Controller fehlt. Die Tests benötigen weder den Roboter noch ein angeschlossenes Shield.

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
