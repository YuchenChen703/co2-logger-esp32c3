"""Wertet eine Messdatei aus: Kennwerte ausgeben und Verlauf zeichnen.

Aufruf:
    python tools/analyze.py data/example_simulated.csv docs/example_plot.png
"""
import csv
import os
import sys
from datetime import datetime

import matplotlib

matplotlib.use("Agg")  # ohne Fenster, nur Datei
import matplotlib.pyplot as plt

CO2_LIMIT_PPM = 1000  # ueblicher Richtwert fuer "Lueften empfohlen"
WINDOW = 12           # gleitender Mittelwert ueber 12 Messungen = 1 Minute


def read_csv(path):
    times, co2, temp, rh = [], [], [], []
    with open(path, newline="") as f:
        for row in csv.DictReader(f):
            times.append(datetime.fromisoformat(row["zeit"]))
            co2.append(int(row["co2_ppm"]))
            temp.append(float(row["temp_c"]))
            rh.append(float(row["rh_percent"]))
    return times, co2, temp, rh


def moving_average(values, window):
    """Mittelwert ueber die letzten `window` Werte (am Anfang ueber weniger)."""
    result = []
    total = 0.0
    for i, v in enumerate(values):
        total += v
        if i >= window:
            total -= values[i - window]
        result.append(total / min(i + 1, window))
    return result


def share_above(values, limit):
    """Anteil der Messwerte oberhalb von `limit`, in Prozent."""
    if not values:
        return 0.0
    return 100.0 * sum(1 for v in values if v > limit) / len(values)


def summary(name, values, unit):
    mean = sum(values) / len(values)
    print(f"{name:<14} min {min(values):7.1f}  "
          f"mittel {mean:7.1f}  max {max(values):7.1f}  {unit}")


def main():
    if len(sys.argv) != 3:
        print(__doc__)
        sys.exit(1)
    path, plot_path = sys.argv[1], sys.argv[2]

    times, co2, temp, rh = read_csv(path)
    if not times:
        sys.exit("Datei enthaelt keine Messwerte")

    print(f"{len(times)} Messungen von {times[0]} bis {times[-1]}")
    summary("CO2", co2, "ppm")
    summary("Temperatur", temp, "Grad C")
    summary("Luftfeuchte", rh, "%")
    print(f"Anteil ueber {CO2_LIMIT_PPM} ppm: "
          f"{share_above(co2, CO2_LIMIT_PPM):.1f} %")

    fig, (ax1, ax2) = plt.subplots(2, 1, sharex=True, figsize=(9, 6))
    ax1.plot(times, co2, color="0.75", label="Messwerte")
    ax1.plot(times, moving_average(co2, WINDOW), color="C0",
             label="gleitender Mittelwert (1 min)")
    ax1.axhline(CO2_LIMIT_PPM, color="C3", linestyle="--",
                label=f"{CO2_LIMIT_PPM} ppm")
    ax1.set_ylabel("CO2 in ppm")
    ax1.legend(loc="upper left")

    ax2.plot(times, temp, color="C1", label="Temperatur in Grad C")
    ax2.plot(times, rh, color="C2", label="rel. Luftfeuchte in %")
    ax2.set_xlabel("Zeit")
    ax2.legend(loc="upper left")

    fig.suptitle(os.path.basename(path))
    fig.autofmt_xdate()
    fig.tight_layout()
    fig.savefig(plot_path, dpi=120)
    print(f"Diagramm gespeichert: {plot_path}")


if __name__ == "__main__":
    main()
