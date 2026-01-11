#ifndef ROTATION_H
#define ROTATION_H

#include <stdint.h>

/**
 * @file rotation.h
 * @brief Gestion de la rotation de l'arbre moteur.
 */

/**
 * @enum RotationDirection
 * @brief Sens de rotation du moteur.
 */
typedef enum {
  ROT_STOP = 0,   /**< Moteur à l'arrêt */
  ROT_CW,         /**< Sens horaire */
  ROT_CCW         /**< Sens anti-horaire */
} RotationDirection;

/**
 * @struct RotationData
 * @brief Données de rotation moteur.
 */
typedef struct {
  int16_t speed_rpm;          /**< Vitesse en tours/minute */
  RotationDirection direction; /**< Sens de rotation */
} RotationData;

/**
 * @brief Initialise le module rotation.
 */
void rotation_init(void);

/**
 * @brief Met à jour les données de rotation.
 *
 * @param speed_rpm Vitesse en tr/min
 * @param dir Sens de rotation
 */
void rotation_set(int16_t speed_rpm, RotationDirection dir);

/**
 * @brief Récupère les données de rotation courantes.
 *
 * @return RotationData
 */
RotationData rotation_get(void);

#endif /* ROTATION_H */
