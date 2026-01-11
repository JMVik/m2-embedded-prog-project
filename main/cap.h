#ifndef CAP_H
#define CAP_H

#include <stdint.h>

/**
 * @file cap.h
 * @brief Données liées au cap (pôle Nord).
 */

/**
 * @struct CapData
 * @brief Données de cap.
 *
 * north_angle : écart angulaire entre le Nord et la maquette (en degrés)
 */
typedef struct {
  int16_t north_angle;   /**< Angle par rapport au Nord (°) */
} CapData;

/**
 * @brief Initialise les données de cap.
 */
void cap_init(void);

/**
 * @brief Met à jour les données de cap.
 *
 * @param north_angle Angle par rapport au Nord (°)
 */
void cap_set(int16_t north_angle);

/**
 * @brief Récupère les données de cap courantes.
 *
 * @return CapData
 */
CapData cap_get(void);

#endif /* CAP_H */
