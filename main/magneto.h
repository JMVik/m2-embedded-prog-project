#ifndef MAGNETO_H
#define MAGNETO_H

#include <Arduino.h>

/**
 * @brief Structure de données du magnétomètre
 *
 * Cette structure regroupe :
 *  - les mesures brutes du champ magnétique
 *  - les paramètres de calibration
 *  - le cap magnétique calculé
 */
typedef struct {
    int16_t x;             /**< Composante X du champ magnétique (brut) */
    int16_t y;             /**< Composante Y du champ magnétique (brut) */
    int16_t z;             /**< Composante Z du champ magnétique (brut) */

    int16_t offset_x;      /**< Offset de calibration sur l'axe X */
    int16_t offset_y;      /**< Offset de calibration sur l'axe Y */

    int16_t heading_deg;   /**< Cap magnétique calculé (0 à 359°) */

    /* Variables utilisées uniquement lors de la calibration */
    int16_t min_x;         /**< Valeur minimale mesurée sur X */
    int16_t max_x;         /**< Valeur maximale mesurée sur X */
    int16_t min_y;         /**< Valeur minimale mesurée sur Y */
    int16_t max_y;         /**< Valeur maximale mesurée sur Y */

    bool calibrated;       /**< Indique si la calibration est terminée */
} Magneto;

/**
 * @brief Initialise le magnétomètre BMM150 en mode I²C
 *
 * Cette fonction :
 *  - initialise le bus I²C
 *  - active le capteur
 *  - configure le mode de fonctionnement
 *  - initialise les variables internes
 *
 * @param m pointeur vers la structure Magneto
 */
void Magneto_init(Magneto *m);

/**
 * @brief Lit les données brutes X, Y, Z du magnétomètre
 *
 * Les valeurs lues correspondent aux composantes du champ
 * magnétique local, non corrigées.
 *
 * @param m pointeur vers la structure Magneto
 */
void Magneto_readRaw(Magneto *m);

/**
 * @brief Calcule le cap magnétique (lacet)
 *
 * Cette fonction :
 *  - applique les offsets de calibration (hard-iron)
 *  - calcule l'angle à partir des axes X et Y
 *  - fournit un cap compris entre 0 et 359 degrés
 *
 * @param m pointeur vers la structure Magneto
 */
void Magneto_computeHeading(Magneto *m);

/**
 * @brief Retourne le cap magnétique calculé
 *
 * @param m pointeur vers la structure Magneto
 * @return angle du cap en degrés (0 à 359)
 */
int16_t Magneto_getHeading(const Magneto *m);

/**
 * @brief Démarre une phase de calibration du magnétomètre
 *
 * Initialise les valeurs min/max qui seront utilisées
 * pour calculer les offsets X et Y.
 *
 * @param m pointeur vers la structure Magneto
 */
void Magneto_startCalibration(Magneto *m);

/**
 * @brief Met à jour les valeurs de calibration
 *
 * Cette fonction doit être appelée régulièrement pendant
 * que la maquette est tournée sur 360°.
 *
 * @param m pointeur vers la structure Magneto
 */
void Magneto_updateCalibration(Magneto *m);

/**
 * @brief Termine la calibration du magnétomètre
 *
 * Calcule les offsets X et Y à partir des valeurs min/max
 * mesurées et valide la calibration.
 *
 * @param m pointeur vers la structure Magneto
 */
void Magneto_finishCalibration(Magneto *m);

#endif
