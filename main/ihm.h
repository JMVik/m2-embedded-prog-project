#ifndef IHM_H
#define IHM_H

#include <stdint.h>
#include "joystick.h"
#include "angles.h"
#include "rotation.h"
#include "mode_moteur.h"
#include "cap.h"
#include "magneto.h"
#include "accelerometer.h"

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
  SCREEN_ANGLES,    /**< Ecran des angles */
  SCREEN_ROTATION,  /**< Ecran de la rotation du moteur */
  SCREEN_MODE_MOTEUR, /**< Ecran du mode moteur */
  SCREEN_CAP        /**< Ecran du cap */
} IhmScreen;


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
 * @param m Pointeur vers la structure Magneto pour les données de cap
 */
void ihm_update(JoyAction action, Magneto *m, AccelData *accel);

#endif /* IHM_H */