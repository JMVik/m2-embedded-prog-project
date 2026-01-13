#include "magneto.h"
#include <Wire.h>

// ===============================
// BMM150 configuration
// ===============================

#define BMM150_ADDR            0x13

#define BMM150_REG_POWER_CTRL  0x4B
#define BMM150_REG_OPMODE      0x4C
#define BMM150_REG_DATA_X_LSB  0x42

// ===============================
// Initialisation
// ===============================

void Magneto_init(Magneto *m)
{
    Wire.begin();

    // Power ON
    Wire.beginTransmission(BMM150_ADDR);
    Wire.write(BMM150_REG_POWER_CTRL);
    Wire.write(0x01);
    Wire.endTransmission();

    // Mode normal
    Wire.beginTransmission(BMM150_ADDR);
    Wire.write(BMM150_REG_OPMODE);
    Wire.write(0x00);
    Wire.endTransmission();

    m->x = 0;
    m->y = 0;
    m->z = 0;

    m->offset_x = 0;
    m->offset_y = 0;

    m->heading_deg = 0;

    m->calibrated = false;
}

// ===============================
// Lecture brute
// ===============================

void Magneto_readRaw(Magneto *m)
{
    Wire.beginTransmission(BMM150_ADDR);
    Wire.write(BMM150_REG_DATA_X_LSB);
    Wire.endTransmission();

    Wire.requestFrom(BMM150_ADDR, 6);

    uint8_t x_lsb = Wire.read();
    uint8_t x_msb = Wire.read();
    uint8_t y_lsb = Wire.read();
    uint8_t y_msb = Wire.read();
    uint8_t z_lsb = Wire.read();
    uint8_t z_msb = Wire.read();

    m->x = (int16_t)((x_msb << 8) | x_lsb);
    m->y = (int16_t)((y_msb << 8) | y_lsb);
    m->z = (int16_t)((z_msb << 8) | z_lsb);
}

// ===============================
// atan2 rapide sans flottants
// ===============================

static int16_t fast_atan2_deg(int16_t y, int16_t x)
{
    int16_t angle;
    int16_t abs_y = (y < 0) ? -y : y;

    if (x == 0) {
        if (y > 0) return 90;
        if (y < 0) return 270;
        return 0;
    }

    if (abs_y <= (x > 0 ? x : -x)) {
        angle = (45 * y) / x;
        if (x < 0)
            angle += (y >= 0) ? 180 : -180;
    } else {
        angle = 90 - (45 * x) / y;
        if (y < 0)
            angle += 180;
    }

    if (angle < 0)
        angle += 360;

    return angle;
}

// ===============================
// Calcul du cap
// ===============================

void Magneto_computeHeading(Magneto *m)
{
    int16_t x_corr = m->x - m->offset_x;
    int16_t y_corr = m->y - m->offset_y;

    int16_t angle = fast_atan2_deg(y_corr, x_corr);

    if (angle < 0) angle += 360;
    if (angle >= 360) angle -= 360;

    m->heading_deg = angle;
}

int16_t Magneto_getHeading(const Magneto *m)
{
    return m->heading_deg;
}

// ===============================
// Calibration automatique
// ===============================

void Magneto_startCalibration(Magneto *m)
{
    m->min_x = 32767;
    m->max_x = -32768;
    m->min_y = 32767;
    m->max_y = -32768;
    m->calibrated = false;
}

void Magneto_updateCalibration(Magneto *m)
{
    if (m->x < m->min_x) m->min_x = m->x;
    if (m->x > m->max_x) m->max_x = m->x;
    if (m->y < m->min_y) m->min_y = m->y;
    if (m->y > m->max_y) m->max_y = m->y;
}

void Magneto_finishCalibration(Magneto *m)
{
    m->offset_x = (m->max_x + m->min_x) / 2;
    m->offset_y = (m->max_y + m->min_y) / 2;
    m->calibrated = true;
}
