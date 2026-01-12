#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include <Arduino.h>
#include <Servo.h>
#include "motor_type.h"

typedef struct
{
    Servo servo;
    ServoState servoState;
} MotorController;

/* Initialisation globale des moteurs */
void MotorController_Init(MotorController* ctrl,
                          uint8_t servoPin,
                          uint8_t dcIn1,
                          uint8_t dcIn2,
                          uint8_t dcEnable);

/* Application du mode MANUAL */
void MotorController_Manual(MotorController* ctrl,
                            uint16_t potValue);

/* Application du mode ACCEL */
void MotorController_Accel(MotorController* ctrl,
                           int16_t rollDeg,
                           int16_t pitchDeg);

/* Application du mode COMPASS */
void MotorController_Compass(MotorController* ctrl,
                             int16_t capDeg);

/* Mise à jour temporelle */
void MotorController_Update(MotorController* ctrl,
                            uint32_t nowMs);

/* Infos état (pour IHM) */
uint8_t MotorController_GetServoAngle(const MotorController* ctrl);
int16_t MotorController_GetMotorRPM(void);

void MotorController_ManualServo(MotorController* ctrl,
                                 uint16_t potValue);

void MotorController_ManualDC(uint16_t potValue);

#endif
