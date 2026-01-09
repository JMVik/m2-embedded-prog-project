#include "tachymetre.h"
#include <Arduino.h>

/* ============================================================
 * CONSTANTES
 * ============================================================ */

// Période de mise à jour en millisecondes
#define TACHY_UPDATE_PERIOD_MS    100

// Conversion millisecondes vers minutes
#define MS_PER_MINUTE             60000UL

/* ============================================================
 * ÉTAT INTERNE
 * ============================================================ */

/**
 * @struct TachymetreState
 * @brief État interne du tachymètre.
 */
typedef struct {
  uint8_t pin;                    /**< Broche d'interruption */
  uint16_t pulsesPerRev;          /**< Impulsions par tour */
  volatile uint32_t pulseCount;   /**< Compteur d'impulsions (volatile pour ISR) */
  uint32_t lastUpdateTime;        /**< Timestamp du dernier calcul (ms) */
  int16_t currentRPM;             /**< Vitesse actuelle en RPM */
  bool initialized;               /**< Indicateur d'initialisation */
} TachymetreState;

static TachymetreState state;

/* ============================================================
 * FONCTIONS PRIVÉES
 * ============================================================ */

/**
 * @brief Routine d'interruption pour compter les impulsions.
 *
 * Cette fonction est appelée automatiquement à chaque front montant
 * du signal du capteur.
 */
static void pulseCounterISR(void) {
  state.pulseCount++;
}

/**
 * @brief Calcule la vitesse en RPM à partir des impulsions comptées.
 *
 * @param pulses Nombre d'impulsions comptées
 * @param timeMs Durée de comptage en millisecondes
 * @return Vitesse en RPM
 */
static int16_t calculateRPM(uint32_t pulses, uint32_t timeMs) {
  if (timeMs == 0 || state.pulsesPerRev == 0) {
    return 0;
  }

  // Formule : RPM = (pulses / pulsesPerRev) * (60000 / timeMs)
  // Réarrangé pour éviter les flottants :
  // RPM = (pulses * 60000) / (pulsesPerRev * timeMs)

  uint32_t numerator = pulses * MS_PER_MINUTE;
  uint32_t denominator = (uint32_t)state.pulsesPerRev * timeMs;

  if (denominator == 0) {
    return 0;
  }

  return (int16_t)(numerator / denominator);
}

/* ============================================================
 * API PUBLIQUE
 * ============================================================ */

void tachymetre_init(uint8_t pin, uint16_t pulsesPerRevolution) {
  state.pin = pin;
  state.pulsesPerRev = pulsesPerRevolution;
  state.pulseCount = 0;
  state.lastUpdateTime = millis();
  state.currentRPM = 0;
  state.initialized = true;

  // Configurer la broche en entrée avec pull-up
  pinMode(state.pin, INPUT_PULLUP);

  // Attacher l'interruption sur front montant
  attachInterrupt(digitalPinToInterrupt(state.pin), pulseCounterISR, RISING);
}

void tachymetre_update(void) {
  if (!state.initialized) {
    return;
  }

  uint32_t currentTime = millis();
  uint32_t elapsedTime = currentTime - state.lastUpdateTime;

  // Mettre à jour seulement après la période définie
  if (elapsedTime < TACHY_UPDATE_PERIOD_MS) {
    return;
  }

  // Désactiver temporairement les interruptions pour lire le compteur
  noInterrupts();
  uint32_t pulses = state.pulseCount;
  state.pulseCount = 0;  // Réinitialiser le compteur
  interrupts();

  // Calculer les RPM
  state.currentRPM = calculateRPM(pulses, elapsedTime);

  // Mettre à jour le timestamp
  state.lastUpdateTime = currentTime;
}

int16_t tachymetre_getRPM(void) {
  return state.currentRPM;
}

int16_t tachymetre_getSignedRPM(RotationDirection direction) {
  int16_t rpm = state.currentRPM;

  switch (direction) {
    case ROT_CW:
      return rpm;  // Positif

    case ROT_CCW:
      return -rpm; // Négatif

    case ROT_STOP:
    default:
      return 0;
  }
}

void tachymetre_reset(void) {
  noInterrupts();
  state.pulseCount = 0;
  interrupts();

  state.currentRPM = 0;
  state.lastUpdateTime = millis();
}

bool tachymetre_isAvailable(void) {
  return state.initialized;
}
