# CO2-Logger mit ESP32-C3 und SCD41

Kleines Messprojekt in Anlehnung an das Praktikum „Hands-on Environmental
Sensing I“ an der TU München. Ein ESP32-C3 liest einen CO2-Sensor aus und
schickt die Werte an den PC. Dort werden sie gespeichert und mit Python
ausgewertet.

Gemessen werden CO2-Konzentration, Temperatur und relative Luftfeuchtigkeit,
alle fünf Sekunden.

## Stand

- Die Rechenfunktionen der Firmware (Prüfsumme, Umrechnung der Rohwerte)
  sind am PC getestet.
- Die Auswertung ist mit simulierten Beispieldaten getestet.
- Die Firmware ist noch nicht an einem eigenen Aufbau gelaufen. Echte
  Messreihen gibt es in diesem Repository deshalb noch nicht.

## Aufbau

| SCD41 | ESP32-C3-DevKitM-1 |
|-------|--------------------|
| VDD   | 3V3                |
| GND   | GND                |
| SDA   | GPIO 8             |
| SCL   | GPIO 9             |

Der Sensor hängt am I2C-Bus (Adresse 0x62). Die Pins lassen sich oben in
`firmware/co2_logger/co2_logger.ino` ändern.

## Ablauf

1. Die Firmware startet den periodischen Messmodus des Sensors.
2. Einmal pro Sekunde fragt sie, ob ein neuer Messwert vorliegt.
3. Liegt einer vor, liest sie neun Bytes, prüft die drei Prüfsummen und
   rechnet die Rohwerte um.
4. Das Ergebnis geht als CSV-Zeile über USB an den PC.
5. `tools/log_serial.py` ergänzt die Uhrzeit und schreibt die Zeile in eine
   Datei.
6. `tools/analyze.py` gibt Minimum, Mittelwert und Maximum aus, berechnet
   den Anteil der Zeit über 1000 ppm und zeichnet den Verlauf.

## Benutzung

Firmware: Ordner `firmware/co2_logger` in der Arduino IDE öffnen, Board
„ESP32C3 Dev Module“ wählen, hochladen. Es wird keine zusätzliche Bibliothek
gebraucht.

Am PC:

    pip install pyserial matplotlib
    python tools/log_serial.py /dev/ttyACM0 data/messung.csv
    python tools/analyze.py data/messung.csv docs/messung.png

Ohne Hardware lässt sich die Auswertung mit simulierten Daten ausprobieren:

    python tools/make_example_data.py data/example_simulated.csv
    python tools/analyze.py data/example_simulated.csv docs/example_plot.png

![Verlauf der simulierten Beispieldaten](docs/example_plot.png)

Das Bild zeigt simulierte Daten, keine Messung: Die CO2-Konzentration steigt
bei belegtem Raum und fällt, während zehn Minuten gelüftet wird.

## Tests

    cc -Wall -Wextra -o test_scd4x tests/test_scd4x.c && ./test_scd4x
    python -m unittest discover tests

## Dateien

    firmware/co2_logger/co2_logger.ino   Messschleife und serielle Ausgabe
    firmware/co2_logger/scd4x.h          Prüfsumme und Umrechnung (reines C)
    tools/log_serial.py                  Mitschreiben am PC
    tools/analyze.py                     Kennwerte und Diagramm
    tools/make_example_data.py           simulierte Beispieldaten
    tests/                               Tests für C- und Python-Teil

## Nächste Schritte

- Firmware am Aufbau in Betrieb nehmen und eine echte Messreihe aufnehmen.
- Messwerte zusätzlich auf dem ESP32 zwischenspeichern, damit kein PC
  angeschlossen sein muss.

## Lizenz

MIT, siehe `LICENSE`.
