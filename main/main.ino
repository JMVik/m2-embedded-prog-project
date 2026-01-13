#include "motor_controller.h"
#include "accelerometer.h"
#include "magneto.h"
#include "joystick.h"
#include "ihm.h"
#include "angles.h"

// ==================================================
// Configuration matérielle
// ==================================================
#define SERVO_PIN   10
#define DC_IN1      2
#define DC_IN2      3
#define DC_ENABLE   11
#define POT_PIN     A0

// ==================================================
// Timers logiciels
// ==================================================
static uint32_t lastSensorTime = 0;
static uint32_t lastIhmTime    = 0;

#define SENSOR_PERIOD  20    // 50 Hz capteurs
#define IHM_PERIOD     100   // 10 Hz affichage

// ==================================================
// Calibration magnétomètre
// ==================================================
static bool     magCalibrating = false;
static bool     magCalDone     = false;
static uint32_t magCalStart    = 0;

#define MAG_CAL_DURATION 8000   // durée calibration (ms)

// ==================================================
// État système
// ==================================================
static uint8_t manualTarget = 0; // 0 = SERVO, 1 = DC

// ==================================================
// Instances globales
// ==================================================
AccelData systemeAccel;
Magneto   mag;
MotorController motors;
bool isAccelNumeric;

// ==================================================
// SETUP
// ==================================================
void setup()
{
    Serial.begin(115200);

    // ----- Initialisations -----
    isAccelNumeric = true;
    initAccel();
    systemeAccel.roll = 90; 
    systemeAccel.pitch = 0;
    systemeAccel.smoothServoAngle = 90;
    systemeAccel.lastTimeRecord = millis();

    Magneto_init(&mag);
    joystick_init();
    ihm_init();

    pinMode(POT_PIN, INPUT);

    MotorController_Init(&motors,
                         SERVO_PIN,
                         DC_IN1,
                         DC_IN2,
                         DC_ENABLE);

    // ----- Démarrage calibration magnétomètre -----
    Magneto_startCalibration(&mag);
    magCalibrating = true;
    magCalStart = millis();

// ==================================================
// Gestion commandes série
// ==================================================
void handleSerial(void)
{
    if (!Serial.available()) return;

    char cmd = Serial.read();

    switch (cmd)
    {
        case 'm':
            manualTarget = Serial.parseInt();
            break;
    }

    while (Serial.available()) Serial.read();
}

// ==================================================
// LOOP PRINCIPALE
// ==================================================
void loop()
{
    uint32_t now = millis();

    // ==========================================
    // Lecture capteurs (50 Hz)
    // ==========================================
    if (now - lastSensorTime >= SENSOR_PERIOD)
    {
        lastSensorTime = now;

        // ----- Accéléromètre -----
        getAccelerometerData(&systemeAccel, isAccelNumeric);

        // ----- Magnétomètre -----
        Magneto_readRaw(&mag);

        if (magCalibrating)
        {
            Magneto_updateCalibration(&mag);

            if (now - magCalStart >= MAG_CAL_DURATION)
            {
                Magneto_finishCalibration(&mag);
                magCalibrating = false;
                magCalDone = true;
            }
        }
        else
        {
            Magneto_computeHeading(&mag);
        }

        // ----- Potentiomètre -----
        uint16_t pot = analogRead(POT_PIN);

        // ----- Gestion modes moteurs -----
        switch (mode_moteur_get())
        {
            case MODE_MANUAL:
                if (manualTarget == 0)
                    MotorController_ManualServo(&motors, pot);
                else
                    MotorController_ManualDC(pot);
                break;

            case MODE_ACCEL:
                MotorController_Accel(&motors,
                                       systemeAccel.smoothServoAngle,
                                       systemeAccel.pitch);
                break;

            case MODE_CAP:
                if (magCalDone)
                {
                    MotorController_Compass(&motors,
                                             Magneto_getHeading(&mag));
                }
                break;
        }
    }

    // ==========================================
    // Mise à jour moteurs (temps réel)
    // ==========================================
    MotorController_Update(&motors, now);

    // ==========================================
    // IHM + joystick (10 Hz)
    // ==========================================
    if (now - lastIhmTime >= IHM_PERIOD)
    {
        lastIhmTime = now;

        JoyAction action = joystick_read();
        ihm_update(action, &mag, &systemeAccel);
    }

    // ==========================================
    // Commandes série (asynchrone)
    // ==========================================
    handleSerial();
}
