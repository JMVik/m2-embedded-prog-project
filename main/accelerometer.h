#ifndef ACCELEROMETRE_H
#define ACCELEROMETRE_H

#include <Arduino.h>

/**
 * @brief Structure de données pour la gestion des inclinaisons.
 * Cette structure permet de passer les paramètres sans utiliser de variables globales
 */
struct AccelData {
    int16_t roll;               // Consigne d'inclinaison de l'axe de roulis (0 à 180)
    int16_t pitch;              // Angle de tangage pour le moteur DC (-90 à 90°)
    int16_t smoothServoAngle;   // Position angulaire du servo limitée en vitesse (20°/sec)
    uint32_t lastTimeRecord;    // Horodatage pour le calcul de la vitesse angulaire
};

/**
 * @brief Initialise les périphériques et la configuration nécessaires aux capteurs
 * @param data Pointeur vers la structure de données à initialiser
 */
void initAccel(AccelData *a);

/**
 * @brief Fonction maîtresse gérant l'acquisition et le filtrage cinématique
 * @param data Pointeur vers la structure de données à mettre à jour
 * @param modeNumerique Booléen pour choisir entre le capteur analogique ou numérique
 */
void getAccelerometerData(AccelData *data, bool modeNumerique);

#endif