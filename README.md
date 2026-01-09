# Projet Prog Embarquée - M2 SIL 2025-2026

## Module : Contrôle Servo-moteur et Moteur DC

### Branche : `controle-moteurs`

---

## Vue d'ensemble

Ce module implémente le contrôle complet d'un servo-moteur et d'un moteur DC pour un système embarqué sur Arduino. Le système supporte trois modes de pilotage :

1. **Mode Manuel** : Contrôle via potentiomètre
2. **Mode Accel** : Contrôle via accéléromètre (roulis et tangage)
3. **Mode Cap** : Contrôle via magnétomètre (suivi du Nord)

---

## Architecture du projet

### Structure des fichiers

```
prog-embarquee/
├── main/
│   ├── main.ino                    # Programme principal
│   ├── servo.h / servo.cpp         # Module servo-moteur
│   ├── moteur_dc.h / moteur_dc.cpp # Module moteur DC
│   ├── potentiometre.h / .cpp      # Module potentiomètre
│   ├── tachymetre.h / .cpp         # Module tachymètre (mesure RPM)
│   ├── controle_moteurs.h / .cpp   # Module de contrôle principal
│   ├── mode_moteur.h / .cpp        # Gestion des modes (de la branche IHM)
│   └── rotation.h / .cpp           # Structure de données rotation
├── CHAINES_ACQUISITION.md          # Documentation des chaînes d'acquisition
├── GUIDE_TEST_ARDUINO.md           # Guide complet de test
└── README.md                       # Ce fichier
```

---

## Modules développés

### 1. Servo-moteur (`servo.h/cpp`)

**Fonctionnalités :**
- Contrôle d'un servo-moteur standard (0-180°)
- **Limitation de vitesse angulaire à 20°/s** (conforme cahier des charges)
- Mouvement progressif et fluide
- API simple et modulaire

**Fonctions principales :**
```cpp
void servo_init(uint8_t pin);
void servo_setAngle(int16_t angle_deg);
void servo_update(void);  // À appeler dans loop()
int16_t servo_getAngle(void);
```

**Spécifications :**
- Plage : 0° à 180°
- Vitesse max : 20°/s
- Fréquence d'update : 20Hz (toutes les 50ms)
- Position par défaut : 90° (centre)

---

### 2. Moteur DC (`moteur_dc.h/cpp`)

**Fonctionnalités :**
- Contrôle bidirectionnel via pont en H (L298N)
- Vitesse variable par PWM (0-255)
- Support des rotations CW (horaire) et CCW (anti-horaire)
- Conversion automatique angle → vitesse

**Fonctions principales :**
```cpp
void moteur_dc_init(const MoteurDCConfig* config);
void moteur_dc_setSpeed(int16_t speed_percent);  // -100 à +100
void moteur_dc_stop(void);
int16_t moteur_dc_angleToSpeed(int16_t angle_deg);
```

**Spécifications :**
- Vitesse : -100% (arrière) à +100% (avant)
- Conversion linéaire : angle/90 × 100 = vitesse%
- Arrêt complet à 0°

---

### 3. Potentiomètre (`potentiometre.h/cpp`)

**Fonctionnalités :**
- Lecture ADC 10 bits (0-1023)
- Conversion ADC → angle servo (0-180°)
- Conversion ADC → vitesse moteur (-100% à +100%)
- Zone morte centrale pour le moteur (±2%)

**Fonctions principales :**
```cpp
void potentiometre_init(uint8_t pin);
int16_t potentiometre_toServoAngle(void);
int16_t potentiometre_toMotorSpeed(void);
```

**Spécifications :**
- Résolution : 10 bits (1024 valeurs)
- Zone morte moteur : ±20 ADC autour du centre

---

### 4. Tachymètre (`tachymetre.h/cpp`)

**Fonctionnalités :**
- Mesure de vitesse en tours/minute (RPM)
- Comptage d'impulsions par interruption
- Support des capteurs optiques/encodeurs
- Affichage avec signe (+/-)

**Fonctions principales :**
```cpp
void tachymetre_init(uint8_t pin, uint16_t pulsesPerRevolution);
void tachymetre_update(void);
int16_t tachymetre_getRPM(void);
int16_t tachymetre_getSignedRPM(RotationDirection direction);
```

**Spécifications :**
- Période de mesure : 100ms
- Utilise les interruptions externes (Pin 2)
- Formule : `RPM = (impulsions × 60000) / (impulsions_par_tour × temps_ms)`

---

### 5. Contrôle principal (`controle_moteurs.h/cpp`)

**Fonctionnalités :**
- Coordination de tous les modules
- Gestion des 3 modes de pilotage
- Transitions fluides entre modes
- Fonction d'arrêt d'urgence

**Fonctions principales :**
```cpp
void controle_init(const ControleConfig* config);
void controle_update(ControlMode mode, int16_t rollAngle,
                     int16_t pitchAngle, int16_t headingAngle);
RotationData controle_getRotationData(void);
void controle_emergencyStop(void);
```

---

## Modes de fonctionnement

### Mode 1 : MODE_MANUAL (Potentiomètre)

**Servo-moteur :**
- Contrôlé par le potentiomètre
- 1 tour = 180° de débattement
- Limitation 20°/s active

**Moteur DC :**
- Arrêté dans cette implémentation
- (Le cahier des charges spécifie : soit servo, soit moteur, jamais simultanément)

**Utilisation :**
- Tourner le potentiomètre
- Observer le servo suivre la position

---

### Mode 2 : MODE_ACCEL (Accéléromètre)

**Servo-moteur :**
- Contrôlé par l'angle de **roulis** (inclinaison gauche/droite)
- Roulis -90° → Servo 0°
- Roulis 0° → Servo 90°
- Roulis +90° → Servo 180°

**Moteur DC :**
- Contrôlé par l'angle de **tangage** (inclinaison avant/arrière)
- Tangage 0° → Moteur arrêté
- Tangage +90° → Moteur 100% avant
- Tangage -90° → Moteur 100% arrière

**Utilisation :**
- Incliner la maquette en roulis pour orienter le servo
- Incliner en tangage pour faire tourner le moteur

**Précision cible :** ±3-4°

---

### Mode 3 : MODE_CAP (Magnétomètre)

**Servo-moteur :**
- Orienté toujours vers le **Nord magnétique**
- Suivi instantané (pas de limitation de vitesse en mode Cap selon CDC)
- Compensation automatique de la rotation de la maquette

**Moteur DC :**
- Arrêté

**Utilisation :**
- Faire pivoter la maquette à 360°
- Observer le servo pointer toujours vers le Nord

**Précision cible :** ±1-2°

---

## Configuration matérielle

### Broches Arduino Uno

| Composant | Broche | Type | Description |
|-----------|--------|------|-------------|
| Servo-moteur | 9 | PWM | Signal de commande |
| Moteur IN1 | 7 | Digital | Sens rotation (Pont H) |
| Moteur IN2 | 8 | Digital | Sens rotation (Pont H) |
| Moteur PWM | 6 | PWM | Vitesse moteur (Pont H) |
| Potentiomètre | A0 | Analog | Lecture position |
| Tachymètre | 2 | Digital/INT | Comptage impulsions |

### Alimentation

- **Arduino** : USB (5V) ou Vin (7-12V)
- **Servo** : 5V (via Arduino ou externe)
- **Moteur DC** : 9V (pile carrée via pont en H L298N)

---

## Compilation et test

### Étape 1 : Cloner le dépôt

```bash
git clone https://git.unistra.fr/horlacher/prog-embarquee.git
cd prog-embarquee
git checkout controle-moteurs
```

### Étape 2 : Ouvrir dans Arduino IDE

1. Ouvrir `main/main.ino`
2. Sélectionner la carte : **Arduino Uno**
3. Sélectionner le port COM approprié

### Étape 3 : Compiler et téléverser

1. Cliquer sur ✓ (Vérifier)
2. Cliquer sur → (Téléverser)
3. Ouvrir le moniteur série (9600 bauds)

### Étape 4 : Tests

Consulter le guide complet : **[GUIDE_TEST_ARDUINO.md](GUIDE_TEST_ARDUINO.md)**

---

## Contraintes respectées

### Contraintes du cahier des charges

- ✅ **Pas de variables globales** : Utilisation de structures statiques internes
- ✅ **Éviter les flottants** : Arithmétique entière uniquement
- ✅ **Code modulaire** : Fichiers séparés pour chaque fonction
- ✅ **Code documenté** : Chaque fonction expliquée (objectif, paramètres, retour)
- ✅ **Fonctions succinctes** : Principe de responsabilité unique
- ✅ **Limitation vitesse servo** : 20°/s max implémentée
- ✅ **Précision angles** : Architecture permettant 3-4° (Accel) et 1-2° (Cap)
- ✅ **Mesure RPM** : Affichage avec signe +/-

### Contraintes de développement

- ✅ **Git** : Branche dédiée `controle-moteurs`
- ✅ **Modularité** : Chaque module est autonome
- ✅ **Documentation** : Chaînes d'acquisition documentées
- ✅ **Tests** : Guide de test complet fourni

---

## Chaînes d'acquisition

Les chaînes d'acquisition complètes avec fonctions de transfert sont documentées dans :

**[CHAINES_ACQUISITION.md](CHAINES_ACQUISITION.md)**

Ce document contient :
- Schémas blocs détaillés
- Fonctions de transfert des capteurs
- Fonctions inverses réalisées par le µC
- Calculs de précision
- Sources d'erreur

---

## Intégration avec les autres modules

### Modules requis (autres étudiants)

1. **IHM** (branche `ihm`) :
   - `ihm.h/cpp` : Affichage LCD
   - `joystick.h/cpp` : Navigation menus
   - `mode_moteur.h/cpp` : Sélection mode

2. **Angles** (à développer) :
   - `angles.h/cpp` : Lecture accéléromètre
   - Fonction : `angles_getRoll()`, `angles_getPitch()`

3. **Cap** (branche `Magnétomètre`) :
   - `cap.h/cpp` : Lecture magnétomètre
   - Fonction : `cap_getHeading()`

### Points d'intégration

Dans `main.ino`, remplacer les valeurs simulées par les vraies :

```cpp
// AVANT (simulation)
int16_t simulatedRoll = 0;
int16_t simulatedPitch = 0;
int16_t simulatedHeading = 0;

// APRÈS (avec les modules réels)
#include "angles.h"
#include "cap.h"

int16_t rollAngle = angles_getRoll();
int16_t pitchAngle = angles_getPitch();
int16_t headingAngle = cap_getHeading();

controle_update(mode, rollAngle, pitchAngle, headingAngle);
```

---

## Tests et validation

### Tests unitaires

Chaque module a été conçu pour être testable indépendamment :
- `test_servo.ino` : Test du servo avec limitation vitesse
- `test_moteur_dc.ino` : Test bidirectionnel du moteur
- `test_potentiometre.ino` : Test conversion ADC
- `test_tachymetre.ino` : Test mesure RPM

### Tests d'intégration

- Mode Manuel : Potentiomètre → Servo
- Mode Accel : Accéléromètre → Servo + Moteur
- Mode Cap : Magnétomètre → Servo
- Affichage RPM sur LCD

Voir **[GUIDE_TEST_ARDUINO.md](GUIDE_TEST_ARDUINO.md)** pour les procédures détaillées.

---

## Améliorations futures possibles

- [ ] Ajout d'un mode **potentiomètre pour moteur DC** (avec sélecteur servo/moteur)
- [ ] Implémentation d'un **filtre passe-bas** pour les angles (réduction du bruit)
- [ ] Ajout d'un **PID pour le suivi de cap** (mode Cap plus précis)
- [ ] Ajout d'un **calibrage automatique** du potentiomètre
- [ ] Support de **plusieurs types de servos** (rotation continue, 270°)
- [ ] Ajout de **limites logicielles configurables** pour le servo

---

## Dépannage rapide

| Problème | Solution |
|----------|----------|
| Servo vibre | Alimenter depuis une source externe 5V/1A |
| Moteur ne tourne pas | Vérifier pile 9V (>7V), connexions L298N |
| RPM = 0 | Ajuster distance capteur/disque (3-5mm) |
| Compilation échoue | Installer bibliothèque Servo.h |
| Arduino se réinitialise | Alimenter moteurs séparément |

Plus de détails : **[GUIDE_TEST_ARDUINO.md - Section 6](GUIDE_TEST_ARDUINO.md#6-diagnostic-et-dépannage)**

---

## Ressources

### Documentation

- [Cahier des charges complet](Projets%20M2-SIL-2025-26.pdf)
- [Chaînes d'acquisition](CHAINES_ACQUISITION.md)
- [Guide de test Arduino](GUIDE_TEST_ARDUINO.md)

### Bibliothèques Arduino utilisées

- [Servo.h](https://www.arduino.cc/reference/en/libraries/servo/) (intégrée)

### Datasheets utiles

- Arduino Uno : https://docs.arduino.cc/hardware/uno-rev3
- L298N Motor Driver : https://www.st.com/resource/en/datasheet/l298.pdf
- Servo SG90 : https://www.towerpro.com.tw/product/sg90-7/

---

## Auteur

**Module :** Contrôle servo-moteur et moteur DC
**Branche Git :** `controle-moteurs`
**Année :** 2025-2026
**Formation :** M2 SIL - Programmation Embarquée

---

## Licence

Ce projet est réalisé dans le cadre du Master 2 SIL à l'Université de Strasbourg.
Usage académique uniquement.
