#ifndef POTENTIOMETRE_H
#define POTENTIOMETRE_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @file potentiometre.h
 * @brief Gestion du potentiomètre pour pilotage manuel.
 *
 * Ce module gère la lecture d'un potentiomètre analogique et sa conversion
 * en différentes valeurs utilisables (angle, vitesse).
 */

/**
 * @brief Initialise le module potentiomètre.
 *
 * Configure la broche analogique pour la lecture du potentiomètre.
 *
 * @param pin Numéro de la broche analogique Arduino (A0, A1, etc.)
 */
void potentiometre_init(uint8_t pin);

/**
 * @brief Lit la valeur brute du potentiomètre.
 *
 * @return Valeur ADC brute (0 à 1023)
 */
uint16_t potentiometre_readRaw(void);

/**
 * @brief Convertit la position du potentiomètre en angle pour le servo.
 *
 * Convertit la valeur du potentiomètre (0-1023) en angle (0-180°).
 * Relation : 1 tour de potentiomètre = 180° de débattement.
 *
 * @return Angle en degrés (0 à 180)
 */
int16_t potentiometre_toServoAngle(void);

/**
 * @brief Convertit la position du potentiomètre en vitesse moteur.
 *
 * Convertit la valeur du potentiomètre en vitesse moteur (-100 à +100%).
 * Position centrale = arrêt (0%)
 * Position basse = rotation arrière (négatif)
 * Position haute = rotation avant (positif)
 *
 * @return Vitesse en pourcentage (-100 à +100)
 */
int16_t potentiometre_toMotorSpeed(void);

/**
 * @brief Vérifie si le potentiomètre est disponible.
 *
 * @return true si le potentiomètre est initialisé et fonctionnel
 */
bool potentiometre_isAvailable(void);

#endif /* POTENTIOMETRE_H */
