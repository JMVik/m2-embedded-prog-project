#include "rotation.h"

/* ============================================================
 * ÉTAT INTERNE
 * ============================================================ */
static RotationData rotationData;

/* ============================================================
 * API PUBLIQUE
 * ============================================================ */

void rotation_init(void) {
  rotationData.speed_rpm = 0;
  rotationData.direction = ROT_STOP;
}

void rotation_set(int16_t speed_rpm, RotationDirection dir) {
  rotationData.speed_rpm = speed_rpm;
  rotationData.direction = dir;
}

RotationData rotation_get(void) {
  return rotationData;
}
