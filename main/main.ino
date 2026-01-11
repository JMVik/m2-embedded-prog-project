#include "accelerometer.h"
#include "magneto.h"
#include "joystick.h"
#include "ihm.h"
#include "angles.h"

// Instance locale unique (Passée par pointeur aux fonctions) 
AccelData systemeAccel;

Magneto mag;

void setup() {
    Serial.begin(9600);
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
    
    Serial.println("Demo Accéléromètre");
}

void loop() {
    getAccelerometerData(&systemeAccel, false);

    Magneto_readRaw(&mag);
    Magneto_computeHeading(&mag);

    Serial.print("Cap (deg) : ");
    Serial.println(Magneto_getHeading(&mag));

    Serial.print("ROULIS (Servo 0-180): ");
    Serial.print(systemeAccel.smoothServoAngle);
    Serial.print(" | TANGAGE (Moteur DC): ");
    Serial.print(systemeAccel.pitch);
    Serial.println("°");

    JoyAction action = joystick_read();

    if (action != JOY_NONE) {
      ihm_update(action);
      delay(200);
    }

    delay(100);
}