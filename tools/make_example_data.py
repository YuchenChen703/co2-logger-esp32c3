"""Erzeugt SIMULIERTE Beispieldaten, um analyze.py ohne Hardware zu testen.

Das sind keine echten Messwerte. Modell: ein Raum, in dem die
CO2-Konzentration bei Belegung steigt und beim Lueften abfaellt.

Aufruf:
    python tools/make_example_data.py data/example_simulated.csv
"""
import random
import sys
from datetime import datetime, timedelta

STEP_S = 5          # Messabstand des Sensors
DURATION_MIN = 120
OUTDOOR_PPM = 420


def main():
    if len(sys.argv) != 2:
        print(__doc__)
        sys.exit(1)
    random.seed(1)  # feste Zufallsfolge, damit die Datei reproduzierbar ist

    t = datetime(2026, 12, 1, 14, 0, 0)
    co2, temp, rh = 600.0, 21.5, 40.0
    lines = ["zeit,co2_ppm,temp_c,rh_percent"]

    for i in range(DURATION_MIN * 60 // STEP_S):
        minute = i * STEP_S / 60
        window_open = 55 <= minute < 65  # zehn Minuten lueften
        if window_open:
            co2 += (OUTDOOR_PPM - co2) * 0.02
            temp += (17.0 - temp) * 0.01
            rh += (33.0 - rh) * 0.01
        else:
            co2 += 0.8  # mehrere Personen im Raum
            temp += (22.0 - temp) * 0.002
            rh += (41.0 - rh) * 0.002
        lines.append("{},{},{:.2f},{:.2f}".format(
            t.isoformat(timespec="seconds"),
            round(co2 + random.gauss(0, 8)),
            temp + random.gauss(0, 0.05),
            rh + random.gauss(0, 0.2)))
        t += timedelta(seconds=STEP_S)

    with open(sys.argv[1], "w") as f:
        f.write("\n".join(lines) + "\n")
    print(f"{len(lines) - 1} Zeilen geschrieben")


if __name__ == "__main__":
    main()
