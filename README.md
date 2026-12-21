# Embedded Linux I2C Monitoring Station (Raspberry Pi 4)

Station embarquee sous Linux Buildroot avec bus I2C, detection par ultrason, servo moteur 180, buzzer, LCD et dashboard temps reel sur ecran HDMI.

## Architecture

- Raspberry Pi 4 : maitre I2C, Linux Buildroot, dashboard temps reel, ecran HDMI.
- Arduino 1 : ultrason HC-SR04 + buzzer + esclave I2C a l'adresse 0x08.
- Arduino 2 : servo moteur 180 + LCD I2C + sortie PWM d'angle vers Arduino 1.
- Bus I2C : /dev/i2c-1, modules noyau i2c-dev + i2c-bcm2835.

## Drivers I2C noyau

- driver/station_i2c_driver.c : driver i2c_driver pour l'Arduino 1 (adresse 0x08), expose /dev/station_i2c (etat, angle, distance).
- driver/i2c_security_driver.c : filtre de securite, seule l'adresse 0x08 est autorisee.
- driver/i2c_stats_driver.c : compteurs d'acces I2C, expose /dev/i2c_stats.
- driver/Makefile : compilation des 3 modules ARM64.
- driver/README.md : documentation et preuves de chargement.

## Fonctionnement

- Arduino 2 fait balayer le servo de 0 a 180 et envoie l'angle a Arduino 1 par PWM (D8 vers A0).
- Arduino 1 mesure la distance avec l'ultrason, gere le buzzer, et envoie au Pi 3 octets : etat, angle, distance.
- Le Raspberry Pi lit l'I2C et affiche sur l'ecran HDMI : titre, date/heure, angle, distance, etat, compteur d'alertes, banniere rouge en cas de detection.
- En cas de detection (< 50 cm) : buzzer actif, servo arrete, LCD affiche Careful someone is there, dashboard en alerte rouge.

## Contenu du depot

- buildroot/station_defconfig : configuration Buildroot (Pi 4, 64-bit, SSH Dropbear, I2C, package driver).
- buildroot/package/station-i2c-driver/ : package Buildroot qui compile et installe les 3 modules.
- buildroot/overlay/etc/init.d/S99station : chargement des modules I2C + drivers + lancement du dashboard.
- driver/ : les 3 drivers noyau + Makefile + README.
- arduino/arduino1_ultrason_buzzer_i2c.ino et arduino2_servo_lcd.ino : codes Arduino.
- app/dashboard.sh : dashboard temps reel (radar, alertes, HDMI).
- app/monitor.c : application de surveillance cote Linux.
- deploy.sh, check_integrity.sh : scripts de deploiement et d'integrite.

## Build

- Image : charger buildroot/station_defconfig dans Buildroot 2025.02.14 (toolchain Bootlin aarch64), puis make.
- Drivers : make -C .../linux-custom M=$PWD ARCH=arm64 CROSS_COMPILE=... modules.
- Application : aarch64-linux-gcc app/monitor.c -o monitor -lm.

## Statut

- Image Linux Buildroot construite et flashee.
- Bus I2C valide (/dev/i2c-1, modules i2c-dev + i2c-bcm2835).
- 3 drivers noyau I2C fournis dans le depot (station, security, stats).
- Arduino 1 (ultrason + buzzer + I2C 0x08) valide.
- Arduino 2 (servo + LCD + PWM angle) valide.
- Dashboard temps reel valide sur ecran HDMI et lance automatiquement au demarrage.
