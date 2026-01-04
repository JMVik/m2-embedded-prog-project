#include <Arduino.h>
#include <Wire.h>
#include "rgb_lcd.h"
#include "ihm.h"

static rgb_lcd lcd;

/* ============================================================
 * ÉTAT INTERNE
 * ============================================================ */
static IhmScreen currentScreen = SCREEN_HOME;
static ControlMode currentMode = MODE_MANUAL;
static uint8_t menuIndex = 0;

/* ============================================================
 * MENU PRINCIPAL
 * ============================================================ */
static const char* menuItems[] = {
  "Angles",
  "Moteur",
  "Mode",
  "Cap"
};

#define MENU_ITEM_COUNT      (sizeof(menuItems) / sizeof(menuItems[0]))
#define CONTROL_MODE_COUNT   3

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

/* ============================================================
 * AFFICHAGE
 * ============================================================ */

static void drawHomeScreen(void) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Accueil");

  lcd.setCursor(0, 1);
  lcd.print("Mode: ");
  lcd.print(modeToString(currentMode));
}

static void drawMenuScreen(void) {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("> ");
  lcd.print(menuItems[menuIndex]);

  if (menuIndex + 1 < MENU_ITEM_COUNT) {
    lcd.setCursor(0, 1);
    lcd.print("  ");
    lcd.print(menuItems[menuIndex + 1]);
  }
}

/* ============================================================
 * HANDLERS D'ÉCRANS
 * ============================================================ */

static void handleMenu(JoyAction action) {
  if (action == JOY_UP) {
    menuIndex = (menuIndex + MENU_ITEM_COUNT - 1) % MENU_ITEM_COUNT;
    drawMenuScreen();
  }
  else if (action == JOY_DOWN) {
    menuIndex = (menuIndex + 1) % MENU_ITEM_COUNT;
    drawMenuScreen();
  }
  else if (action == JOY_LEFT) {
    currentScreen = SCREEN_HOME;
    drawHomeScreen();
  }
}

static void handleHome(JoyAction action) {
  switch (action) {

    case JOY_UP:
        currentMode = (ControlMode)((currentMode + 1) % CONTROL_MODE_COUNT);
        drawHomeScreen();
        break;

    case JOY_DOWN:
        currentMode = (ControlMode)((currentMode + CONTROL_MODE_COUNT - 1) % CONTROL_MODE_COUNT);
        drawHomeScreen();
        break;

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


/* --- API publique --- */

void ihm_init(void) {
  lcd.begin(16, 2);
  lcd.setRGB(255, 255, 255);

  currentScreen = SCREEN_HOME;
  currentMode   = MODE_MANUAL;
  menuIndex     = 0;

  drawHomeScreen();
}

void ihm_update(JoyAction action) {
  if (action == JOY_NONE) {
    return;
  }

  switch (currentScreen) {
    case SCREEN_HOME:
      handleHome(action);
      break;

    case SCREEN_MENU:
      handleMenu(action);
      break;

    default:
      break;
  }
}