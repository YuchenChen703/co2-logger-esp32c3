/*
 * Test der Rechenfunktionen aus scd4x.h am PC:
 *     cc -Wall -Wextra -o test_scd4x tests/test_scd4x.c && ./test_scd4x
 */
#include <assert.h>
#include <math.h>
#include <stdio.h>

#include "../firmware/co2_logger/scd4x.h"

int main(void)
{
    /* Beispiel aus dem Sensirion-Datenblatt: CRC(0xBE 0xEF) = 0x92 */
    const uint8_t beef[2] = {0xBE, 0xEF};
    assert(scd4x_crc8(beef, 2) == 0x92);

    /* Beispielmessung: 500 ppm, 25,0 Grad C, 37,0 % */
    const uint8_t frame[9] = {0x01, 0xF4, 0x33, 0x66, 0x67, 0xA2,
                              0x5E, 0xB9, 0x3C};
    uint16_t co2;
    float temp, rh;
    assert(scd4x_parse_measurement(frame, &co2, &temp, &rh) == 0);
    assert(co2 == 500);
    assert(fabsf(temp - 25.0f) < 0.01f);
    assert(fabsf(rh - 37.0f) < 0.01f);

    /* Ein gekipptes Bit muss als CRC-Fehler erkannt werden */
    uint8_t broken[9];
    for (int i = 0; i < 9; i++) {
        broken[i] = frame[i];
    }
    broken[1] ^= 0x01;
    assert(scd4x_parse_measurement(broken, &co2, &temp, &rh) == -1);

    /* Grenzen der Umrechnung */
    assert(fabsf(scd4x_raw_to_celsius(0) + 45.0f) < 0.001f);
    assert(fabsf(scd4x_raw_to_celsius(65535) - 130.0f) < 0.001f);
    assert(fabsf(scd4x_raw_to_humidity(65535) - 100.0f) < 0.001f);

    printf("alle Tests bestanden\n");
    return 0;
}
