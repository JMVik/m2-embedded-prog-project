#include "mode_moteur.h"

/* ============================================================
 * ÉTAT INTERNE
 * ============================================================ */

static ControlMode currentMode = MODE_MANUAL;


/* ============================================================
 * API
 * ============================================================ */

void mode_moteur_init(void) {
  currentMode = MODE_MANUAL;
}

bool mode_moteur_isAvailable(ControlMode mode) {
  switch (mode) {
    // A implémenter quand les fonctions existeront
    case MODE_MANUAL:
      // return pot_isAvailable();
      return true;

    case MODE_ACCEL:
      // return accel_isAvailable();
      return true;

    case MODE_CAP:
      // return mag_isAvailable();
      return true;

    default:
      return false;
  }
}

bool mode_moteur_set(ControlMode mode) {
  if (!mode_moteur_isAvailable(mode)) {
    return false;
  }

  currentMode = mode;
  return true;
}

ControlMode mode_moteur_get(void) {
  return currentMode;
}
