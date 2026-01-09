# Guide de test sur Arduino - Module Contrôle Moteurs

## Table des matières
1. [Matériel nécessaire](#1-matériel-nécessaire)
2. [Schémas de branchement](#2-schémas-de-branchement)
3. [Installation et compilation](#3-installation-et-compilation)
4. [Tests unitaires par module](#4-tests-unitaires-par-module)
5. [Tests d'intégration](#5-tests-dintégration)
6. [Diagnostic et dépannage](#6-diagnostic-et-dépannage)

---

## 1. Matériel nécessaire

### 1.1 Composants principaux
- [ ] **Arduino Uno/Mega** (du kit Starter Kit)
- [ ] **Servo-moteur** (du kit, type SG90 ou similaire)
- [ ] **Moteur DC** avec réducteur
- [ ] **Pont en H L298N** ou driver moteur équivalent
- [ ] **Potentiomètre 10kΩ** (du kit)
- [ ] **Capteur de vitesse optique** (ou encoder)
- [ ] **Pile 9V** (à fournir par l'étudiant)

### 1.2 Capteurs (fournis par les autres étudiants)
- [ ] Accéléromètre 3 axes (analogique ou numérique)
- [ ] Magnétomètre 3 axes
- [ ] Écran LCD (pour IHM)
- [ ] Joystick avec boutons poussoirs

### 1.3 Câblage et accessoires
- [ ] Breadboard (platine de laboratoire)
- [ ] Câbles Dupont (mâle-mâle, mâle-femelle)
- [ ] Pile 9V avec connecteur
- [ ] Câble USB pour Arduino

---

## 2. Schémas de branchement

### 2.1 Servo-moteur

```
Arduino          Servo-moteur SG90
────────────────────────────────
Pin 9 ──────────► Signal (Orange/Jaune)
5V ─────────────► VCC (Rouge)
GND ────────────► GND (Marron/Noir)
```

**⚠️ Important :**
- Le servo consomme jusqu'à 500mA sous charge
- Si le servo vibre ou se comporte mal, alimenter le VCC depuis une source externe 5V
- Ne jamais dépasser 6V sur le servo

### 2.2 Moteur DC avec pont en H L298N

```
Arduino          L298N            Moteur DC          Alimentation
─────────────────────────────────────────────────────────────────
Pin 7 ──────────► IN1
Pin 8 ──────────► IN2
Pin 6 (PWM) ────► ENA (Enable A)
                                                    9V Pile (+) ──► +12V
                                                    Pile (-) ────► GND
5V ─────────────► +5V (si jumper retiré)
GND ────────────► GND ─────────► GND
                  OUT1 ─────────► Moteur (+)
                  OUT2 ─────────► Moteur (-)
```

**Configuration du L298N :**
1. **Retirer le jumper 5V** si vous alimentez l'Arduino séparément
2. **Garder le jumper ENA** en place pour utiliser le PWM
3. Connecter la pile 9V sur les bornes +12V et GND du L298N

**⚠️ Important :**
- Ne jamais connecter/déconnecter le moteur quand le circuit est sous tension
- Vérifier la polarité de la pile 9V
- Le moteur peut consommer plusieurs ampères : utiliser des câbles de section suffisante

### 2.3 Potentiomètre

```
Arduino          Potentiomètre 10kΩ
────────────────────────────────────
5V ─────────────► Borne 1 (extrémité)
A0 ─────────────► Borne 2 (curseur central)
GND ────────────► Borne 3 (autre extrémité)
```

### 2.4 Capteur de vitesse (tachymètre)

```
Arduino          Capteur optique
───────────────────────────────────
Pin 2 ──────────► Signal OUT
5V ─────────────► VCC
GND ────────────► GND
```

**Types de capteurs compatibles :**
- Module FC-03 (capteur infrarouge vitesse)
- Encoder optique incrémental
- Capteur Hall effect avec aimant

**⚠️ Important :**
- Le Pin 2 de l'Arduino Uno supporte les interruptions externes
- Fixer solidement le disque codeur sur l'arbre moteur
- Ajuster la distance capteur/disque (typiquement 3-5mm)

### 2.5 Schéma complet de branchement

```
                         ┌─────────────────┐
                         │   Arduino Uno   │
                         │                 │
    Servo Signal ────────┤ Pin 9           │
    Pot Curseur ─────────┤ A0              │
    Tachy Signal ────────┤ Pin 2    Pin 7  ├──────► L298N IN1
                         │          Pin 8  ├──────► L298N IN2
                         │          Pin 6  ├──────► L298N ENA
                         │                 │
                         │  5V       GND   │
                         └───┬────────┬────┘
                             │        │
          ┌──────────────────┴────┬───┴──────────────┬────────────┐
          │                       │                  │            │
       Servo VCC              Pot VCC            L298N 5V     Tachy VCC
       Servo GND              Pot GND            L298N GND    Tachy GND

                                    Pile 9V
                                    ┌─┬─┐
                                    │+│-│
                                    └─┴─┘
                                     │ │
                                     │ └──► L298N GND
                                     └────► L298N +12V

                                    L298N OUT1/OUT2
                                          │   │
                                        Moteur DC
```

---

## 3. Installation et compilation

### 3.1 Prérequis logiciels

1. **Installer Arduino IDE** (version 1.8.x ou 2.x)
   - Télécharger depuis : https://www.arduino.cc/en/software

2. **Bibliothèques requises** (via Gestionnaire de bibliothèques) :
   - `Servo.h` (intégrée par défaut)

### 3.2 Configuration du projet

1. **Cloner le dépôt Git :**
   ```bash
   git clone https://git.unistra.fr/horlacher/prog-embarquee.git
   cd prog-embarquee
   git checkout controle-moteurs
   ```

2. **Ouvrir le projet :**
   - Ouvrir Arduino IDE
   - Fichier → Ouvrir → `prog-embarquee/main/main.ino`

3. **Configuration Arduino IDE :**
   - Outil → Type de carte → Arduino Uno (ou votre modèle)
   - Outil → Port → Sélectionner le port COM de votre Arduino
   - Outil → Programmateur → AVRISP mkII

### 3.3 Compilation et téléversement

1. **Vérifier la compilation :**
   - Cliquer sur ✓ (Vérifier)
   - Corriger les éventuelles erreurs

2. **Téléverser le programme :**
   - Cliquer sur → (Téléverser)
   - Attendre le message "Téléversement terminé"

3. **Ouvrir le moniteur série :**
   - Outil → Moniteur série (Ctrl+Maj+M)
   - Régler la vitesse : 9600 bauds
   - Vous devriez voir : `=== Demarrage du systeme ===`

---

## 4. Tests unitaires par module

### 4.1 Test du servo-moteur

**Objectif :** Vérifier le fonctionnement du servo et la limitation de vitesse.

**Procédure :**
1. Brancher uniquement le servo (voir schéma 2.1)
2. Créer un fichier de test `test_servo.ino` :
   ```cpp
   #include "servo.h"

   void setup() {
     Serial.begin(9600);
     servo_init(9);  // Pin 9
     Serial.println("Test servo - Deplace de 0 a 180 deg");
   }

   void loop() {
     // Test 1 : Position 0°
     Serial.println("Position 0 deg");
     servo_setAngle(0);
     for(int i=0; i<100; i++) {
       servo_update();
       delay(50);
     }

     // Test 2 : Position 180°
     Serial.println("Position 180 deg");
     servo_setAngle(180);
     for(int i=0; i<100; i++) {
       servo_update();
       delay(50);
     }

     // Test 3 : Position centrale
     Serial.println("Position 90 deg (centre)");
     servo_setAngle(90);
     for(int i=0; i<100; i++) {
       servo_update();
       delay(50);
     }

     delay(2000);
   }
   ```

3. Téléverser et observer

**Résultats attendus :**
- ✅ Le servo se déplace de 0° à 180° en environ 9 secondes (20°/s max)
- ✅ Le mouvement est fluide et progressif
- ✅ Pas de vibrations ni de bruits anormaux

**⚠️ Si problème :**
- Servo vibre → Vérifier l'alimentation, ajouter un condensateur 100µF
- Servo ne bouge pas → Vérifier les connexions et la broche
- Mouvement saccadé → Augmenter la fréquence d'appel de `servo_update()`

### 4.2 Test du moteur DC

**Objectif :** Vérifier le contrôle bidirectionnel du moteur.

**Procédure :**
1. Brancher le moteur DC avec le L298N (voir schéma 2.2)
2. **⚠️ Vérifier la pile 9V** avant de mettre sous tension
3. Créer un fichier de test `test_moteur_dc.ino` :
   ```cpp
   #include "moteur_dc.h"

   void setup() {
     Serial.begin(9600);

     MoteurDCConfig config;
     config.pinIN1 = 7;
     config.pinIN2 = 8;
     config.pinPWM = 6;
     moteur_dc_init(&config);

     Serial.println("Test moteur DC");
   }

   void loop() {
     // Test 1 : Rotation avant progressive
     Serial.println("Rotation avant (0 -> 100%)");
     for(int speed = 0; speed <= 100; speed += 10) {
       moteur_dc_setSpeed(speed);
       Serial.print("Vitesse: "); Serial.println(speed);
       delay(500);
     }
     delay(1000);

     // Test 2 : Arrêt
     Serial.println("Arret");
     moteur_dc_stop();
     delay(2000);

     // Test 3 : Rotation arrière progressive
     Serial.println("Rotation arriere (0 -> -100%)");
     for(int speed = 0; speed >= -100; speed -= 10) {
       moteur_dc_setSpeed(speed);
       Serial.print("Vitesse: "); Serial.println(speed);
       delay(500);
     }
     delay(1000);

     // Arrêt final
     moteur_dc_stop();
     delay(3000);
   }
   ```

4. Téléverser et observer

**Résultats attendus :**
- ✅ Le moteur tourne dans le sens horaire (CW) de 0 à 100%
- ✅ Le moteur s'arrête complètement à 0%
- ✅ Le moteur tourne dans le sens anti-horaire (CCW) de 0 à -100%
- ✅ La vitesse est proportionnelle au pourcentage

**⚠️ Si problème :**
- Moteur ne tourne pas → Vérifier pile 9V, connexions L298N
- Moteur tourne toujours dans le même sens → Inverser IN1/IN2
- Vitesse irrégulière → Vérifier le PWM (pin 6), ajuster la pile

### 4.3 Test du potentiomètre

**Objectif :** Vérifier la lecture et conversion du potentiomètre.

**Procédure :**
1. Brancher le potentiomètre (voir schéma 2.3)
2. Créer un fichier de test `test_potentiometre.ino` :
   ```cpp
   #include "potentiometre.h"

   void setup() {
     Serial.begin(9600);
     potentiometre_init(A0);
     Serial.println("Test potentiometre");
     Serial.println("Tournez le potentiometre lentement...");
   }

   void loop() {
     uint16_t raw = potentiometre_readRaw();
     int16_t servoAngle = potentiometre_toServoAngle();
     int16_t motorSpeed = potentiometre_toMotorSpeed();

     Serial.print("ADC: "); Serial.print(raw);
     Serial.print(" | Servo: "); Serial.print(servoAngle);
     Serial.print(" deg | Moteur: "); Serial.print(motorSpeed);
     Serial.println(" %");

     delay(200);
   }
   ```

3. Téléverser et tourner le potentiomètre

**Résultats attendus :**
- ✅ ADC varie de 0 à 1023 en tournant le potentiomètre
- ✅ Angle servo varie de 0° à 180°
- ✅ Vitesse moteur varie de -100% (position basse) à +100% (position haute)
- ✅ Zone morte autour du centre (vitesse = 0% pour ADC ≈ 490-530)

### 4.4 Test du tachymètre

**Objectif :** Vérifier la mesure de vitesse en RPM.

**Procédure :**
1. Brancher le capteur de vitesse (voir schéma 2.4)
2. Installer le disque codeur sur l'arbre moteur
3. Créer un fichier de test `test_tachymetre.ino` :
   ```cpp
   #include "tachymetre.h"
   #include "moteur_dc.h"

   void setup() {
     Serial.begin(9600);

     // Initialiser le tachymètre (20 impulsions par tour)
     tachymetre_init(2, 20);

     // Initialiser le moteur
     MoteurDCConfig config;
     config.pinIN1 = 7;
     config.pinIN2 = 8;
     config.pinPWM = 6;
     moteur_dc_init(&config);

     Serial.println("Test tachymetre");
   }

   void loop() {
     // Faire tourner le moteur à 50%
     moteur_dc_setSpeed(50);

     // Mettre à jour la mesure RPM
     tachymetre_update();

     // Lire et afficher les RPM
     int16_t rpm = tachymetre_getRPM();
     int16_t signedRPM = tachymetre_getSignedRPM(ROT_CW);

     Serial.print("RPM: "); Serial.print(rpm);
     Serial.print(" | RPM signe: "); Serial.println(signedRPM);

     delay(100);
   }
   ```

4. Téléverser et observer

**Résultats attendus :**
- ✅ Le RPM augmente avec la vitesse du moteur
- ✅ Le RPM signé est positif en rotation CW
- ✅ Valeurs stables (faibles variations)

**⚠️ Si problème :**
- RPM = 0 → Vérifier capteur, disque codeur, alignement
- RPM instable → Ajuster distance capteur/disque, ajouter un condensateur de filtrage
- RPM incorrect → Vérifier le paramètre `pulsesPerRevolution`

---

## 5. Tests d'intégration

### 5.1 Test Mode Manuel (Potentiomètre → Servo)

**Procédure :**
1. Brancher : Servo + Potentiomètre
2. Téléverser le programme principal `main.ino`
3. S'assurer que le mode est `MODE_MANUAL`

**Test :**
- Tourner le potentiomètre de gauche à droite
- Observer le servo suivre la position

**Résultats attendus :**
- ✅ Le servo suit le potentiomètre avec un délai (limitation 20°/s)
- ✅ Mouvement fluide et progressif

### 5.2 Test Mode Accel (Accéléromètre → Servo + Moteur)

**Prérequis :** Module accéléromètre développé par un autre étudiant

**Procédure :**
1. Brancher : Servo + Moteur DC + Accéléromètre
2. Modifier `main.ino` pour utiliser les données réelles de l'accéléromètre
3. Sélectionner `MODE_ACCEL` via l'IHM

**Test :**
- Incliner la maquette selon l'axe de roulis (gauche/droite)
- Observer le servo s'orienter proportionnellement
- Incliner selon l'axe de tangage (avant/arrière)
- Observer le moteur tourner proportionnellement

**Résultats attendus :**
- ✅ Maquette à plat : servo à 90°, moteur arrêté
- ✅ Inclinaison gauche : servo vers 0°
- ✅ Inclinaison droite : servo vers 180°
- ✅ Inclinaison avant : moteur tourne en avant
- ✅ Inclinaison arrière : moteur tourne en arrière

### 5.3 Test Mode Cap (Magnétomètre → Servo)

**Prérequis :** Module magnétomètre développé par un autre étudiant

**Procédure :**
1. Brancher : Servo + Magnétomètre
2. Sélectionner `MODE_CAP` via l'IHM
3. Calibrer le magnétomètre si nécessaire

**Test :**
- Faire pivoter la maquette à 360°
- Observer le servo pointer toujours vers le Nord

**Résultats attendus :**
- ✅ Le servo compense la rotation de la maquette
- ✅ Le servo pointe approximativement vers le Nord magnétique
- ✅ Précision de ±1-2°

### 5.4 Test Affichage RPM

**Procédure :**
1. Brancher : Moteur DC + Tachymètre + IHM LCD
2. Mode `MODE_ACCEL`

**Test :**
- Incliner la maquette en tangage
- Observer l'affichage LCD des RPM

**Résultats attendus :**
- ✅ RPM affiché est proportionnel à l'inclinaison
- ✅ Signe + ou - selon le sens de rotation
- ✅ Valeur cohérente avec la vitesse réelle

---

## 6. Diagnostic et dépannage

### 6.1 Problèmes courants

| Symptôme | Cause probable | Solution |
|----------|----------------|----------|
| Servo vibre | Alimentation insuffisante | Alimenter le servo depuis une source externe 5V/1A |
| Servo ne bouge pas | Mauvaise connexion | Vérifier câblage, tester avec un sketch simple Servo |
| Moteur ne tourne pas | Pile 9V déchargée | Remplacer la pile, vérifier avec un multimètre (>7V) |
| Moteur tourne dans un seul sens | Erreur IN1/IN2 | Inverser les connexions IN1 et IN2 |
| RPM = 0 | Capteur mal positionné | Ajuster distance capteur/disque (3-5mm) |
| RPM instable | Interférences électriques | Ajouter condensateur 100nF sur le signal, torsader les fils |
| Arduino se réinitialise | Court-circuit ou surconsommation | Vérifier tous les branchements, alimenter moteurs séparément |
| Compilation échoue | Bibliothèques manquantes | Installer Servo.h via le gestionnaire de bibliothèques |

### 6.2 Vérifications de sécurité

**Avant chaque test :**
- [ ] Vérifier la polarité de la pile 9V
- [ ] Vérifier que les alimentations ne sont pas inversées (5V ≠ GND)
- [ ] Vérifier qu'aucun fil ne touche les pistes adjacentes
- [ ] Vérifier que le moteur est bien fixé (ne pas le tenir pendant les tests)

**Pendant les tests :**
- [ ] Surveiller la température des composants (L298N, Arduino)
- [ ] Arrêter immédiatement si odeur ou fumée
- [ ] Ne pas toucher les connexions sous tension

### 6.3 Commandes de debug via Serial

Ajouter ces commandes dans `main.ino` pour faciliter le debug :

```cpp
// Dans loop(), lire des commandes Serial
if (Serial.available() > 0) {
  char cmd = Serial.read();

  switch(cmd) {
    case 's':  // Stop tout
      controle_emergencyStop();
      Serial.println("ARRET URGENCE");
      break;

    case '0':  // Servo à 0°
      servo_setAngle(0);
      break;

    case '5':  // Servo à 90°
      servo_setAngle(90);
      break;

    case '9':  // Servo à 180°
      servo_setAngle(180);
      break;

    case '+':  // Moteur avant 50%
      moteur_dc_setSpeed(50);
      break;

    case '-':  // Moteur arrière 50%
      moteur_dc_setSpeed(-50);
      break;

    case ' ':  // Stop moteur
      moteur_dc_stop();
      break;
  }
}
```

### 6.4 Mesures avec multimètre

**Tensions à vérifier :**
- Arduino 5V pin → 4.8-5.2V
- Pile 9V → >7V (si <7V : remplacer)
- Sortie L298N (moteur arrêté) → 0V
- Sortie L298N (moteur 100%) → ~8-9V

**Résistances :**
- Potentiomètre : vérifier ~10kΩ entre extrémités
- Moteur DC : vérifier 5-50Ω (selon modèle)

---

## 7. Checklist finale avant démonstration

- [ ] Tous les modules compilent sans erreur
- [ ] Servo fonctionne dans les 3 modes (Manuel, Accel, Cap)
- [ ] Moteur DC fonctionne en mode Accel (bidirectionnel)
- [ ] Tachymètre affiche des RPM cohérents
- [ ] Limitation de vitesse du servo opérationnelle (20°/s)
- [ ] Pas de vibrations ni de bruits anormaux
- [ ] Toutes les connexions sont solidement fixées
- [ ] Pile 9V chargée (>8V)
- [ ] IHM affiche correctement les informations
- [ ] Documentation à jour (schémas, code commenté)
- [ ] Code poussé sur la branche Git `controle-moteurs`

---

## Auteur et Contact

**Module :** Contrôle servo-moteur et moteur DC
**Étudiant :** [Votre nom]
**Branche Git :** `controle-moteurs`
**Date :** 2026-01-09

**Pour toute question :**
- Consulter les fichiers `.h` pour la documentation des fonctions
- Vérifier `CHAINES_ACQUISITION.md` pour les détails théoriques
- Contacter les autres étudiants pour l'intégration des modules

---

**Bon courage pour vos tests ! 🚀**
