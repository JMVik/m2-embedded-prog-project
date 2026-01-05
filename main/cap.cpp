#include "cap.h"

/* ============================================================
 * ÉTAT INTERNE
 * ============================================================ */
static CapData capData;

/* ============================================================
 * API PUBLIQUE
 * ============================================================ */

void cap_init(void) {
  capData.north_angle = 0;
}

void cap_set(int16_t north_angle) {
  capData.north_angle = north_angle;
}

CapData cap_get(void) {
  return capData;
}
