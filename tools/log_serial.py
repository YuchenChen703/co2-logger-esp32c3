"""Liest die CSV-Zeilen des ESP32-C3 von der seriellen Schnittstelle
und haengt sie mit Zeitstempel an eine Datei an.

Aufruf:
    python tools/log_serial.py /dev/ttyACM0 data/messung.csv

Beenden mit Strg+C.
"""
import sys
from datetime import datetime

import serial  # pip install pyserial

BAUD = 115200
HEADER = "zeit,co2_ppm,temp_c,rh_percent\n"


def parse_line(line):
    """Gibt (co2, temp, rh) zurueck oder None, wenn die Zeile ungueltig ist."""
    if not line or line.startswith("#"):
        return None
    parts = line.split(",")
    if len(parts) != 4:
        return None
    try:
        return int(parts[1]), float(parts[2]), float(parts[3])
    except ValueError:
        return None


def main():
    if len(sys.argv) != 3:
        print(__doc__)
        sys.exit(1)
    port, path = sys.argv[1], sys.argv[2]

    with serial.Serial(port, BAUD, timeout=10) as ser, open(path, "a") as out:
        if out.tell() == 0:
            out.write(HEADER)
        print(f"Schreibe nach {path} ...")
        try:
            while True:
                line = ser.readline().decode("ascii", errors="replace").strip()
                values = parse_line(line)
                if values is None:
                    continue
                co2, temp, rh = values
                stamp = datetime.now().isoformat(timespec="seconds")
                out.write(f"{stamp},{co2},{temp:.2f},{rh:.2f}\n")
                out.flush()
                print(stamp, co2, "ppm", temp, "C", rh, "%")
        except KeyboardInterrupt:
            print("beendet")


if __name__ == "__main__":
    main()
