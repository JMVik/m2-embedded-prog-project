#include "magneto.h"
#include <Wire.h>
#include <math.h>

#define BMM150_ADDR 0x13   // Adresse I2C détectée

// Registres BMM150
#define BMM150_REG_POWER_CTRL 0x4B
#define BMM150_REG_OPMODE     0x4C
#define BMM150_REG_DATA_X_LSB 0x42

void Magneto_init(Magneto *m) {
    Wire.begin();

    // Activation du capteur
    Wire.beginTransmission(BMM150_ADDR);
    Wire.write(BMM150_REG_POWER_CTRL);
    Wire.write(0x01);
    Wire.endTransmission();
    delay(10);

    Wire.beginTransmission(BMM150_ADDR);
    Wire.write(BMM150_REG_OPMODE);
    Wire.write(0x00);
    Wire.endTransmission();

    m->x = 0;
    m->y = 0;
    m->z = 0;
    m->heading_deg = 0;
    m->offset_deg = 0;
}

void Magneto_readRaw(Magneto *m) {
    Wire.beginTransmission(BMM150_ADDR);
    Wire.write(BMM150_REG_DATA_X_LSB);
    Wire.endTransmission();
    Wire.requestFrom(BMM150_ADDR, 8);

    uint8_t x_lsb = Wire.read();
    uint8_t x_msb = Wire.read();
    uint8_t y_lsb = Wire.read();
    uint8_t y_msb = Wire.read();
    uint8_t z_lsb = Wire.read();
    uint8_t z_msb = Wire.read();

    m->x = ((int16_t)x_msb << 8) | x_lsb;
    m->y = ((int16_t)y_msb << 8) | y_lsb;
    m->z = ((int16_t)z_msb << 8) | z_lsb;
}

void Magneto_computeHeading(Magneto *m) {
    // Calcul du cap à partir de X/Y
    float angle = atan2((float)m->y, (float)m->x) * 180.0 / PI;

    if (angle < 0) angle += 360.0;

    // Application de l'offset de calibration
    angle += m->offset_deg;
    if (angle < 0) angle += 360;
    if (angle >= 360) angle -= 360;

    m->heading_deg = (int16_t)angle;
}

int16_t Magneto_getHeading(const Magneto *m) {
    return m->heading_deg;
}

void Magneto_setOffset(Magneto *m, int16_t offset) {
    m->offset_deg = offset;
}
