#include "motor_controller.h"
#include "accelerometer.h"
#include "magneto.h"
#include "joystick.h"
#include "ihm.h"
#include "angles.h"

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

// Instance locale unique (Passée par pointeur aux fonctions) 
AccelData systemeAccel;
Magneto mag;
bool isAccelNumeric;
MotorController motors;

void setup() {
    isAccelNumeric = true;
    initAccel();
    Magneto_init(&mag);
    joystick_init();
    ihm_init();

    // CALIBRATION : mesure l'offset initial (tourner la maquette vers Nord réel lors du téléversement)
    Magneto_readRaw(&mag);
    Magneto_computeHeading(&mag);
    int16_t current = Magneto_getHeading(&mag);
    Magneto_setOffset(&mag, 360 - current); // ajustement automatique
    
    // Initialisation des valeurs de départ
    systemeAccel.roll = 90; 
    systemeAccel.pitch = 0;
    systemeAccel.smoothServoAngle = 90;
    systemeAccel.lastTimeRecord = millis();

    Serial.begin(115200);
    pinMode(POT_PIN, INPUT);

    MotorController_Init(&motors,
                         SERVO_PIN,
                         DC_IN1,
                         DC_IN2,
                         DC_ENABLE);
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

void loop() {
    getAccelerometerData(&systemeAccel, isAccelNumeric);

    Magneto_readRaw(&mag);
    Magneto_computeHeading(&mag);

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

    JoyAction action = joystick_read();
    ihm_update(action, &mag, &systemeAccel);
    delay(100);
}
