#include <Arduino.h>
#include <Wire.h>
#include "rgb_lcd.h"
#include "ihm.h"
#include "motor_controller.h"

static rgb_lcd lcd;

/* ============================================================
 * ÉTAT IHM
 * ============================================================ */
static IhmScreen currentScreen;
static uint8_t menuIndex;
static uint8_t modeIndex;

/* ============================================================
 * MENU PRINCIPAL
 * ============================================================ */
static const char* menuItems[] = {
  "Angles",
  "Rotation",
  "Mode Moteur",
  "Cap"
};

#define MENU_ITEM_COUNT (sizeof(menuItems) / sizeof(menuItems[0]))


/* ============================================================
 * MODES MOTEUR
 * ============================================================ */
static const ControlMode modeList[] = {
  MODE_MANUAL,
  MODE_ACCEL,
  MODE_CAP
};

#define MODE_COUNT (sizeof(modeList) / sizeof(modeList[0]))

/* ============================================================
 * SYMBOLES LCD (NORD)
 * ============================================================ */
static uint8_t nordUp[8] = {
  0b00100,
  0b01110,
  0b10101,
  0b00100,
  0b00100,
  0b00100,
  0b00000,
  0b00000
};

static uint8_t nordRight[8] = {
  0b00100,
  0b00010,
  0b11111,
  0b00010,
  0b00100,
  0b00000,
  0b00000,
  0b00000
};

static uint8_t nordDown[8] = {
  0b00000,
  0b00100,
  0b00100,
  0b00100,
  0b10101,
  0b01110,
  0b00100,
  0b00000
};

static uint8_t nordLeft[8] = {
  0b00100,
  0b01000,
  0b11111,
  0b01000,
  0b00100,
  0b00000,
  0b00000,
  0b00000
};

/* ============================================================
 * UTILS
 * ============================================================ */

static const char* modeToString(ControlMode mode) {
  switch (mode) {
    case MODE_MANUAL: return "MANUAL";
    case MODE_ACCEL:  return "ACCEL";
    case MODE_CAP:    return "CAP";
    default:          return "UNKNOWN";
  }
}

static uint8_t getMenuItemCount(void) {
  return (mode_moteur_get() == MODE_CAP)
           ? MENU_ITEM_COUNT
           : MENU_ITEM_COUNT - 1;
}

static uint8_t getAvailableModeCount(void) {
  uint8_t count = 0;

  for (uint8_t i = 0; i < MODE_COUNT; i++) {
    if (mode_moteur_isAvailable(modeList[i])) {
      count++;
    }
  }

  return count;
}

static const char* rotationDirToString(RotationDirection dir) {
  switch (dir) {
    case ROT_CW:   return "CW";
    case ROT_CCW:  return "CCW";
    case ROT_STOP: return "STOP";
    default:       return "?";
  }
}


/* ============================================================
 * AFFICHAGE
 * ============================================================ */

static void drawHomeScreen(void) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Accueil");

  lcd.setCursor(0, 1);
  lcd.print("Mode: ");
  lcd.print(modeToString(mode_moteur_get()));
}

static void drawMenuScreen(void) {
  uint8_t itemCount = getMenuItemCount();
  menuIndex %= itemCount;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("> ");
  lcd.print(menuItems[menuIndex]);

  if (menuIndex + 1 < itemCount) {
    lcd.setCursor(0, 1);
    lcd.print("  ");
    lcd.print(menuItems[menuIndex + 1]);
  }
}

static void drawAnglesScreen(void) {
  AnglesData a = angles_get();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("R:");
  lcd.print(a.roll);
  lcd.print((char)223);
  lcd.print(" P:");
  lcd.print(a.pitch);
  lcd.print((char)223);

  lcd.setCursor(0, 1);
  lcd.print("N:");
  lcd.print(a.north);
  lcd.print((char)223);
}

static void drawRotationScreen(void) {
  RotationData r = rotation_get();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Vitesse:");

  lcd.setCursor(0, 1);
  lcd.print(r.speed_rpm);
  lcd.print(" tr/min ");
  lcd.print(rotationDirToString(r.direction));
}

static void drawModeMoteurScreen(void) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Choix mode:");

  uint8_t visibleIndex = 0;

  for (uint8_t i = 0; i < MODE_COUNT; i++) {
    if (mode_moteur_isAvailable(modeList[i])) {

      if (visibleIndex == modeIndex) {
        lcd.setCursor(0, 1);
        lcd.print("> ");
        lcd.print(modeToString(modeList[i]));
        return;
      }

      visibleIndex++;
    }
  }
}

static void drawCapScreen(void) {
  CapData c = cap_get();
  int16_t angle = c.north_angle;

  uint8_t symbol;

  if (angle <= 45 || angle > 315) {
      symbol = 0;      // Nord devant
  }
  else if (angle > 45 && angle <= 135) {
      symbol = 1;      // Nord à droite
  }
  else if (angle > 135 && angle <= 225) {
      symbol = 2;      // Nord derrière
  }
  else {
      symbol = 3;      // Nord à gauche
  }

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Nord ");
  lcd.write(symbol);

  lcd.setCursor(0, 1);
  lcd.print("Ecart: ");
  lcd.print(angle);
  lcd.print((char)223);
}


/* ============================================================
 * HANDLERS D'ÉCRANS
 * ============================================================ */

static void handleHome(JoyAction action) {
  switch (action) {
    case JOY_CLICK:
    case JOY_RIGHT:
      currentScreen = SCREEN_MENU;
      menuIndex = 0;
      drawMenuScreen();
      break;

    default:
      break;
  }
}

static void handleMenu(JoyAction action) {
  uint8_t itemCount = getMenuItemCount();

  if (action == JOY_UP) {
    if (menuIndex > 0) {
      menuIndex--;
      drawMenuScreen();
    }
  }
  else if (action == JOY_DOWN) {
    if (menuIndex + 1 < itemCount) {
      menuIndex++;
      drawMenuScreen();
    }
  }
  else if (action == JOY_LEFT) {
    currentScreen = SCREEN_HOME;
    drawHomeScreen();
  }
  else if (action == JOY_CLICK || action == JOY_RIGHT) {

    if (menuIndex == 0) {
      currentScreen = SCREEN_ANGLES;
      drawAnglesScreen();
    }
    else if (menuIndex == 1) {
      currentScreen = SCREEN_ROTATION;
      drawRotationScreen();
    }
    else if (menuIndex == 2) {
      currentScreen = SCREEN_MODE_MOTEUR;
      modeIndex = 0;
      drawModeMoteurScreen();
    }
    else if (menuIndex == 3 && mode_moteur_get() == MODE_CAP) {
      currentScreen = SCREEN_CAP;
      drawCapScreen();
    }
  }
}

static void handleAngles(JoyAction action, Magneto *m, AccelData *accel) {
  angles_set(accel->smoothServoAngle, accel->pitch, Magneto_getHeading(m));
  drawAnglesScreen();

  if (action == JOY_LEFT) {
    currentScreen = SCREEN_MENU;
    drawMenuScreen();
  }
}

static void handleRotation(JoyAction action) {
  int16_t rpm = MotorController_GetMotorRPM();
  rotation_set(
      abs(rpm),
      (rpm >= 0) ? ROT_CCW : ROT_CW
  );

  drawRotationScreen();

  if (action == JOY_LEFT) {
    currentScreen = SCREEN_MENU;
    drawMenuScreen();
  }
}

static void handleCap(JoyAction action, Magneto *m) {
  cap_set(Magneto_getHeading(m));
  drawCapScreen();

  if (action == JOY_LEFT) {
    currentScreen = SCREEN_MENU;
    drawMenuScreen();
  }
}

static void handleModeMoteur(JoyAction action) {
  uint8_t maxModes = getAvailableModeCount();

  if (action == JOY_LEFT) {
    currentScreen = SCREEN_MENU;
    drawMenuScreen();
    return;
  }

  if (action == JOY_UP) {
    if (modeIndex > 0) {
      modeIndex--;
      drawModeMoteurScreen();
    }
  }
  else if (action == JOY_DOWN) {
    if (modeIndex + 1 < maxModes) {
      modeIndex++;
      drawModeMoteurScreen();
    }
  }
  else if (action == JOY_CLICK || action == JOY_RIGHT) {

    uint8_t idx = 0;

    for (uint8_t i = 0; i < MODE_COUNT; i++) {
      if (mode_moteur_isAvailable(modeList[i])) {
        if (idx == modeIndex) {
          mode_moteur_set(modeList[i]);
          break;
        }
        idx++;
      }
    }

    currentScreen = SCREEN_HOME;
    drawHomeScreen();
  }
}


/* ============================================================
 * API PUBLIQUE
 * ============================================================ */

void ihm_init(void) {
  angles_init();
  rotation_init();
  mode_moteur_init();
  cap_init();

  lcd.begin(16, 2);
  lcd.setRGB(255, 255, 255);

  currentScreen = SCREEN_HOME;
  menuIndex = 0;
  modeIndex = 0;

  lcd.createChar(0, nordUp);
  lcd.createChar(1, nordRight);
  lcd.createChar(2, nordDown);
  lcd.createChar(3, nordLeft);

  drawHomeScreen();
}

void ihm_update(JoyAction action, Magneto *m, AccelData *accel) {
  switch (currentScreen) {
    case SCREEN_HOME:
      handleHome(action);
      break;

    case SCREEN_MENU:
      handleMenu(action);
      break;

    case SCREEN_ANGLES:
      handleAngles(action, m, accel);
      break;

    case SCREEN_ROTATION:
      handleRotation(action);
      break;

    case SCREEN_MODE_MOTEUR:
      handleModeMoteur(action);
      break;

    case SCREEN_CAP:
      handleCap(action, m);
      break;

    default:
      break;
  }
}
