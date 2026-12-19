# Embedded Linux I2C Monitoring Station (Raspberry Pi 4)

Station embarquee sous Linux Buildroot avec bus I2C, detection par ultrason, servo moteur 180, buzzer, LCD et dashboard temps reel sur ecran HDMI.

## Architecture

- Raspberry Pi 4 : maitre I2C, Linux Buildroot, dashboard temps reel, ecran HDMI.
- Arduino 1 : ultrason HC-SR04 + buzzer + esclave I2C a l'adresse 0x08.
- Arduino 2 : servo moteur 180 + LCD I2C + sortie PWM d'angle vers Arduino 1.
- Bus I2C : /dev/i2c-1, modules noyau i2c-dev + i2c-bcm2835.

## Fonctionnement

- Arduino 2 fait balayer le servo de 0 a 180 et envoie l'angle a Arduino 1 par PWM (D8 vers A0).
- Arduino 1 mesure la distance avec l'ultrason, gere le buzzer, et envoie au Pi 3 octets :
  1. etat de detection (0 ou 1)
  2. angle du servo (0 a 180)
  3. distance en cm (0 a 255)
- Le Raspberry Pi lit l'I2C et affiche sur l'ecran HDMI :
  - titre du projet
  - date et heure
  - angle du servo
  - distance ultrason
  - etat (zone degagee / alerte)
  - compteur d'alertes
  - banniere rouge en cas de detection
- En cas de detection (< 50 cm) : buzzer actif, servo arrete, LCD affiche Careful someone is there, dashboard en alerte rouge.

## Contenu du depot

- buildroot/station_defconfig : configuration Buildroot (Pi 4, 64-bit, SSH Dropbear, I2C).
- driver/ : README expliquant l'usage des modules noyau I2C generiques (i2c-dev + i2c-bcm2835).
- app/monitor.c : application de surveillance cote Linux.
- deploy.sh : script de deploiement.

## Build

- Image : charger buildroot/station_defconfig dans Buildroot 2025.02.14 (toolchain Bootlin aarch64), puis make.
- Application : aarch64-linux-gcc app/monitor.c -o monitor -lm.

## Statut

- Image Linux Buildroot construite et flashee.
- Bus I2C valide (/dev/i2c-1, modules i2c-dev + i2c-bcm2835).
- Arduino 1 (ultrason + buzzer + I2C 0x08) valide.
- Arduino 2 (servo + LCD + PWM angle) valide.
- Dashboard temps reel valide sur ecran HDMI et lance automatiquement au demarrage.
