#include "accelerometer.h"

// Instance locale unique (Passée par pointeur aux fonctions) 
AccelData systemeAccel;

void setup() {
    Serial.begin(9600);
    initAccel();
    
    // Initialisation des valeurs de départ
    systemeAccel.roll = 90; 
    systemeAccel.pitch = 0;
    systemeAccel.smoothServoAngle = 90;
    systemeAccel.lastTimeRecord = millis();
    
    Serial.println("Demo Accéléromètre");
}

void loop() {
    getAccelerometerData(&systemeAccel, false);

    Serial.print("ROULIS (Servo 0-180): ");
    Serial.print(systemeAccel.smoothServoAngle);
    Serial.print(" | TANGAGE (Moteur DC): ");
    Serial.print(systemeAccel.pitch);
    Serial.println("°");

    delay(40);
}