#include "accelerometer.h"
#include "magneto.h"
#include "joystick.h"
#include "ihm.h"
#include "angles.h"

// Instance locale unique (Passée par pointeur aux fonctions) 
AccelData systemeAccel;
Magneto mag;
bool isAccelNumeric;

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
}

void loop() {
    getAccelerometerData(&systemeAccel, isAccelNumeric);

    Magneto_readRaw(&mag);
    Magneto_computeHeading(&mag);

    JoyAction action = joystick_read();
    ihm_update(action, &mag, &systemeAccel);
    delay(100);
}