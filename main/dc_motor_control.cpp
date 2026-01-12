#include "dc_motor_control.h"
#include <Arduino.h>

// ===============================
// Broches moteur
// ===============================

static uint8_t IN1, IN2, EN;

// ===============================
// Variables internes
// ===============================

static uint8_t lastPWM = 0;
static int8_t lastDirection = 0;

// ===============================
// Constantes moteur
// ===============================

#define DC_MIN_PWM 60
#define DC_MAX_PWM 255
#define DC_MAX_RPM 300   // hypothèse réaliste

// ===============================
// Initialisation moteur
// ===============================

void DCMotor_Init(uint8_t pinIn1, uint8_t pinIn2, uint8_t pinEnable)
{
    IN1 = pinIn1;
    IN2 = pinIn2;
    EN  = pinEnable;

    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(EN, OUTPUT);

    analogWrite(EN, 0);
}

// ===============================
// Loi de commande moteur (accéléro)
// ===============================

DCMotorCommand DCMotor_ComputeFromPitch(int16_t pitchDeg)
{
    DCMotorCommand cmd;

    if (pitchDeg > 90) pitchDeg = 90;
    if (pitchDeg < -90) pitchDeg = -90;

    if (pitchDeg > 3)
    {
        cmd.direction = 1;
        cmd.speed = map(pitchDeg, 3, 90, DC_MIN_PWM, DC_MAX_PWM);
    }
    else if (pitchDeg < -3)
    {
        cmd.direction = -1;
        cmd.speed = map(-pitchDeg, 3, 90, DC_MIN_PWM, DC_MAX_PWM);
    }
    else
    {
        cmd.direction = 0;
        cmd.speed = 0;
    }

    return cmd;
}

// ===============================
// Application commande moteur
// ===============================

void DCMotor_Apply(const DCMotorCommand* cmd)
{
    lastPWM = cmd->speed;
    lastDirection = cmd->direction;

    if (cmd->direction > 0)
    {
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
    }
    else if (cmd->direction < 0)
    {
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, HIGH);
    }
    else
    {
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
    }

    analogWrite(EN, cmd->speed);
}

// ===============================
// Estimation vitesse moteur
// ===============================

int16_t DCMotor_GetRPM(void)
{
    if (lastDirection == 0 || lastPWM == 0)
        return 0;

    int16_t rpm = (int32_t)lastPWM * DC_MAX_RPM / 255;

    if (lastDirection < 0)
        rpm = -rpm;

    return rpm;
}
