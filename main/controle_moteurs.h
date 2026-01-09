#ifndef CONTROLE_MOTEURS_H
#define CONTROLE_MOTEURS_H

#include <stdint.h>
#include "mode_moteur.h"
#include "rotation.h"

/**
 * @file controle_moteurs.h
 * @brief Module principal de contrôle des moteurs (servo et DC).
 *
 * Ce module coordonne le contrôle du servo-moteur et du moteur DC
 * en fonction du mode sélectionné (Manuel, Accel, Cap).
 */

/**
 * @struct ControleConfig
 * @brief Configuration matérielle du système de contrôle.
 */
typedef struct {
  // Servo-moteur
  uint8_t servoPin;                  /**< Broche du servo-moteur */

  // Moteur DC
  uint8_t moteurIN1;                 /**< Broche IN1 du pont en H */
  uint8_t moteurIN2;                 /**< Broche IN2 du pont en H */
  uint8_t moteurPWM;                 /**< Broche PWM (EN) du pont en H */

  // Potentiomètre
  uint8_t potentiometrePin;          /**< Broche analogique du potentiomètre */

  // Tachymètre
  uint8_t tachymetrePin;             /**< Broche d'interruption du tachymètre */
  uint16_t tachyPulsesPerRev;        /**< Impulsions par tour du tachymètre */
} ControleConfig;

/**
 * @brief Initialise le système de contrôle des moteurs.
 *
 * Configure tous les modules (servo, moteur DC, potentiomètre, tachymètre).
 *
 * @param config Configuration matérielle
 */
void controle_init(const ControleConfig* config);

/**
 * @brief Met à jour le contrôle des moteurs.
 *
 * Cette fonction doit être appelée régulièrement dans la boucle principale.
 * Elle lit les capteurs appropriés selon le mode actif et commande les moteurs.
 *
 * @param mode Mode de pilotage actuel
 * @param rollAngle Angle de roulis en degrés (pour mode Accel)
 * @param pitchAngle Angle de tangage en degrés (pour mode Accel)
 * @param headingAngle Angle de cap en degrés (pour mode Cap, 0-359°)
 */
void controle_update(ControlMode mode, int16_t rollAngle,
                     int16_t pitchAngle, int16_t headingAngle);

/**
 * @brief Récupère l'angle actuel du servo-moteur.
 *
 * @return Angle en degrés (0 à 180)
 */
int16_t controle_getServoAngle(void);

/**
 * @brief Récupère la vitesse actuelle du moteur DC.
 *
 * @return Vitesse en pourcentage (-100 à +100)
 */
int16_t controle_getMotorSpeed(void);

/**
 * @brief Récupère les données de rotation mesurées.
 *
 * @return Structure RotationData avec vitesse RPM et direction
 */
RotationData controle_getRotationData(void);

/**
 * @brief Arrête tous les moteurs immédiatement.
 */
void controle_emergencyStop(void);

#endif /* CONTROLE_MOTEURS_H */
