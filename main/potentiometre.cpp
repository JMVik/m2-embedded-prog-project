#include "potentiometre.h"
#include <Arduino.h>

/* ============================================================
 * CONSTANTES
 * ============================================================ */

// Résolution ADC Arduino (10 bits)
#define ADC_MIN              0
#define ADC_MAX              1023

// Plage du servo (0° à 180°)
#define SERVO_MIN_ANGLE      0
#define SERVO_MAX_ANGLE      180

// Plage de vitesse moteur (-100% à +100%)
#define MOTOR_MIN_SPEED      -100
#define MOTOR_MAX_SPEED      100

// Zone morte centrale pour le moteur (en valeur ADC)
// Zone morte de ±2% autour du centre pour éviter les vibrations
#define MOTOR_DEADZONE       20

/* ============================================================
 * ÉTAT INTERNE
 * ============================================================ */

/**
 * @struct PotentiometreState
 * @brief État interne du potentiomètre.
 */
typedef struct {
  uint8_t pin;          /**< Broche analogique */
  uint16_t lastValue;   /**< Dernière valeur lue */
  bool initialized;     /**< Indicateur d'initialisation */
} PotentiometreState;

static PotentiometreState state;

/* ============================================================
 * FONCTIONS PRIVÉES
 * ============================================================ */

/**
 * @brief Convertit une valeur d'une plage vers une autre.
 *
 * Effectue une interpolation linéaire (map).
 * Évite l'utilisation de flottants.
 *
 * @param value Valeur à convertir
 * @param inMin Minimum de la plage d'entrée
 * @param inMax Maximum de la plage d'entrée
 * @param outMin Minimum de la plage de sortie
 * @param outMax Maximum de la plage de sortie
 * @return Valeur convertie
 */
static int32_t mapValue(int32_t value, int32_t inMin, int32_t inMax,
                        int32_t outMin, int32_t outMax) {
  // Formule : (value - inMin) * (outMax - outMin) / (inMax - inMin) + outMin
  return ((value - inMin) * (outMax - outMin)) / (inMax - inMin) + outMin;
}

/**
 * @brief Limite une valeur entre min et max.
 *
 * @param value Valeur à limiter
 * @param min Valeur minimale
 * @param max Valeur maximale
 * @return Valeur limitée
 */
static int32_t clamp(int32_t value, int32_t min, int32_t max) {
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
static int32_t abs_int32(int32_t value) {
  return (value < 0) ? -value : value;
}

/* ============================================================
 * API PUBLIQUE
 * ============================================================ */

void potentiometre_init(uint8_t pin) {
  state.pin = pin;
  state.lastValue = 0;
  state.initialized = true;

  // Configurer la broche en entrée analogique
  pinMode(pin, INPUT);

  // Effectuer une première lecture
  state.lastValue = analogRead(state.pin);
}

uint16_t potentiometre_readRaw(void) {
  if (!state.initialized) {
    return 0;
  }

  state.lastValue = analogRead(state.pin);
  return state.lastValue;
}

int16_t potentiometre_toServoAngle(void) {
  if (!state.initialized) {
    return 90; // Position centrale par défaut
  }

  // Lire la valeur actuelle
  uint16_t rawValue = potentiometre_readRaw();

  // Convertir ADC (0-1023) vers angle (0-180°)
  int32_t angle = mapValue(rawValue, ADC_MIN, ADC_MAX,
                           SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);

  return (int16_t)clamp(angle, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
}

int16_t potentiometre_toMotorSpeed(void) {
  if (!state.initialized) {
    return 0; // Arrêt par défaut
  }

  // Lire la valeur actuelle
  uint16_t rawValue = potentiometre_readRaw();

  // Calculer le centre ADC
  int32_t adcCenter = (ADC_MAX + ADC_MIN) / 2;  // 511

  // Calculer l'écart par rapport au centre
  int32_t offset = (int32_t)rawValue - adcCenter;

  // Appliquer la zone morte
  if (abs_int32(offset) < MOTOR_DEADZONE) {
    return 0;  // Zone morte = arrêt
  }

  // Convertir en vitesse
  // Si offset > 0 : vitesse positive (0 à +100%)
  // Si offset < 0 : vitesse négative (-100% à 0)
  int32_t speed;

  if (offset > 0) {
    // Plage haute : adcCenter+deadzone à ADC_MAX -> 0 à +100%
    speed = mapValue(rawValue, adcCenter + MOTOR_DEADZONE, ADC_MAX,
                     0, MOTOR_MAX_SPEED);
  } else {
    // Plage basse : ADC_MIN à adcCenter-deadzone -> -100% à 0
    speed = mapValue(rawValue, ADC_MIN, adcCenter - MOTOR_DEADZONE,
                     MOTOR_MIN_SPEED, 0);
  }

  return (int16_t)clamp(speed, MOTOR_MIN_SPEED, MOTOR_MAX_SPEED);
}

bool potentiometre_isAvailable(void) {
  return state.initialized;
}
