#ifndef MODE_MOTEUR_H
#define MODE_MOTEUR_H

#include "ihm.h"
#include <stdbool.h>

/**
 * @enum ControlMode
 * @brief Modes de pilotage du système.
 */
typedef enum {
  MODE_MANUAL = 0,
  MODE_ACCEL,
  MODE_CAP
} ControlMode;


/**
 * @brief Initialise le mode de contrôle
 */
void mode_moteur_init(void);

/**
 * @brief Définit le mode courant si disponible
 * @return true si accepté, false sinon
 */
bool mode_moteur_set(ControlMode mode);

/**
 * @brief Récupère le mode courant
 */
ControlMode mode_moteur_get(void);

/**
 * @brief Indique si un mode est disponible
 */
bool mode_moteur_isAvailable(ControlMode mode);

#endif