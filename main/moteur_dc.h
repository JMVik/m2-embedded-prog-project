#ifndef MOTEUR_DC_H
#define MOTEUR_DC_H

#include <stdint.h>
#include <stdbool.h>
#include "rotation.h"

/**
 * @file moteur_dc.h
 * @brief Gestion du moteur à courant continu avec contrôle bidirectionnel.
 *
 * Ce module contrôle un moteur DC via un pont en H (ex: L298N).
 * Le moteur peut tourner dans les deux sens avec une vitesse variable
 * contrôlée par PWM.
 */

/**
 * @struct MoteurDCConfig
 * @brief Configuration des broches du moteur DC.
 */
typedef struct {
  uint8_t pinIN1;      /**< Broche contrôle direction 1 */
  uint8_t pinIN2;      /**< Broche contrôle direction 2 */
  uint8_t pinPWM;      /**< Broche PWM pour la vitesse (EN) */
} MoteurDCConfig;

/**
 * @brief Initialise le module moteur DC.
 *
 * Configure les broches et arrête le moteur.
 *
 * @param config Configuration des broches
 */
void moteur_dc_init(const MoteurDCConfig* config);

/**
 * @brief Définit la vitesse et le sens de rotation du moteur.
 *
 * @param speed_percent Vitesse en pourcentage (-100 à +100)
 *                      Valeur négative = rotation inverse
 *                      Valeur positive = rotation avant
 *                      0 = arrêt
 */
void moteur_dc_setSpeed(int16_t speed_percent);

/**
 * @brief Arrête immédiatement le moteur.
 */
void moteur_dc_stop(void);

/**
 * @brief Récupère la vitesse actuelle du moteur.
 *
 * @return Vitesse en pourcentage (-100 à +100)
 */
int16_t moteur_dc_getSpeed(void);

/**
 * @brief Récupère le sens de rotation actuel.
 *
 * @return Direction de rotation (ROT_STOP, ROT_CW, ROT_CCW)
 */
RotationDirection moteur_dc_getDirection(void);

/**
 * @brief Convertit un angle d'inclinaison en vitesse moteur.
 *
 * Cette fonction implémente la relation entre l'angle du capteur
 * et la vitesse du moteur selon les spécifications du cahier des charges.
 *
 * @param angle_deg Angle d'inclinaison en degrés (-90 à +90)
 *                  0° = moteur à l'arrêt
 *                  +angle = rotation avant
 *                  -angle = rotation arrière
 * @return Vitesse en pourcentage (-100 à +100)
 */
int16_t moteur_dc_angleToSpeed(int16_t angle_deg);

#endif /* MOTEUR_DC_H */
