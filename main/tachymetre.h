#ifndef TACHYMETRE_H
#define TACHYMETRE_H

#include <stdint.h>
#include <stdbool.h>
#include "rotation.h"

/**
 * @file tachymetre.h
 * @brief Mesure de la vitesse de rotation du moteur DC en tours/minute.
 *
 * Ce module mesure la vitesse réelle du moteur DC à l'aide d'un capteur
 * qui génère un signal carré proportionnel à la rotation.
 */

/**
 * @brief Initialise le module tachymètre.
 *
 * Configure la broche d'interruption pour compter les impulsions
 * du capteur de vitesse.
 *
 * @param pin Numéro de la broche Arduino (doit supporter les interruptions)
 * @param pulsesPerRevolution Nombre d'impulsions par tour complet
 */
void tachymetre_init(uint8_t pin, uint16_t pulsesPerRevolution);

/**
 * @brief Met à jour le calcul de la vitesse.
 *
 * Cette fonction doit être appelée régulièrement dans la boucle principale
 * pour calculer la vitesse à partir des impulsions comptées.
 *
 * Fréquence d'appel recommandée : toutes les 100ms
 */
void tachymetre_update(void);

/**
 * @brief Récupère la vitesse mesurée en tours/minute.
 *
 * @return Vitesse en RPM (valeur absolue, toujours positive)
 */
int16_t tachymetre_getRPM(void);

/**
 * @brief Récupère la vitesse signée en tours/minute.
 *
 * Le signe indique le sens de rotation :
 * - Valeur positive : rotation avant (CW)
 * - Valeur négative : rotation arrière (CCW)
 * - Zéro : arrêt
 *
 * @param direction Sens de rotation actuel du moteur
 * @return Vitesse signée en RPM
 */
int16_t tachymetre_getSignedRPM(RotationDirection direction);

/**
 * @brief Réinitialise le compteur d'impulsions.
 */
void tachymetre_reset(void);

/**
 * @brief Vérifie si le tachymètre est disponible.
 *
 * @return true si le tachymètre est initialisé et fonctionnel
 */
bool tachymetre_isAvailable(void);

#endif /* TACHYMETRE_H */
