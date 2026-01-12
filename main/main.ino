#include "servo_control.h"
#include "dc_motor_control.h"

// ==================================================
// Configuration matérielle
// ==================================================

#define SERVO_PIN     9
#define DC_IN1        2
#define DC_IN2        3
#define DC_ENABLE     11
#define POT_PIN       A0

// ==================================================
// Objets
// ==================================================

Servo servoMotor;
ServoState servoState;

// ==================================================
// Variables IHM série (simulation)
// ==================================================

static ControlMode currentMode = MODE_MANUAL;
static uint8_t manualTarget = 0;   // 0 = SERVO, 1 = DC

static int16_t rollDeg  = 0;        // roulis simulé
static int16_t pitchDeg = 0;        // tangage simulé
static int16_t capDeg   = 0;        // cap simulé (0–360)

// ==================================================
// Fonctions utilitaires
// ==================================================

uint16_t readPotRaw(void)
{
    return analogRead(POT_PIN);
}

uint8_t potToServoAngle(uint16_t pot)
{
    return map(pot, 0, 1023, 0, 180);
}

DCMotorCommand potToDCMotor(uint16_t pot)
{
    DCMotorCommand cmd;
    int16_t centered = pot - 512;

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

    return cmd;
}

// ==================================================
// CAP ABSOLU (0–360) → SERVO (BOUSSOLE DOUBLE FLÈCHE)
// ==================================================

uint8_t compassToServoAngle(int16_t cap)
{
    if (cap < 0)   cap = 0;
    if (cap > 360) cap = 360;

    if (cap <= 180)
        return (uint8_t)cap;
    else
        return (uint8_t)(cap - 180);
}

// ==================================================
// Affichage état système (?)
// ==================================================

void printStatus(void)
{
    Serial.println(F("===== ETAT SYSTEME ====="));

    Serial.print(F("Mode           : "));
    Serial.println(currentMode);

    Serial.print(F("Servo angle    : "));
    Serial.println(servoState.currentAngle);

    Serial.print(F("Roulis (deg)   : "));
    Serial.println(rollDeg);

    Serial.print(F("Tangage (deg)  : "));
    Serial.println(pitchDeg);

    Serial.print(F("Cap (deg)      : "));
    Serial.println(capDeg);

    Serial.print(F("Vitesse moteur : "));
    Serial.print(DCMotor_GetRPM());
    Serial.println(F(" tr/min"));

    Serial.println(F("========================"));
}

// ==================================================
// IHM série de test
// ==================================================

void handleSerial(void)
{
    if (!Serial.available()) return;

    char cmd = Serial.read();

    switch (cmd)
    {
        case 'm': currentMode = (ControlMode)Serial.parseInt(); break;
        case 't': manualTarget = Serial.parseInt(); break;
        case 'r': rollDeg = Serial.parseInt(); break;
        case 'p': pitchDeg = Serial.parseInt(); break;
        case 'c': capDeg = Serial.parseInt(); break;
        case '?': printStatus(); break;
    }

    while (Serial.available()) Serial.read();
}

// ==================================================
// Setup
// ==================================================

void setup()
{
    Serial.begin(115200);

    pinMode(POT_PIN, INPUT);

    Servo_Init(&servoMotor, SERVO_PIN, &servoState);
    DCMotor_Init(DC_IN1, DC_IN2, DC_ENABLE);

    Serial.println(F("MODE CAP = BOUSSOLE (DOUBLE FLÈCHE)"));
}

// ==================================================
// Loop
// ==================================================

void loop()
{
    handleSerial();
    uint32_t now = millis();

    switch (currentMode)
    {
        case MODE_MANUAL:
        {
            uint16_t pot = readPotRaw();
            servoState.targetAngle = potToServoAngle(pot);

            DCMotorCommand stopCmd = {0, 0};
            DCMotor_Apply(&stopCmd);
            break;
        }

        case MODE_ACCEL:
        {
            servoState.targetAngle =
                Servo_ComputeTargetFromInclination(rollDeg);

            DCMotorCommand cmd =
                DCMotor_ComputeFromPitch(pitchDeg);
            DCMotor_Apply(&cmd);
            break;
        }

        case MODE_COMPASS:
        {
            servoState.targetAngle = compassToServoAngle(capDeg);

            DCMotorCommand stopCmd = {0, 0};
            DCMotor_Apply(&stopCmd);
            break;
        }
    }

    Servo_Update(&servoMotor, &servoState, now);
}
