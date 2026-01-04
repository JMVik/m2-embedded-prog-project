#include <Arduino.h>
#include "joystick.h"

// Broches
#define JOY_X   A0
#define JOY_Y   A1
#define JOY_SW  3

// Zone morte (à ajuster si besoin)
#define DEADZONE_LOW   400
#define DEADZONE_HIGH  600

void joystick_init(void) {
  pinMode(JOY_SW, INPUT_PULLUP);
}

JoyAction joystick_read(void) {
  int x = analogRead(JOY_X);
  int y = analogRead(JOY_Y);

  // Bouton (prioritaire)
  if (digitalRead(JOY_SW) == LOW) {
    return JOY_CLICK;
  }

  // Axe X
  if (x < DEADZONE_LOW) {
    return JOY_LEFT;
  }
  if (x > DEADZONE_HIGH) {
    return JOY_RIGHT;
  }

  // Axe Y (attention au sens physique)
  if (y < DEADZONE_LOW) {
    return JOY_UP;
  }
  if (y > DEADZONE_HIGH) {
    return JOY_DOWN;
  }

  return JOY_NONE;
}
