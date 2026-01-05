#include <Arduino.h>
#include <Wire.h>
#include "rgb_lcd.h"
#include "ihm.h"
#include "angles.h"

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

    case JOY_UP:
    case JOY_DOWN:
    default:
        break;
  }
}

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
  else if (action == JOY_CLICK || action == JOY_RIGHT) {
    if (menuIndex == 0) { // Angles
      currentScreen = SCREEN_ANGLES;
      drawAnglesScreen();
    }
  }
}

static void handleAngles(JoyAction action) {
  if (action == JOY_LEFT) {
    currentScreen = SCREEN_MENU;
    drawMenuScreen();
  }
}


/* ============================================================
 * API PUBLIQUE
 * ============================================================ */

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

    case SCREEN_ANGLES:
      handleAngles(action);
      break;

    default:
      break;
  }
}