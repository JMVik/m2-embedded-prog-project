# Chaînes d'acquisition et de contrôle - Module Moteurs

## 1. Chaîne de contrôle du servo-moteur

### 1.1 Mode Manuel (Potentiomètre)

```
[Potentiomètre] → [ADC Arduino] → [µC] → [PWM] → [Servo-moteur]
  (0-100%)         (0-1023)      (calcul)  (µs)      (0-180°)
```

#### Fonctions de transfert :

**a) Capteur potentiomètre :**
- Grandeur physique d'entrée : Angle de rotation (0-360°)
- Grandeur électrique : Tension (0-5V)
- Fonction de transfert : `V_pot = 5V * θ / 360°`

**b) Conversion ADC :**
- Grandeur d'entrée : Tension (0-5V)
- Grandeur de sortie : Valeur numérique (0-1023)
- Fonction de transfert : `ADC = 1023 * V_pot / 5V = 1023 * θ / 360°`

**c) Conversion angle servo (fonction inverse réalisée par µC) :**
- Grandeur d'entrée : Valeur ADC (0-1023)
- Grandeur de sortie : Angle servo (0-180°)
- **Fonction inverse** : `θ_servo = ADC * 180° / 1023`
- Implémentation : `mapValue(ADC, 0, 1023, 0, 180)`

**d) Limitation de vitesse angulaire :**
- Vitesse max : 20°/s
- Période d'update : 50ms (20Hz)
- Déplacement max par update : 20°/s × 0.05s = 1°
- Algorithme :
  ```
  si |θ_cible - θ_actuel| > 1°
      alors θ_nouveau = θ_actuel ± 1°
      sinon θ_nouveau = θ_cible
  ```

**e) Génération PWM pour servo :**
- Grandeur d'entrée : Angle (0-180°)
- Grandeur de sortie : Durée d'impulsion (1000-2000µs)
- Fonction de transfert : `t_pulse = 1000µs + θ_servo * (1000µs / 180°)`
- Note : Géré par la bibliothèque Servo.h

### 1.2 Mode Accel (Accéléromètre - Roulis)

```
[Accéléromètre] → [ADC/I2C] → [µC] → [Calcul angle] → [Servo]
   (±g)          (valeur)    (calcul)   (degrés)      (0-180°)
```

#### Fonctions de transfert :

**a) Capteur accéléromètre (exemple analogique) :**
- Grandeur physique : Accélération selon X, Y, Z (en g)
- Grandeur électrique : Tension (typiquement 0-5V ou 0-3.3V)
- Sensibilité : Exemple 300mV/g (à ajuster selon capteur réel)

**b) Calcul de l'angle de roulis :**
- Formule : `θ_roulis = atan2(Ay, Az) * 180 / π`
- Plage : -90° à +90°

**c) Conversion pour servo (fonction inverse réalisée par µC) :**
- **Fonction inverse** : `θ_servo = θ_roulis + 90°`
- Exemple :
  - θ_roulis = -90° → θ_servo = 0°
  - θ_roulis = 0° → θ_servo = 90°
  - θ_roulis = +90° → θ_servo = 180°

### 1.3 Mode Cap (Magnétomètre)

```
[Magnétomètre] → [I2C] → [µC] → [Calcul cap] → [Compensation] → [Servo]
   (µT)          (LSB)   (calcul)  (0-359°)     (calcul)         (0-180°)
```

#### Fonctions de transfert :

**a) Capteur magnétomètre :**
- Grandeur physique : Champ magnétique Bx, By, Bz (en µT)
- Interface : I2C (données numériques brutes)
- Résolution : Exemple 16 bits signé (à ajuster selon capteur)

**b) Calcul du cap :**
- Formule : `cap = atan2(By, Bx) * 180 / π`
- Normalisation : si cap < 0 alors cap = cap + 360°
- Plage : 0-359°

**c) Compensation pour servo (fonction inverse réalisée par µC) :**
- Objectif : Servo pointe toujours vers le Nord
- **Fonction inverse** : `θ_servo = 90° - (cap / 2)`
- Division par 2 pour mapper 360° de cap sur 180° de servo

---

## 2. Chaîne de contrôle du moteur DC

### 2.1 Mode Manuel (Potentiomètre)

```
[Potentiomètre] → [ADC] → [µC] → [PWM] → [Pont H] → [Moteur DC]
  (0-100%)       (0-1023) (calcul) (0-255) (L298N)     (±vitesse)
```

#### Fonctions de transfert :

**a) Lecture potentiomètre :**
- Identique au servo (voir section 1.1)

**b) Conversion en vitesse moteur (fonction inverse réalisée par µC) :**
- Position centrale (ADC ≈ 511) → vitesse = 0%
- Zone morte : ±20 ADC autour du centre
- **Fonction inverse pour plage haute** :
  - `vitesse = (ADC - 531) * 100 / (1023 - 531)` pour ADC > 531
- **Fonction inverse pour plage basse** :
  - `vitesse = (ADC - (511 - 20)) * 100 / (511 - 20)` pour ADC < 491

**c) Conversion PWM :**
- Grandeur d'entrée : Vitesse (-100% à +100%)
- Grandeur de sortie : PWM (0-255)
- **Fonction inverse** : `PWM = |vitesse| * 255 / 100`

**d) Pont en H (L298N) :**
- Entrées : IN1, IN2 (sens), PWM (vitesse)
- Sortie : Tension moyenne appliquée au moteur
- Fonction de transfert : `V_moteur = V_alim * PWM / 255`

### 2.2 Mode Accel (Accéléromètre - Tangage)

```
[Accéléromètre] → [ADC/I2C] → [µC] → [Calcul angle] → [Moteur DC]
   (±g)          (valeur)    (calcul)  (-90 à +90°)    (±vitesse)
```

#### Fonctions de transfert :

**a) Calcul de l'angle de tangage :**
- Formule : `θ_tangage = atan2(Ax, Az) * 180 / π`
- Plage : -90° à +90°

**b) Conversion en vitesse moteur (fonction inverse réalisée par µC) :**
- **Fonction inverse** : `vitesse = θ_tangage * 100 / 90`
- Exemple :
  - θ_tangage = 0° → vitesse = 0%
  - θ_tangage = +45° → vitesse = +50%
  - θ_tangage = +90° → vitesse = +100%
  - θ_tangage = -90° → vitesse = -100%

---

## 3. Chaîne de mesure de vitesse (Tachymètre)

```
[Disque codeur] → [Capteur optique] → [Signal carré] → [Compteur µC] → [Calcul RPM]
  (rotation)        (IR réflexion)      (impulsions)    (interruptions)   (tours/min)
```

### Fonctions de transfert :

**a) Capteur de vitesse :**
- Grandeur physique : Vitesse angulaire (rad/s ou tr/min)
- Grandeur électrique : Fréquence d'impulsions (Hz)
- Relation : `f_impulsions = RPM * N_impulsions_par_tour / 60`

**b) Comptage par interruption :**
- Le µC compte les impulsions pendant une période T (ex: 100ms)
- Nombre d'impulsions : N

**c) Calcul RPM (fonction inverse réalisée par µC) :**
- **Fonction inverse** : `RPM = (N / N_impulsions_par_tour) * (60000 / T_ms)`
- Exemple avec N=10 impulsions, T=100ms, N_impulsions_par_tour=20 :
  - `RPM = (10 / 20) * (60000 / 100) = 0.5 * 600 = 300 RPM`

**d) Ajout du signe :**
- Le sens est déterminé par les commandes IN1/IN2 du pont en H
- RPM affiché = RPM mesuré × signe du sens de rotation

---

## 4. Précision et sources d'erreur

### 4.1 Servo-moteur
- **Précision cible** : 3-4° (mode Accel) ou 1-2° (mode Cap)
- **Sources d'erreur** :
  - Résolution ADC : ±0.5 LSB → ±0.09°
  - Jitter du capteur : variable selon le capteur
  - Hystérésis mécanique du servo : ±1°

### 4.2 Moteur DC
- **Précision cible** : 3-4° pour le tangage
- **Sources d'erreur** :
  - Non-linéarité de la réponse du moteur
  - Zone morte du pont en H
  - Variations de charge

### 4.3 Tachymètre
- **Précision** : Dépend du nombre d'impulsions par tour
- **Sources d'erreur** :
  - Temps de mesure court → faible résolution
  - Vibrations mécaniques
  - Bruit électrique sur la ligne de signal

---

## 5. Schémas blocs globaux

### Schéma bloc servo-moteur (Mode Accel) :
```
                   Fonction de transfert capteur
                          ┌─────────┐
Roulis (°) ────────────► │ Accéléro│ ────► ADC/I2C
                          └─────────┘
                                │
                                ▼
                          ┌─────────┐
                          │   µC    │  Fonction inverse:
                          │ calcul  │  θ_servo = θ_roulis + 90°
                          │ +limit  │  + limitation vitesse
                          └─────────┘
                                │
                                ▼
                          ┌─────────┐
                          │ Servo   │ ────► Position (0-180°)
                          │ PWM     │
                          └─────────┘
```

### Schéma bloc moteur DC (Mode Accel) :
```
                   Fonction de transfert capteur
                          ┌─────────┐
Tangage (°) ──────────► │ Accéléro│ ────► ADC/I2C
                          └─────────┘
                                │
                                ▼
                          ┌─────────┐
                          │   µC    │  Fonction inverse:
                          │ calcul  │  vitesse = θ * 100/90
                          └─────────┘
                                │
                                ▼
                          ┌─────────┐      ┌─────────┐
                          │Pont H   │ ───► │ Moteur  │
                          │(L298N)  │      │   DC    │
                          └─────────┘      └─────────┘
                                                │
                                                ▼
                          ┌─────────┐      ┌─────────┐
                          │Compteur │ ◄─── │ Capteur │
                          │   µC    │      │ optique │
                          └─────────┘      └─────────┘
                                │
                                ▼
                          Affichage RPM
```

---

## Auteur
- Étudiant : Module contrôle moteurs
- Date : 2026-01-09
