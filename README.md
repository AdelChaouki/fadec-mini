# fadec-mini

Contrôleur moteur tolérant aux pannes sur STM32, écrit en C et programmé directement par registres, sans HAL. Il s'inspire d'un FADEC (*Full Authority Digital Engine Control*), le calculateur qui gère un moteur d'avion.

Le système suit la consigne d'une manette des gaz, surveille ses capteurs et passe dans un état sécuritaire dès qu'une mesure n'est plus fiable. Tout est réel, sauf le moteur, simulé sur le microcontrôleur.

> **Projet en cours.** Ce document décrit la version finale visée. La section [Avancement](#avancement) indique ce qui fonctionne aujourd'hui.

## Architecture

```mermaid
flowchart LR
    A[Manette des gaz] -->|ADC| C[Régulateur PID]
    C -->|PWM| L[LED de puissance]
    C -->|commande| M[Moteur simulé]
    M -->|impulsions sur un fil| E[Mesure de vitesse]
    E --> C
    E --> F[Détection de fautes]
    T[Deux canaux de température] -->|ADC| F
    F -->|normal, dégradé ou arrêt| C
    F --> U[Journal UART vers PC]
```

- **Régulation :** boucle PID à 100 Hz, avec anti-windup.
- **Moteur simulé :** modèle du premier ordre, exécuté en temps réel.
- **Encodeur en boucle :** un timer génère des impulsions proportionnelles à la vitesse simulée. Un fil les ramène vers un second timer, qui les mesure comme celles d'un vrai encodeur.
- **Redondance :** deux canaux de température, comparés entre eux à chaque cycle.
- **Protection :** vitesse limitée ou arrêt sécuritaire en cas de faute ou de surchauffe.
- **Chien de garde :** redémarrage automatique si le logiciel se bloque.
- **Journalisation :** consigne, vitesse, températures et état envoyés au PC par UART.

## Modes de fonctionnement

| Mode | Condition | Comportement |
|---|---|---|
| Normal | Tous les capteurs concordent | Suit la consigne de la manette |
| Dégradé | Un canal de température est perdu ou en désaccord | Vitesse limitée |
| Arrêt sécuritaire | Vitesse inconnue ou surchauffe persistante | Commande du moteur coupée |

## Analyse des modes de défaillance

Chaque panne se provoque physiquement, en débranchant un fil ou en tournant un potentiomètre. Le logiciel doit la détecter par lui-même.

| Panne | Détection | Réaction |
|---|---|---|
| Fil d'un capteur de température débranché | Lecture hors de la plage valide | Canal rejeté, mode dégradé |
| Désaccord entre les deux canaux | Écart supérieur au seuil | Température la plus élevée retenue, mode dégradé |
| Fil de l'encodeur débranché | Perte des impulsions alors que le moteur devrait tourner | Arrêt sécuritaire |
| Surchauffe | Température supérieure à la limite | Vitesse limitée, puis arrêt |
| Blocage du logiciel | Chien de garde non rafraîchi | Redémarrage du microcontrôleur |

La perte de l'encodeur est la panne la plus dangereuse : une vitesse lue à zéro pousserait le régulateur à demander la pleine puissance.

## Avancement

- [x] Projet minimal sans HAL : démarrage, édition de liens, compilation et flashage
- [x] GPIO et base de temps à 1 ms (SysTick)
- [ ] Modèle de moteur simulé, testé sur PC *(en cours)*
- [ ] Régulateur PID, testé sur PC
- [ ] Journal UART
- [ ] Lecture de la manette (ADC) et boucle à 100 Hz
- [ ] Encodeur en boucle : génération et mesure des impulsions
- [ ] Détection de la perte de l'encodeur et arrêt sécuritaire
- [ ] Redondance des capteurs de température et mode dégradé
- [ ] Chien de garde
- [ ] Exigences reliées aux tests unitaires

## Choix de conception

- **Logique séparée du matériel.** Le modèle, le régulateur et la détection de fautes ne dépendent d'aucun fichier STM32. Le même code est compilé pour le PC, où il est testé, et pour la carte.
- **Moteur remplaçable.** Le régulateur ne lit jamais la vitesse interne du modèle, seulement les impulsions mesurées. Un vrai moteur à encodeur peut donc remplacer la simulation sans changer la régulation ni la détection de fautes.
- **Aucune attente bloquante.** Les tâches s'exécutent à intervalle fixe, à partir des timers.
- **Traçabilité.** Chaque exigence est reliée à au moins un test. La démarche s'inspire de la DO-178C, sans prétendre à la conformité.

## Matériel

| Composant | Rôle |
|---|---|
| NUCLEO-F446RE (STM32F446RE, Cortex-M4F) | Microcontrôleur, programmation et UART par USB |
| Potentiomètre | Manette des gaz |
| 2 potentiomètres | Canaux de température redondants |
| LED et résistance | Affichage de la puissance commandée |
| Fil entre D11 et D10 | Signal de l'encodeur simulé |

| Fonction | Broche | Périphérique |
|---|---|---|
| Manette des gaz | A1 (PA1) | ADC1, canal 1 |
| Température, canal A | A2 (PA4) | ADC1, canal 4 |
| Température, canal B | A3 (PB0) | ADC1, canal 8 |
| Commande du moteur et LED | D5 (PB4) | TIM3, canal 1 |
| Impulsions de l'encodeur simulé | D11 (PA7) | TIM14, canal 1 |
| Mesure des impulsions | D10 (PB6) | TIM4, canal 1 |

## Compiler

Outils : GCC, Make et `arm-none-eabi-gcc` (installés par MSYS2 UCRT64 sous Windows), ainsi que `probe-rs`.

Simulation et tests sur PC, depuis la racine :

```powershell
mingw32-make test
```

Compilation et flashage de la carte :

```powershell
cd firmware
mingw32-make flash
```

## Structure

```
fadec-mini/
├── src/        logique du contrôleur, indépendante du matériel
├── tests/      simulation et tests sur PC
└── firmware/   code propre au STM32
    └── vendor/ en-têtes et démarrage fournis par ST et Arm
```

## Auteur

Adel Chaouki, étudiant en génie informatique à Polytechnique Montréal
[github.com/AdelChaouki](https://github.com/AdelChaouki)
