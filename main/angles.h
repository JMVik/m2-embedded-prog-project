#ifndef ANGLES_H
#define ANGLES_H

#include <stdint.h>

/**
 * @file angles.h
 * @brief Gestion des données angulaires du système.
 *
 * Ce module fournit les angles de roulis, tangage et l'écart
 * angulaire par rapport au pôle Nord, exprimés en degrés.
 * Les calculs et acquisitions sont réalisés ailleurs.
 */

/**
 * @struct AnglesData
 * @brief Données angulaires exprimées en degrés.
 */
typedef struct {
  int16_t roll;   /**< Angle de roulis (°) */
  int16_t pitch;  /**< Angle de tangage (°) */
  int16_t north;  /**< Écart angulaire avec le Nord (°) */
} AnglesData;

/**
 * @brief Initialise les données angulaires.
 */
void angles_init(void);

/**
 * @brief Récupère les angles courants.
 *
 * @return AnglesData Structure contenant les angles courants
 */
AnglesData angles_get(void);

/**
 * @brief Met à jour les angles courants.
 *
 * Cette fonction est appelée par le module d'acquisition/calcule
 * des capteurs afin de fournir à l'IHM les nouvelles valeurs angulaires.
 *
 * @param roll  Angle de roulis (°)
 * @param pitch Angle de tangage (°)
 * @param north Écart angulaire avec le pôle Nord (°)
 */
void angles_set(int16_t roll, int16_t pitch, int16_t north);

#endif /* ANGLES_H */
