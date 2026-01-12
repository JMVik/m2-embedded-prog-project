#ifndef SERVO_CONTROL_H
#define SERVO_CONTROL_H

#include <stdint.h>
#include <Servo.h>
#include <Arduino.h>
#include "motor_type.h"

/**
 * @brief Initialise le servo moteur
 */
void Servo_Init(Servo* servo, uint8_t pin, ServoState* state);

/**
 * @brief Calcule l’angle cible du servo à partir du roulis
 * @param inclinationDeg Angle de roulis (°)
 * @return Angle servo saturé entre 0 et 180
 */
uint8_t Servo_ComputeTargetFromInclination(int16_t inclinationDeg);

/**
 * @brief Met à jour progressivement la position du servo
 */
void Servo_Update(Servo* servo, ServoState* state, uint32_t currentTimeMs);

#endif
