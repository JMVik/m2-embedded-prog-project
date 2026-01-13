#include "servo_control.h"

// ==================================================
// Constantes servo
// ==================================================

#define SERVO_MIN_ANGLE 0
#define SERVO_MAX_ANGLE 180
#define SERVO_CENTER    90
#define SERVO_MAX_SPEED_DEG_PER_S 20

// ==================================================
// Initialisation
// ==================================================

void Servo_Init(Servo* servo, uint8_t pin, ServoState* state)
{
    servo->attach(pin);

    state->currentAngle = SERVO_CENTER;
    state->targetAngle  = SERVO_CENTER;
    state->lastUpdateMs = millis();

    servo->write(SERVO_CENTER);
}

// ==================================================
// Calcul consigne servo (AVEC SATURATION)
// ==================================================

uint8_t Servo_ComputeTargetFromInclination(int16_t rollisDeg)
{
    // Recentrage du repère
    int16_t inclinaison = rollisDeg - 90;

    // Limitation physique (sécurité)
    if (inclinaison > 90)  inclinaison = 90;
    if (inclinaison < -90) inclinaison = -90;
    
    int16_t angle = SERVO_CENTER + inclinaison;

    // Saturation absolue
    if (angle < SERVO_MIN_ANGLE) angle = SERVO_MIN_ANGLE;
    if (angle > SERVO_MAX_ANGLE) angle = SERVO_MAX_ANGLE;

    return (uint8_t)angle;
}


// ==================================================
// Mise à jour progressive (20°/s)
// ==================================================

void Servo_Update(Servo* servo, ServoState* state, uint32_t currentTimeMs)
{
    uint32_t deltaMs = currentTimeMs - state->lastUpdateMs;

    if (deltaMs < (1000 / SERVO_MAX_SPEED_DEG_PER_S))
        return;

    if (state->currentAngle < state->targetAngle)
        state->currentAngle++;
    else if (state->currentAngle > state->targetAngle)
        state->currentAngle--;

    // Sécurité ultime
    if (state->currentAngle < SERVO_MIN_ANGLE)
        state->currentAngle = SERVO_MIN_ANGLE;
    if (state->currentAngle > SERVO_MAX_ANGLE)
        state->currentAngle = SERVO_MAX_ANGLE;

    servo->write(state->currentAngle);
    state->lastUpdateMs = currentTimeMs;
}
