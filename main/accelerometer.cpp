#include "accelerometer.h"
#include <Wire.h>

// Définition des constantes matérielles
static const uint8_t BMA220_ADDR = 0x0A;  // Adresse I2C de l'accéléromètre numérique
static const int PIN_ANALOG_X = A0;       // Entrée analogique pour l'axe de roulis
static const int PIN_ANALOG_Y = A1;       // Entrée analogique pour l'axe de tangage

void initAccel(AccelData *a) {
    Wire.begin(); // Initialisation bus I2C pour capteur numérique
    systemeAccel.roll = 90; 
    systemeAccel.pitch = 0;
    systemeAccel.smoothServoAngle = 90;
    systemeAccel.lastTimeRecord = millis();
}

/**
 * @brief Réalise l'acquisition sur le capteur analogique
 * @param data Structure cible pour le stockage des angles calculés
 * Traitement : Convertit la tension analogique en angles via la fonction inverse du bloc ADC
 */
static void readAnalog(AccelData *data) {
    int32_t x = analogRead(PIN_ANALOG_X);
    int32_t y = analogRead(PIN_ANALOG_Y);

    data->roll = map(x, 130, 390, 0, 180);
    data->pitch = map(y, 130, 390, -90, 90);
}

/**
 * @brief Réalise l'acquisition sur le capteur numérique BMA220
 * @param data Structure cible pour le stockage des angles calculés
 * Traitement : Lecture des registres d'accélération et conversion en degrés
 */
static void readNumeric(AccelData *data) {
    Wire.beginTransmission(BMA220_ADDR);
    Wire.write(0x04); // Accès au registre de l'axe X
    Wire.endTransmission();
    Wire.requestFrom(BMA220_ADDR, (uint8_t)2);

    if (Wire.available() >= 2) {
        int8_t x_raw = (int8_t)Wire.read() >> 2; 
        int8_t y_raw = (int8_t)Wire.read() >> 2;
        data->roll = map(x_raw + 1, -16, 16, 0, 180);
        data->pitch = map(y_raw + 2, -16, 16, -90, 90);
    }
}

/**
 * @brief Assure le respect de la dynamique maximale du servo-moteur
 * @param data Pointeur vers les mesures et l'état précédent
 * Traitement : Limite la variation angulaire à 20°/s maximum par calcul de delta temporel
 */
static void applySpeedConstraint(AccelData *data) {
    uint32_t nowTime = millis();
    uint32_t dt = nowTime - data->lastTimeRecord;
    if (dt == 0) return;

    int16_t deltaMax = (20 * dt) / 1000;
    if (deltaMax < 1 && dt > 50) deltaMax = 1;

    int16_t error = data->roll - data->smoothServoAngle;

    if (abs(error) > deltaMax) {
        data->smoothServoAngle += (error > 0) ? deltaMax : -deltaMax;
    } else {
        data->smoothServoAngle = data->roll;
    }
    data->lastTimeRecord = nowTime;
}

void getAccelerometerData(AccelData *data, bool numericMode) {
    if (numericMode) readNumeric(data);
    else readAnalog(data);
    
    applySpeedConstraint(data);
}