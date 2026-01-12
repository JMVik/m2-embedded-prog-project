#include "motor_controller.h"

// ===== Configuration matérielle =====
#define SERVO_PIN   9
#define DC_IN1      2
#define DC_IN2      3
#define DC_ENABLE   11
#define POT_PIN     A0

// ===== Etat système =====
static ControlMode currentMode = MODE_MANUAL;
static int16_t rollDeg  = 0;
static int16_t pitchDeg = 0;
static int16_t capDeg   = 0;
static uint8_t manualTarget = 0; // 0 = SERVO, 1 = DC

// ===== Contrôleur moteur =====
MotorController motors;

void printStatus(void)
{
    Serial.println(F("===== ETAT SYSTEME ====="));

    Serial.print(F("Mode           : "));
    Serial.println(currentMode);

    Serial.print(F("Servo angle    : "));
    Serial.println(
        MotorController_GetServoAngle(&motors)
    );

    Serial.print(F("Roulis (deg)   : "));
    Serial.println(rollDeg);

    Serial.print(F("Tangage (deg)  : "));
    Serial.println(pitchDeg);

    Serial.print(F("Cap (deg)      : "));
    Serial.println(capDeg);

    Serial.print(F("Vitesse moteur : "));
    Serial.print(
        MotorController_GetMotorRPM()
    );
    Serial.println(F(" tr/min"));

    Serial.println(F("========================"));
}

void handleSerial(void)
{
    if (!Serial.available()) return;

    char cmd = Serial.read();

    switch (cmd)
    {
        case 'm': currentMode = (ControlMode)Serial.parseInt(); break;
        case 't': manualTarget = Serial.parseInt(); break;
        case 'r': rollDeg  = Serial.parseInt(); break;
        case 'p': pitchDeg = Serial.parseInt(); break;
        case 'c': capDeg   = Serial.parseInt(); break;
        case '?': printStatus(); break;
    }

    while (Serial.available()) Serial.read();
}


// ===== Setup =====
void setup()
{
    Serial.begin(115200);
    pinMode(POT_PIN, INPUT);

    MotorController_Init(&motors,
                         SERVO_PIN,
                         DC_IN1,
                         DC_IN2,
                         DC_ENABLE);

    Serial.println(F("Systeme initialise"));
}

// ===== Loop =====
void loop()
{
    handleSerial();
    uint32_t now = millis();
    uint16_t pot = analogRead(POT_PIN);

    switch (currentMode)
    {
        case MODE_MANUAL:
            if (manualTarget == 0)
                MotorController_ManualServo(&motors, pot);
            else
                MotorController_ManualDC(pot);
            break;

        case MODE_ACCEL:
            MotorController_Accel(&motors, rollDeg, pitchDeg);
            break;

        case MODE_COMPASS:
            MotorController_Compass(&motors, capDeg);
            break;
    }

    MotorController_Update(&motors, now);
}

