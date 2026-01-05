#include "angles.h"

static AnglesData currentAngles;

void angles_init(void) {
  currentAngles.roll  = 0;
  currentAngles.pitch = 0;
  currentAngles.north = 0;
}

AnglesData angles_get(void) {
  return currentAngles;
}

void angles_set(int16_t roll, int16_t pitch, int16_t north) {
  currentAngles.roll  = roll;
  currentAngles.pitch = pitch;
  currentAngles.north = north;
}
