#ifndef IHM_H
#define IHM_H

#include "joystick.h"
#include <stdint.h>

/**
 * @file ihm.h
 * @brief Gestion de l'Interface Homme-Machine (IHM).
 *
 * Ce module gère les écrans de l'IHM, la navigation utilisateur
 * et l'affichage sur l'écran LCD.
 */

/**
/**
 * @enum IhmScreen
 * @brief Écrans disponibles de l'IHM.
 */
typedef enum {
  SCREEN_HOME = 0, /**< Écran d'accueil */
  SCREEN_MENU,      /**< Ecran des choix */
  SCREEN_ANGLES    /**< Ecran des angles */
} IhmScreen;


/**
 * @enum ControlMode
 * @brief Modes de pilotage du système.
 */
typedef enum {
  MODE_MANUAL = 0, /**< Pilotage par potentiomètre */
  MODE_ACCEL,      /**< Pilotage par accéléromètre */
  MODE_CAP         /**< Pilotage par magnétomètre */
} ControlMode;


/**
 * @brief Initialise l'IHM.
 *
 * Initialise l'écran LCD et affiche l'écran d'accueil.
 */
void ihm_init(void);


/**
 * @brief Met à jour l'IHM en fonction de l'action utilisateur.
 *
 * @param action Action détectée sur le joystick
 */
void ihm_update(JoyAction action);

#endif /* IHM_H */