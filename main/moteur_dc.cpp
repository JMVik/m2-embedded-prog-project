#include "moteur_dc.h"
#include <Arduino.h>

/* ============================================================
 * CONSTANTES
 * ============================================================ */

// Limites PWM Arduino (0-255)
#define PWM_MIN              0
#define PWM_MAX              255

// Vitesse en pourcentage
#define SPEED_MIN_PERCENT    -100
#define SPEED_MAX_PERCENT    100

// Angle d'inclinaison max pour conversion (en degrés)
#define ANGLE_MAX_DEG        90

/* ============================================================
 * ÉTAT INTERNE
 * ============================================================ */

/**
 * @struct MoteurDCState
 * @brief État interne du moteur DC.
 */
typedef struct {
  MoteurDCConfig config;      /**< Configuration des broches */
  int16_t speedPercent;       /**< Vitesse actuelle en pourcentage */
  RotationDirection direction; /**< Sens de rotation actuel */
  bool initialized;           /**< Indicateur d'initialisation */
} MoteurDCState;

static MoteurDCState state;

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
 * @brief Calcule la valeur absolue d'un entier.
 *
 * @param value Valeur
 * @return Valeur absolue
 */
static int16_t abs_int16(int16_t value) {
  return (value < 0) ? -value : value;
}

/**
 * @brief Convertit un pourcentage en valeur PWM.
 *
 * @param percent Pourcentage (0 à 100)
 * @return Valeur PWM (0 à 255)
 */
static uint8_t percentToPWM(int16_t percent) {
  // Utiliser la règle de trois : percent * 255 / 100
  // Éviter les flottants
  int32_t pwm = ((int32_t)percent * PWM_MAX) / 100;
  return (uint8_t)clamp(pwm, PWM_MIN, PWM_MAX);
}

/**
 * @brief Applique physiquement la commande au moteur.
 *
 * @param speed_percent Vitesse en pourcentage (-100 à +100)
 */
static void applyMotorCommand(int16_t speed_percent) {
  speed_percent = clamp(speed_percent, SPEED_MIN_PERCENT, SPEED_MAX_PERCENT);

  // Déterminer la direction et la vitesse absolue
  uint8_t pwmValue;

  if (speed_percent > 0) {
    // Rotation avant (CW)
    state.direction = ROT_CW;
    pwmValue = percentToPWM(speed_percent);

    digitalWrite(state.config.pinIN1, HIGH);
    digitalWrite(state.config.pinIN2, LOW);
    analogWrite(state.config.pinPWM, pwmValue);

  } else if (speed_percent < 0) {
    // Rotation arrière (CCW)
    state.direction = ROT_CCW;
    pwmValue = percentToPWM(abs_int16(speed_percent));

    digitalWrite(state.config.pinIN1, LOW);
    digitalWrite(state.config.pinIN2, HIGH);
    analogWrite(state.config.pinPWM, pwmValue);

  } else {
    // Arrêt
    state.direction = ROT_STOP;

    digitalWrite(state.config.pinIN1, LOW);
    digitalWrite(state.config.pinIN2, LOW);
    analogWrite(state.config.pinPWM, 0);
  }

  state.speedPercent = speed_percent;
}

/* ============================================================
 * API PUBLIQUE
 * ============================================================ */

void moteur_dc_init(const MoteurDCConfig* config) {
  if (config == NULL) {
    return;
  }

  // Sauvegarder la configuration
  state.config = *config;

  // Configurer les broches en sortie
  pinMode(state.config.pinIN1, OUTPUT);
  pinMode(state.config.pinIN2, OUTPUT);
  pinMode(state.config.pinPWM, OUTPUT);

  // Arrêter le moteur
  state.speedPercent = 0;
  state.direction = ROT_STOP;
  state.initialized = true;

  moteur_dc_stop();
}

void moteur_dc_setSpeed(int16_t speed_percent) {
  if (!state.initialized) {
    return;
  }

  applyMotorCommand(speed_percent);
}

void moteur_dc_stop(void) {
  if (!state.initialized) {
    return;
  }

  applyMotorCommand(0);
}

int16_t moteur_dc_getSpeed(void) {
  return state.speedPercent;
}

RotationDirection moteur_dc_getDirection(void) {
  return state.direction;
}

int16_t moteur_dc_angleToSpeed(int16_t angle_deg) {
  // Limiter l'angle dans la plage -90° à +90°
  angle_deg = clamp(angle_deg, -ANGLE_MAX_DEG, ANGLE_MAX_DEG);

  // Conversion linéaire : angle / 90 * 100 = vitesse en %
  // Utiliser arithmétique entière : (angle * 100) / 90
  int32_t speed = ((int32_t)angle_deg * 100) / ANGLE_MAX_DEG;

  return (int16_t)speed;
}
