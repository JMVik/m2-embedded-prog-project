#ifndef MODE_MOTEUR_H
#define MODE_MOTEUR_H

#include "motor_type.h"
#include <stdbool.h>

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