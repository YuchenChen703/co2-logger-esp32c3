/*
 * co2_logger.ino - CO2, Temperatur und Luftfeuchtigkeit mit ESP32-C3 + SCD41
 *
 * Der Sensor misst im periodischen Modus alle 5 Sekunden. Jede gueltige
 * Messung wird als CSV-Zeile ueber die serielle Schnittstelle ausgegeben:
 *
 *     ms_seit_start,co2_ppm,temp_c,rh_percent
 *
 * Am PC liest tools/log_serial.py diese Zeilen mit und speichert sie.
 */
#include <Wire.h>
#include "scd4x.h"

/* I2C-Pins des ESP32-C3-DevKitM-1; bei anderem Board hier anpassen */
#define PIN_SDA 8
#define PIN_SCL 9

#define SERIAL_BAUD 115200
#define POLL_INTERVAL_MS 1000

static void send_command(uint16_t cmd)
{
    Wire.beginTransmission(SCD4X_I2C_ADDR);
    Wire.write((uint8_t)(cmd >> 8));
    Wire.write((uint8_t)(cmd & 0xFF));
    Wire.endTransmission();
}

/* Liest n Bytes nach einem Befehl; Rueckgabe: Anzahl gelesener Bytes */
static uint8_t read_bytes(uint16_t cmd, uint8_t *buf, uint8_t n)
{
    send_command(cmd);
    delay(1); /* Wartezeit laut Datenblatt */
    uint8_t got = Wire.requestFrom((uint8_t)SCD4X_I2C_ADDR, n);
    for (uint8_t i = 0; i < got && i < n; i++) {
        buf[i] = Wire.read();
    }
    return got;
}

static bool data_ready(void)
{
    uint8_t buf[3];
    if (read_bytes(SCD4X_CMD_DATA_READY, buf, 3) != 3) {
        return false;
    }
    if (scd4x_crc8(buf, 2) != buf[2]) {
        return false;
    }
    uint16_t status = (uint16_t)((buf[0] << 8) | buf[1]);
    /* Die unteren 11 Bit sind 0, solange keine neue Messung vorliegt */
    return (status & 0x07FF) != 0;
}

void setup(void)
{
    Serial.begin(SERIAL_BAUD);
    Wire.begin(PIN_SDA, PIN_SCL);

    /* Falls der Sensor noch misst (z. B. nach Reset des ESP32): erst stoppen */
    send_command(SCD4X_CMD_STOP_PERIODIC);
    delay(500);

    send_command(SCD4X_CMD_START_PERIODIC);
    Serial.println("# ms,co2_ppm,temp_c,rh_percent");
}

void loop(void)
{
    if (data_ready()) {
        uint8_t buf[9];
        uint16_t co2;
        float temp, rh;

        if (read_bytes(SCD4X_CMD_READ_MEASUREMENT, buf, 9) == 9 &&
            scd4x_parse_measurement(buf, &co2, &temp, &rh) == 0) {
            Serial.print(millis());
            Serial.print(',');
            Serial.print(co2);
            Serial.print(',');
            Serial.print(temp, 2);
            Serial.print(',');
            Serial.println(rh, 2);
        } else {
            Serial.println("# Lesefehler (I2C oder CRC)");
        }
    }
    delay(POLL_INTERVAL_MS);
}
