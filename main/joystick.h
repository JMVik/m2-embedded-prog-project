#ifndef JOYSTICK_H
#define JOYSTICK_H

/**
 * @file joystick.h
 * @brief Gestion du joystick analogique (2 axes + bouton poussoir).
 *
 * Ce module fournit une abstraction logicielle du joystick.
 * Il permet de convertir les signaux analogiques des axes X et Y,
 * ainsi que l'état du bouton poussoir, en actions logiques exploitables
 * par l'IHM (navigation de menus, validation, etc.).
 *
 * Le module est totalement indépendant de l'affichage et de la logique
 * applicative. Il peut être utilisé seul ou intégré dans une machine à états.
 */
 

/**
 * @enum JoyAction
 * @brief Actions possibles générées par le joystick.
 *
 * Cette énumération représente les événements discrets pouvant être
 * détectés à partir du joystick :
 * - déplacements directionnels
 * - appui sur le bouton
 * - absence d'action
 */
typedef enum {
  JOY_NONE = 0,  /**< Aucune action détectée */
  JOY_UP,        /**< Déplacement vers le haut */
  JOY_DOWN,      /**< Déplacement vers le bas */
  JOY_LEFT,      /**< Déplacement vers la gauche */
  JOY_RIGHT,     /**< Déplacement vers la droite */
  JOY_CLICK      /**< Appui sur le bouton du joystick */
} JoyAction;


/**
 * @brief Initialise le module joystick.
 *
 * Cette fonction configure les broches nécessaires au fonctionnement
 * du joystick (axes analogiques et bouton poussoir).
 * Elle doit impérativement être appelée une fois dans la fonction setup().
 *
 * @return void
 */
void joystick_init(void);


/**
 * @brief Lit l'état courant du joystick.
 *
 * Cette fonction analyse :
 * - la position des axes analogiques X et Y,
 * - l'état du bouton poussoir,
 * puis retourne une action logique unique correspondant à l'événement détecté.
 *
 * Une seule action est retournée à chaque appel.
 * En l'absence d'action significative, la valeur JOY_NONE est retournée.
 *
 * @return JoyAction Action détectée sur le joystick
 */
JoyAction joystick_read(void);

#endif /* JOYSTICK_H */
