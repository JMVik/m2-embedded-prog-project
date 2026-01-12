#ifndef MOTOR_TYPES_H
#define MOTOR_TYPES_H

#include <stdint.h>

/**
 * @enum ControlMode
 * @brief Mode de pilotage moteur
 */
typedef enum
{
    MODE_MANUAL = 0,
    MODE_ACCEL  = 1,
    MODE_COMPASS = 2
} ControlMode;

/**
 * @struct ServoState
 * @brief État interne du servo moteur
 */
typedef struct
{
    uint8_t currentAngle;   // Angle actuel (0–180°)
    uint8_t targetAngle;    // Angle cible
    uint32_t lastUpdateMs;  // Dernière mise à jour temporelle
} ServoState;

/**
 * @struct DCMotorCommand
 * @brief Commande moteur DC
 */
typedef struct
{
    int8_t direction;   // -1, 0, +1
    uint8_t speed;      // 0–255 (PWM)
} DCMotorCommand;

#endif
