#ifndef DC_MOTOR_CONTROL_H
#define DC_MOTOR_CONTROL_H

#include <Arduino.h>
#include <stdint.h>
#include "motor_type.h"

/**
 * @brief Initialise le moteur DC
 */
void DCMotor_Init(uint8_t pinIn1, uint8_t pinIn2, uint8_t pinEnable);

/**
 * @brief Calcule la commande moteur à partir du tangage
 */
DCMotorCommand DCMotor_ComputeFromPitch(int16_t pitchDeg);

/**
 * @brief Applique la commande moteur DC
 */
void DCMotor_Apply(const DCMotorCommand* cmd);

/**
 * @brief Initialise la mesure de vitesse (RPM)
 * @param pinSignal Broche du capteur (signal carré)
 */
void DCMotor_RPM_Init(uint8_t pinSignal);

/**
 * @brief Met à jour le calcul RPM
 * @param currentTimeMs Temps courant (ms)
 */
void DCMotor_RPM_Update(uint32_t currentTimeMs);

/**
 * @brief Retourne la vitesse moteur signée en tours/minute
 * @return RPM signé (+ sens horaire / - sens antihoraire)
 */
int16_t DCMotor_GetRPM(void);

#endif
