#ifndef SERVO_H
#define SERVO_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @file servo.h
 * @brief Gestion du servo-moteur avec limitation de vitesse angulaire.
 *
 * Ce module contrôle un servo-moteur avec une plage de 0° à 180°.
 * La vitesse angulaire est limitée à 20°/s maximum pour assurer
 * un mouvement fluide et contrôlé.
 */

/**
 * @brief Initialise le module servo-moteur.
 *
 * Configure la broche PWM et positionne le servo à 90° (position centrale).
 *
 * @param pin Numéro de la broche Arduino connectée au servo
 */
void servo_init(uint8_t pin);

/**
 * @brief Définit l'angle cible du servo-moteur.
 *
 * Cette fonction applique automatiquement la limitation de vitesse
 * angulaire de 20°/s. L'angle sera atteint progressivement.
 *
 * @param angle_deg Angle cible en degrés (0 à 180)
 */
void servo_setAngle(int16_t angle_deg);

/**
 * @brief Met à jour progressivement la position du servo.
 *
 * Cette fonction doit être appelée régulièrement dans la boucle principale
 * pour permettre au servo d'atteindre progressivement l'angle cible
 * en respectant la limitation de vitesse angulaire.
 *
 * Fréquence d'appel recommandée : toutes les 50ms (20Hz)
 */
void servo_update(void);

/**
 * @brief Récupère l'angle actuel du servo.
 *
 * @return Angle actuel en degrés (0 à 180)
 */
int16_t servo_getAngle(void);

/**
 * @brief Récupère l'angle cible du servo.
 *
 * @return Angle cible en degrés (0 à 180)
 */
int16_t servo_getTargetAngle(void);

/**
 * @brief Vérifie si le servo a atteint sa position cible.
 *
 * @return true si l'angle actuel correspond à l'angle cible, false sinon
 */
bool servo_hasReachedTarget(void);

#endif /* SERVO_H */
