/**
 * @file main.ino
 * @brief Programme principal du projet de pilotage de moteurs.
 *
 * Ce programme intègre tous les modules développés par les étudiants :
 * - IHM (Interface Homme-Machine)
 * - Contrôle des moteurs (servo et DC)
 * - Mesure des angles (accéléromètre)
 * - Mesure du cap (magnétomètre)
 *
 * @note Les modules qui ne sont pas encore développés par les autres étudiants
 *       utilisent des valeurs par défaut.
 */

// Modules existants (IHM)
#ifdef USE_IHM
#include "joystick.h"
#include "ihm.h"
#include "angles.h"
#endif

// Modules de contrôle des moteurs
#include "controle_moteurs.h"
#include "mode_moteur.h"
#include "rotation.h"

/* ============================================================
 * CONFIGURATION MATÉRIELLE
 * ============================================================ */

// Broches du servo-moteur
#define SERVO_PIN            9

// Broches du moteur DC (pont en H L298N)
#define MOTOR_IN1            7
#define MOTOR_IN2            8
#define MOTOR_PWM            6

// Broche du potentiomètre
#define POT_PIN              A0

// Broche du tachymètre (doit supporter les interruptions)
#define TACHY_PIN            2
#define TACHY_PULSES_PER_REV 20   // À ajuster selon le capteur réel

/* ============================================================
 * VARIABLES GLOBALES (à remplacer par modules capteurs)
 * ============================================================ */

// Angles simulés (en attendant les modules des autres étudiants)
static int16_t simulatedRoll = 0;
static int16_t simulatedPitch = 0;
static int16_t simulatedHeading = 0;

/* ============================================================
 * FONCTIONS D'INITIALISATION
 * ============================================================ */

/**
 * @brief Initialisation du système.
 */
void setup() {
  // Initialiser la communication série pour le debug
  Serial.begin(9600);
  Serial.println(F("=== Demarrage du systeme ==="));

#ifdef USE_IHM
  // Initialiser le joystick et l'IHM
  joystick_init();
  ihm_init();
  Serial.println(F("IHM initialisee"));
#endif

  // Initialiser le mode de contrôle
  mode_moteur_init();
  Serial.println(F("Mode moteur initialise"));

  // Configuration du système de contrôle des moteurs
  ControleConfig config;
  config.servoPin = SERVO_PIN;
  config.moteurIN1 = MOTOR_IN1;
  config.moteurIN2 = MOTOR_IN2;
  config.moteurPWM = MOTOR_PWM;
  config.potentiometrePin = POT_PIN;
  config.tachymetrePin = TACHY_PIN;
  config.tachyPulsesPerRev = TACHY_PULSES_PER_REV;

  controle_init(&config);
  Serial.println(F("Controle moteurs initialise"));

  Serial.println(F("=== Systeme pret ==="));
}

/* ============================================================
 * BOUCLE PRINCIPALE
 * ============================================================ */

/**
 * @brief Boucle principale du programme.
 */
void loop() {
#ifdef USE_IHM
  // Gérer l'interface utilisateur
  JoyAction action = joystick_read();
  if (action != JOY_NONE) {
    ihm_update(action);
    delay(200);
  }
#endif

  // Récupérer le mode de pilotage actuel
  ControlMode mode = mode_moteur_get();

  // TODO: Récupérer les angles réels des capteurs (modules des autres étudiants)
  // Pour l'instant, utiliser des valeurs simulées ou lire depuis Serial
  // simulatedRoll = angles_getRoll();
  // simulatedPitch = angles_getPitch();
  // simulatedHeading = cap_getHeading();

  // Mettre à jour le contrôle des moteurs
  controle_update(mode, simulatedRoll, simulatedPitch, simulatedHeading);

  // Récupérer et afficher les données de rotation
  RotationData rotData = controle_getRotationData();

  // TODO: Envoyer les données à l'IHM pour affichage
  // rotation_set(rotData.speed_rpm, rotData.direction);

  // Debug sur Serial (à retirer en production)
  static uint32_t lastDebugTime = 0;
  if (millis() - lastDebugTime > 1000) {
    lastDebugTime = millis();

    Serial.print(F("Mode: "));
    Serial.print(mode);
    Serial.print(F(" | Servo: "));
    Serial.print(controle_getServoAngle());
    Serial.print(F("deg | Moteur: "));
    Serial.print(controle_getMotorSpeed());
    Serial.print(F("% | RPM: "));
    Serial.println(rotData.speed_rpm);
  }

  // Petit délai pour stabiliser la boucle
  delay(50);
}
