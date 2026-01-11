#ifndef MAGNETO_H
#define MAGNETO_H

#include <Arduino.h>

typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t heading_deg;   // Cap corrigé avec offset (0-359)
    int16_t offset_deg;    // Offset pour aligner avec Nord réel
} Magneto;

/**
 * @brief Initialise le magnétomètre BMM150 en mode I2C
 * @param m pointeur vers la structure Magneto
 */
void Magneto_init(Magneto *m);

/**
 * @brief Lit les données brutes X, Y, Z du BMM150
 * @param m pointeur vers la structure Magneto
 */
void Magneto_readRaw(Magneto *m);

/**
 * @brief Calcule le cap (lacet) à partir de X et Y
 *        Applique l'offset pour corriger le Nord réel
 * @param m pointeur vers la structure Magneto
 */
void Magneto_computeHeading(Magneto *m);

/**
 * @brief Retourne le cap en degrés
 * @param m pointeur vers la structure Magneto
 * @return angle du cap (0–359)
 */
int16_t Magneto_getHeading(const Magneto *m);

/**
 * @brief Définit l'offset de calibration pour aligner le Nord
 * @param m pointeur vers la structure Magneto
 * @param offset angle en degrés à appliquer
 */
void Magneto_setOffset(Magneto *m, int16_t offset);

#endif
