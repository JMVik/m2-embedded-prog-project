#include "magneto.h"

Magneto mag;

void setup() {
    Serial.begin(9600);
    Magneto_init(&mag);

    // CALIBRATION : mesure l'offset initial (tourner la maquette vers Nord réel lors du téléversement)
    Magneto_readRaw(&mag);
    Magneto_computeHeading(&mag);
    int16_t current = Magneto_getHeading(&mag);
    Magneto_setOffset(&mag, 360 - current); // ajustement automatique
}

void loop() {
    Magneto_readRaw(&mag);
    Magneto_computeHeading(&mag);

    Serial.print("Cap (deg) : ");
    Serial.println(Magneto_getHeading(&mag));

    delay(500);
}
