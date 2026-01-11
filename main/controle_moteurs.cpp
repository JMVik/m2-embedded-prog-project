#include "controle_moteurs.h"
#include "servo.h"
#include "moteur_dc.h"
#include "potentiometre.h"
#include "tachymetre.h"

/* ============================================================
 * CONSTANTES
 * ============================================================ */

// Position centrale du servo pour le mode Cap (Nord = 90°)
#define SERVO_CENTER_ANGLE    90

// Angle d'inclinaison maximal pour le servo en mode Accel
#define MAX_ROLL_ANGLE        90

#define MOTOR_MAX_RPM 3000  // Vitesse max simulée du moteur

/* ============================================================
 * ÉTAT INTERNE
 * ============================================================ */

/**
 * @struct ControleState
 * @brief État interne du système de contrôle.
 */
typedef struct {
  bool initialized;           /**< Indicateur d'initialisation */
  ControlMode lastMode;       /**< Dernier mode utilisé */
} ControleState;

static ControleState state;

/* ============================================================
 * FONCTIONS PRIVÉES
 * ============================================================ */


/**
 * @brief Convertit le pourcentage de vitesse du moteur en RPM simulé.
 *
 * @param speedPercent Vitesse en % (-100 à +100)
 * @return RPM simulé avec signe
 */
static int16_t calculateSimulatedRPM(int16_t speedPercent) {
    int16_t rpm = (MOTOR_MAX_RPM * abs(speedPercent)) / 100;
    if(speedPercent < 0) rpm = -rpm; // sens négatif
    return rpm;
}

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
 * @brief Convertit un angle de roulis en angle servo (0-180°).
 *
 * Angle de roulis :
 *   -90° (gauche) -> servo à 0°
 *     0° (plat)   -> servo à 90°
 *   +90° (droite) -> servo à 180°
 *
 * @param rollAngle Angle de roulis en degrés (-90 à +90)
 * @return Angle servo en degrés (0 à 180)
 */
static int16_t rollToServoAngle(int16_t rollAngle) {
  // Limiter l'angle de roulis
  rollAngle = clamp(rollAngle, -MAX_ROLL_ANGLE, MAX_ROLL_ANGLE);

  // Conversion : servoAngle = rollAngle + 90
  // -90° -> 0°, 0° -> 90°, +90° -> 180°
  return rollAngle + SERVO_CENTER_ANGLE;
}

/**
 * @brief Convertit un angle de cap en angle servo pour suivre le Nord.
 *
 * L'objectif est que le servo pointe toujours vers le Nord, donc
 * le servo doit compenser la rotation de la maquette.
 *
 * @param headingAngle Angle de cap actuel en degrés (0-359°)
 *                     0° = Nord, 90° = Est, 180° = Sud, 270° = Ouest
 * @return Angle servo en degrés (0 à 180)
 */
static int16_t headingToServoAngle(int16_t headingAngle) {
  // Normaliser l'angle de cap dans la plage 0-359°
  while (headingAngle < 0) headingAngle += 360;
  while (headingAngle >= 360) headingAngle -= 360;

  // Convertir en plage -180° à +180°
  if (headingAngle > 180) {
    headingAngle -= 360;
  }

  // Si la maquette fait face au Nord (0°), le servo est au centre (90°)
  // Si la maquette tourne à droite (+angle), le servo doit tourner à gauche (-angle)
  // Formule : servoAngle = 90 - (headingAngle / 2)
  // Diviser par 2 pour mapper 360° de cap sur 180° de servo

  int16_t servoAngle = SERVO_CENTER_ANGLE - (headingAngle / 2);

  return clamp(servoAngle, 0, 180);
}

/**
 * @brief Gère le mode Manuel (potentiomètre).
 */
static void handleManualMode(void) {
  // Lire le potentiomètre pour le servo
  int16_t servoAngle = potentiometre_toServoAngle();
   int16_t motorSpeedPercent = potentiometre_toMotorSpeed();

    // Déterminer ce qui est actif : servo ou moteur
    // Si angle servo différent de 90 => on contrôle le servo
    // Sinon, on contrôle le moteur
    if(servoAngle != 90) {
        // Contrôle du servo
        servo_setAngle(servoAngle);
        moteur_dc_stop(); // moteur à l'arrêt

        // Debug Serial
        Serial.print("Mode Manuel - Servo Angle: ");
        Serial.print(servoAngle);
        Serial.println(" deg");

    } else if(motorSpeedPercent != 0) {
        // Contrôle du moteur
        moteur_dc_setSpeed(motorSpeedPercent);

        // Calcul RPM simulé
        int16_t simulatedRPM = calculateSimulatedRPM(motorSpeedPercent);

        // Debug Serial
        Serial.print("Mode Manuel - Moteur Speed: ");
        Serial.print(motorSpeedPercent);
        Serial.print("% | RPM simulé: ");
        Serial.println(simulatedRPM);

        // Servo au centre
        servo_setAngle(90);

        } else {
        // Ni servo ni moteur => tout à l'arrêt
        moteur_dc_stop();
        servo_setAngle(90);
    }
}

/**
 * @brief Gère le mode Accel (accéléromètre).
 *
 * @param rollAngle Angle de roulis en degrés
 * @param pitchAngle Angle de tangage en degrés
 */
static void handleAccelMode(int16_t rollAngle, int16_t pitchAngle) {
  // Servo contrôlé par le roulis
  int16_t servoAngle = rollToServoAngle(rollAngle);
  servo_setAngle(servoAngle);

  // Moteur DC contrôlé par le tangage
  int16_t motorSpeed = moteur_dc_angleToSpeed(pitchAngle);
  moteur_dc_setSpeed(motorSpeed);
}

/**
 * @brief Gère le mode Cap (magnétomètre).
 *
 * @param headingAngle Angle de cap en degrés (0-359°)
 */
static void handleCapMode(int16_t headingAngle) {
  // Servo orienté vers le Nord
  int16_t servoAngle = headingToServoAngle(headingAngle);
  servo_setAngle(servoAngle);

  // Le moteur DC n'est pas utilisé en mode Cap
  moteur_dc_stop();
}

/* ============================================================
 * API PUBLIQUE
 * ============================================================ */

void controle_init(const ControleConfig* config) {
  if (config == NULL) {
    return;
  }

  // Initialiser le servo-moteur
  servo_init(config->servoPin);

  // Initialiser le moteur DC
  MoteurDCConfig motorConfig;
  motorConfig.pinIN1 = config->moteurIN1;
  motorConfig.pinIN2 = config->moteurIN2;
  motorConfig.pinPWM = config->moteurPWM;
  moteur_dc_init(&motorConfig);

  // Initialiser le potentiomètre
  potentiometre_init(config->potentiometrePin);

  // Initialiser le tachymètre
  tachymetre_init(config->tachymetrePin, config->tachyPulsesPerRev);

  state.initialized = true;
  state.lastMode = MODE_MANUAL;
}

void controle_update(ControlMode mode, int16_t rollAngle,
                     int16_t pitchAngle, int16_t headingAngle) {
  
  if (!state.initialized) {
    return;
  }

  // Réinitialiser si le mode change
  if (mode != state.lastMode) {
    // Arrêter les moteurs lors du changement de mode
    moteur_dc_stop();
    state.lastMode = mode;
  }

  // Gérer selon le mode actif
  switch (mode) {
    case MODE_MANUAL:
      handleManualMode();
      break;

    case MODE_ACCEL:
      handleAccelMode(rollAngle, pitchAngle);
      break;

    case MODE_CAP:
      handleCapMode(headingAngle);
      break;

    default:
      controle_emergencyStop();
      break;
  }

  // Mettre à jour le servo (pour la limitation de vitesse)
  servo_update();

  // Mettre à jour le tachymètre
  tachymetre_update();
}

int16_t controle_getServoAngle(void) {
  return servo_getAngle();
}

int16_t controle_getMotorSpeed(void) {
  return moteur_dc_getSpeed();
}

RotationData controle_getRotationData(void) {
  RotationData data;
  data.direction = moteur_dc_getDirection();
  data.speed_rpm = tachymetre_getSignedRPM(data.direction);
  return data;
}

void controle_emergencyStop(void) {
  moteur_dc_stop();
  servo_setAngle(SERVO_CENTER_ANGLE);
}
