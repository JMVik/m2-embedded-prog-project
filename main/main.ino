#include "joystick.h"
#include "ihm.h"
#include "angles.h"

void setup() {
  joystick_init();
  ihm_init();
  angles_init();
}

void loop() {
  JoyAction action = joystick_read();

  if (action != JOY_NONE) {
    ihm_update(action);
    delay(200);
  }
}
