/*
 * scd4x.h - Hilfsfunktionen fuer den CO2-Sensor Sensirion SCD4x.
 *
 * Reines C ohne Arduino-Abhaengigkeit, damit sich die Rechenschritte
 * auch am PC testen lassen (siehe tests/test_scd4x.c).
 */
#ifndef SCD4X_H
#define SCD4X_H

#include <stdint.h>

#define SCD4X_I2C_ADDR 0x62

/* Befehle laut Datenblatt (jeweils 16 Bit, hoeherwertiges Byte zuerst) */
#define SCD4X_CMD_START_PERIODIC 0x21B1
#define SCD4X_CMD_READ_MEASUREMENT 0xEC05
#define SCD4X_CMD_DATA_READY 0xE4B8
#define SCD4X_CMD_STOP_PERIODIC 0x3F86

/*
 * CRC-8 des Sensors: Polynom 0x31, Startwert 0xFF.
 * Jedes 16-Bit-Datenwort wird mit einem solchen Pruefbyte gesendet.
 */
static inline uint8_t scd4x_crc8(const uint8_t *data, uint8_t len)
{
    uint8_t crc = 0xFF;
    for (uint8_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (uint8_t bit = 0; bit < 8; bit++) {
            if (crc & 0x80) {
                crc = (uint8_t)((crc << 1) ^ 0x31);
            } else {
                crc = (uint8_t)(crc << 1);
            }
        }
    }
    return crc;
}

/* Rohwert -> Temperatur in Grad Celsius */
static inline float scd4x_raw_to_celsius(uint16_t raw)
{
    return -45.0f + 175.0f * (float)raw / 65535.0f;
}

/* Rohwert -> relative Luftfeuchtigkeit in Prozent */
static inline float scd4x_raw_to_humidity(uint16_t raw)
{
    return 100.0f * (float)raw / 65535.0f;
}

/*
 * Zerlegt die 9 Antwortbytes von "read measurement":
 *   [CO2 hi][CO2 lo][CRC][T hi][T lo][CRC][RH hi][RH lo][CRC]
 * Rueckgabe 0 bei Erfolg, -1 bei CRC-Fehler.
 */
static inline int scd4x_parse_measurement(const uint8_t buf[9],
                                          uint16_t *co2_ppm,
                                          float *temp_c,
                                          float *rh_percent)
{
    for (uint8_t i = 0; i < 9; i += 3) {
        if (scd4x_crc8(&buf[i], 2) != buf[i + 2]) {
            return -1;
        }
    }
    *co2_ppm = (uint16_t)((buf[0] << 8) | buf[1]);
    *temp_c = scd4x_raw_to_celsius((uint16_t)((buf[3] << 8) | buf[4]));
    *rh_percent = scd4x_raw_to_humidity((uint16_t)((buf[6] << 8) | buf[7]));
    return 0;
}

#endif /* SCD4X_H */
