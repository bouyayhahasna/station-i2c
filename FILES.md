# Description des fichiers du projet

## Racine

- README.md : presentation generale du projet, architecture, drivers I2C, compilation et statut.
- deploy.sh : script de deploiement des binaires vers le Raspberry Pi via SCP.
- check_integrity.sh : verification d'integrite des fichiers deployes par empreintes SHA-256.
- .gitignore : exclusion des fichiers generes (modules .ko, objets .o, binaires, fichiers temporaires).

## app/

- app/hello.c : programme minimal de validation de la compilation croisee ARM64.
- app/monitor.c : application Linux de lecture I2C et d'affichage de l'etat de detection.
- app/dashboard.sh : dashboard temps reel sur ecran HDMI (radar, logos, angle, distance, alertes).

## arduino/

- arduino/arduino1_ultrason_buzzer_i2c.ino : firmware Arduino 1 ; ultrason, buzzer, esclave I2C 0x08, envoi etat/angle/distance.
- arduino/arduino2_servo_lcd.ino : firmware Arduino 2 ; servo 180, LCD I2C, transmission PWM de l'angle.

## buildroot/

- buildroot/station_defconfig : configuration Buildroot pour Raspberry Pi 4 64 bits, SSH, I2C et package driver.
- buildroot/overlay/etc/init.d/S99station : script de demarrage ; chargement des modules I2C et des drivers, lancement du dashboard.
- buildroot/package/station-i2c-driver/Config.in : declaration du package Buildroot station-i2c-driver.
- buildroot/package/station-i2c-driver/station-i2c-driver.mk : regles de compilation et d'installation des modules noyau.
- buildroot/package/station-i2c-driver/station_i2c_driver.c : driver noyau principal (i2c_driver 0x08, /dev/station_i2c).
- buildroot/package/station-i2c-driver/i2c_security_driver.c : filtrage d'adresse I2C.
- buildroot/package/station-i2c-driver/i2c_stats_driver.c : compteurs d'acces I2C (/dev/i2c_stats).
- buildroot/package/station-i2c-driver/i2c_watchdog_driver.c : surveillance par timeout.
- buildroot/package/station-i2c-driver/i2c_power_driver.c : protection en lecture seule.
- buildroot/package/station-i2c-driver/i2c_health_driver.c : surveillance periodique de la sante du bus.
- buildroot/package/station-i2c-driver/i2c_retry_driver.c : reprise automatique des lectures I2C.
- buildroot/package/station-i2c-driver/i2c_recovery_driver.c : recuperation logique du bus apres erreur.

## driver/

- driver/Makefile : compilation des huit modules noyau.
- driver/README.md : documentation des drivers, compilation, chargement et verification sur le Pi.
- driver/hello_mod.c : module noyau d'exemple pour la compilation croisee ARM64.
- driver/station_i2c_driver.c : driver noyau principal.
- driver/i2c_security_driver.c : driver de securite.
- driver/i2c_stats_driver.c : driver de statistiques.
- driver/i2c_watchdog_driver.c : driver de surveillance.
- driver/i2c_power_driver.c : driver de protection.
- driver/i2c_health_driver.c : driver de sante du bus.
- driver/i2c_retry_driver.c : driver de reprise.
- driver/i2c_recovery_driver.c : driver de recuperation.
