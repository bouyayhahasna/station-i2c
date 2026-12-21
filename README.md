# Embedded Linux I2C Monitoring Station (Raspberry Pi 4)

Station embarquee sous Linux Buildroot avec bus I2C, detection par ultrason, servo moteur 180, buzzer, LCD et dashboard temps reel sur ecran HDMI.

## Architecture

- Raspberry Pi 4 : maitre I2C, Linux Buildroot, dashboard temps reel, ecran HDMI.
- Arduino 1 : ultrason HC-SR04 + buzzer + esclave I2C a l'adresse 0x08.
- Arduino 2 : servo moteur 180 + LCD I2C + sortie PWM d'angle vers Arduino 1.
- Bus I2C : /dev/i2c-1, modules noyau i2c-dev + i2c-bcm2835.

## Drivers I2C noyau

- station_i2c_driver.c : i2c_driver pour l'Arduino 1 (0x08), expose /dev/station_i2c (etat, angle, distance)
- i2c_security_driver.c : filtre de securite (0x08 uniquement)
- i2c_stats_driver.c : compteurs d'acces I2C, expose /dev/i2c_stats
- i2c_watchdog_driver.c : surveillance / timeout Arduino
- i2c_power_driver.c : protection lecture seule
- i2c_health_driver.c : surveillance sante du bus (OK/erreur)
- i2c_retry_driver.c : reessai automatique des lectures
- i2c_recovery_driver.c : recuperation du bus apres erreur
- Makefile : compilation des 8 modules ARM64
- README.md : documentation et preuves

## Fonctionnement

- Arduino 2 balaie le servo 0..180 et envoie l'angle a Arduino 1 par PWM (D8 vers A0).
- Arduino 1 mesure la distance ultrason, gere le buzzer, et envoie au Pi 3 octets : etat, angle, distance.
- Le Raspberry Pi lit l'I2C et affiche sur l'ecran HDMI : titre, date/heure, angle, distance, etat, compteur d'alertes, banniere rouge.
- Detection (< 50 cm) : buzzer actif, servo arrete, LCD affiche Careful someone is there, dashboard rouge.

## Contenu du depot

- buildroot/station_defconfig : configuration Buildroot (Pi 4, 64-bit, SSH Dropbear, I2C, package driver).
- buildroot/package/station-i2c-driver/ : package Buildroot qui compile et installe les 8 modules.
- buildroot/overlay/etc/init.d/S99station : chargement des modules I2C + 8 drivers + dashboard.
- driver/ : les 8 drivers noyau + Makefile + README.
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
- 8 drivers noyau I2C fournis dans le depot.
- Arduino 1 (ultrason + buzzer + I2C 0x08) valide.
- Arduino 2 (servo + LCD + PWM angle) valide.
- Dashboard temps reel valide sur ecran HDMI et lance automatiquement au demarrage.
