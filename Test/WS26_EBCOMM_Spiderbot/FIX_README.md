# Spiderbot – korrigierte Testversion

## Auf dem Raspberry Pi (Linux)

ZIP in einen neuen Ordner entpacken, nicht über das alte Git-Projekt kopieren.
Im Projektordner:

    cmake -S . -B build
    cmake --build build -j4
    ./build/roboter simulate

Die Simulation benötigt keine Hardware. Danach den Roboter sicher aufbocken,
Beine freihalten und die Stromversorgung so vorbereiten, dass sie sofort
abgeschaltet werden kann. Die reale Belegung und Servo-Nullstellungen prüfen.
Erst dann:

    sudo ./build/roboter stand

Dieser Modus fährt zuerst die konfigurierte Idle-Position an und anschließend
in 60 kleinen Schritten zu eurem dokumentierten Winkeltripel (90,20,50).
PWM bleibt nach Programmende möglicherweise aktiv.

Wenn das Aufstehen real funktioniert, den kleinen Gehzyklus testen:

    sudo ./build/roboter walk

Dieser Modus führt nach dem Aufstehen einen einzelnen langsamen 10-mm-
Gehzyklus aus. Nicht unbeaufsichtigt laufen lassen: Hinderniserkennung
ist noch nicht implementiert. Die ausgegebenen Koordinaten sind Sollwerte.

## Änderungen
- I2C-Lesepuffer mit resize statt reserve (vorher Zugriff auf Elemente außerhalb
  der Vector-Größe).
- Beide PCA9685 direkt mit 50 Hz initialisieren, I2C-Fehler zurückgeben.
- Servo-Schreibfehler und ungültige Winkel/unerreichbare Punkte melden.
- Welt-Z nach oben, Bein-Z nach unten; Vorwärts-/Rücktransformation konsistent.
- Raise sendet tatsächlich Zwischenschritte; raiseManual synchronisiert Fuß-Sollwerte.
- Gait-Schrittzahl 72, durch 8, 6 und 18 teilbar.
- Keine automatische Gehbewegung ohne explizites walk-Argument.
- Kanalbelegung unverändert; Spider.md benennt links/rechts anders als Code.
  Insbesondere Kanal 31 (0x40, Kanal 15) am hinteren Bein vor Ort prüfen.
- Nicht implementierte Walk/Turn/Reset-APIs melden dies; run ist die Gehfunktion.
- Alte Build-Dateien und Git-Historie nicht in der neuen ZIP; Zugangsdaten aus README entfernt.

## Teststatus
Der C/C++-Hauptcode wurde auf Linux x86_64 mit GCC/G++ kompiliert und gelinkt.
CMake selbst ist in der Testumgebung nicht installiert, und die reale
Raspberry-Pi-Hardware war nicht verfügbar. Kein Hardwaretest und keine
Aussage über tatsächliche Servo-Kalibrierung, Stromversorgung oder Bewegungsrichtung.

Alternativ ohne CMake: `bash scripts/build.sh`, anschließend dieselben
`./build/roboter`-Befehle.

Zusätzlich: 19 Catch2-Testfälle mit 72 Assertions erfolgreich; Simulation
des dokumentierten Standwinkels und eines Gehzyklus erfolgreich.
