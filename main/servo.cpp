#include "servo.h"
#include <Servo.h>

/* ============================================================
 * CONSTANTES
 * ============================================================ */

// Vitesse angulaire maximale en degrés par seconde
#define SERVO_MAX_SPEED_DEG_PER_SEC  20

// Période d'appel de servo_update en millisecondes (50ms = 20Hz)
#define SERVO_UPDATE_PERIOD_MS       50

// Déplacement maximal par update (20°/s * 0.05s = 1°)
#define SERVO_MAX_STEP_DEG           ((SERVO_MAX_SPEED_DEG_PER_SEC * SERVO_UPDATE_PERIOD_MS) / 1000)

// Limites d'angle
#define SERVO_MIN_ANGLE              0
#define SERVO_MAX_ANGLE              180

/* ============================================================
 * ÉTAT INTERNE
 * ============================================================ */

/**
 * @struct ServoState
 * @brief État interne du servo-moteur.
 */
typedef struct {
  Servo servo;              /**< Objet servo de la bibliothèque Arduino */
  int16_t currentAngle;     /**< Angle actuel en degrés */
  int16_t targetAngle;      /**< Angle cible en degrés */
  uint32_t lastUpdateTime;  /**< Timestamp du dernier update (ms) */
  bool initialized;         /**< Indicateur d'initialisation */
} ServoState;

static ServoState state;

/* ============================================================
 * FONCTIONS PRIVÉES
 * ============================================================ */

/**
 * @brief Limite une valeur entre min et max.
 *
 * @param value Valeur à limiter
 * @param min Valeur minimale
 * @param max Valeur maximale
 * @return Valeur limitée
 */
static int16_t clamp(int16_t value, int16_t min, int16_t max) {
  if (value < min) return min;
  if (value > max) return max;
  return value;
}

/**
 * @brief Applique physiquement l'angle au servo-moteur.
 *
 * @param angle Angle en degrés (0 à 180)
 */
static void applyAngleToServo(int16_t angle) {
  angle = clamp(angle, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
  state.servo.write(angle);
  state.currentAngle = angle;
}

/* ============================================================
 * API PUBLIQUE
 * ============================================================ */

void servo_init(uint8_t pin) {
  state.servo.attach(pin);
  state.currentAngle = 90;    // Position centrale
  state.targetAngle = 90;
  state.lastUpdateTime = millis();
  state.initialized = true;

  // Positionner immédiatement le servo au centre
  state.servo.write(90);
}

void servo_setAngle(int16_t angle_deg) {
  if (!state.initialized) {
    return;
  }

  // Limiter l'angle dans la plage valide
  state.targetAngle = clamp(angle_deg, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
}

void servo_update(void) {
  if (!state.initialized) {
    return;
  }

  uint32_t currentTime = millis();

  // Vérifier si suffisamment de temps s'est écoulé
  if (currentTime - state.lastUpdateTime < SERVO_UPDATE_PERIOD_MS) {
    return;
  }

  state.lastUpdateTime = currentTime;

  // Si déjà à la position cible, rien à faire
  if (state.currentAngle == state.targetAngle) {
    return;
  }

  // Calculer la différence d'angle
  int16_t angleDiff = state.targetAngle - state.currentAngle;

  // Calculer le pas de déplacement (limité par la vitesse max)
  int16_t step;
  if (angleDiff > 0) {
    // Mouvement vers la droite
    step = (angleDiff > SERVO_MAX_STEP_DEG) ? SERVO_MAX_STEP_DEG : angleDiff;
  } else {
    // Mouvement vers la gauche
    step = (angleDiff < -SERVO_MAX_STEP_DEG) ? -SERVO_MAX_STEP_DEG : angleDiff;
  }

  // Appliquer le nouveau angle
  int16_t newAngle = state.currentAngle + step;
  applyAngleToServo(newAngle);
}

int16_t servo_getAngle(void) {
  return state.currentAngle;
}

int16_t servo_getTargetAngle(void) {
  return state.targetAngle;
}

bool servo_hasReachedTarget(void) {
  return (state.currentAngle == state.targetAngle);
}
