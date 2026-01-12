#include "motor_controller.h"
#include "servo_control.h"
#include "dc_motor_control.h"

// ===== Fonctions utilitaires internes =====

static uint8_t potToServo(uint16_t pot)
{
    return map(pot, 0, 1023, 0, 180);
}

static uint8_t compassToServo(int16_t cap)
{
    if (cap < 0) cap = 0;
    if (cap > 360) cap = 360;

    return (cap <= 180) ? cap : (cap - 180);
}

// ===== API publique =====

void MotorController_Init(MotorController* ctrl,
                          uint8_t servoPin,
                          uint8_t dcIn1,
                          uint8_t dcIn2,
                          uint8_t dcEnable)
{
    Servo_Init(&ctrl->servo, servoPin, &ctrl->servoState);
    DCMotor_Init(dcIn1, dcIn2, dcEnable);
}

void MotorController_Manual(MotorController* ctrl,
                            uint16_t potValue)
{
    ctrl->servoState.targetAngle = potToServo(potValue);

    DCMotorCommand stop = {0, 0};
    DCMotor_Apply(&stop);
}

void MotorController_Accel(MotorController* ctrl,
                           int16_t rollDeg,
                           int16_t pitchDeg)
{
    ctrl->servoState.targetAngle =
        Servo_ComputeTargetFromInclination(rollDeg);

    DCMotorCommand cmd =
        DCMotor_ComputeFromPitch(pitchDeg);

    DCMotor_Apply(&cmd);
}

void MotorController_Compass(MotorController* ctrl,
                             int16_t capDeg)
{
    ctrl->servoState.targetAngle =
        compassToServo(capDeg);

    DCMotorCommand stop = {0, 0};
    DCMotor_Apply(&stop);
}

void MotorController_Update(MotorController* ctrl,
                            uint32_t nowMs)
{
    Servo_Update(&ctrl->servo, &ctrl->servoState, nowMs);
}

uint8_t MotorController_GetServoAngle(const MotorController* ctrl)
{
    return ctrl->servoState.currentAngle;
}

int16_t MotorController_GetMotorRPM(void)
{
    return DCMotor_GetRPM();
}

// ===== Manuel : servo uniquement =====
void MotorController_ManualServo(MotorController* ctrl,
                                 uint16_t potValue)
{
    ctrl->servoState.targetAngle = map(potValue, 0, 1023, 0, 180);

    DCMotorCommand stop = {0, 0};
    DCMotor_Apply(&stop);
}

// ===== Manuel : moteur DC uniquement =====
void MotorController_ManualDC(uint16_t potValue)
{
    DCMotorCommand cmd;
    int16_t centered = potValue - 512;

    if (centered > 30)
    {
        cmd.direction = 1;
        cmd.speed = map(centered, 30, 511, 60, 255);
    }
    else if (centered < -30)
    {
        cmd.direction = -1;
        cmd.speed = map(-centered, 30, 511, 60, 255);
    }
    else
    {
        cmd.direction = 0;
        cmd.speed = 0;
    }

    DCMotor_Apply(&cmd);
}

