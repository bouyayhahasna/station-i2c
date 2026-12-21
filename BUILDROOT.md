# Buildroot et packaging I2C du projet

## Role de Buildroot

Buildroot construit l'image Linux complete pour le Raspberry Pi 4 :

- toolchain croisee aarch64
- noyau Linux avec support I2C
- BusyBox et systeme de base
- reseau et SSH (Dropbear)
- systeme de fichiers rootfs et image SD (sdcard.img)

## Configuration du projet

Fichier : buildroot/station_defconfig

- cible Raspberry Pi 4 64 bits
- hostname station-i2c
- SSH Dropbear active
- root login avec mot de passe
- options I2C du noyau
- package station-i2c-driver active

## Modules I2C generiques

Buildroot embarque les modules noyau generiques :

- i2c-dev : expose /dev/i2c-1
- i2c-bcm2835 : controleur I2C du Broadcom

Ces modules sont charges au demarrage par le script S99station.

## Package Buildroot personnalise

Dossier : buildroot/package/station-i2c-driver/

Fichiers :

- Config.in : declaration du package BR2_PACKAGE_STATION_I2C_DRIVER
- station-i2c-driver.mk : regles de compilation et d'installation
- station_i2c_driver.c : driver noyau principal (0x08, /dev/station_i2c)
- i2c_security_driver.c : filtre adresse 0x08
- i2c_stats_driver.c : compteurs I2C (/dev/i2c_stats)
- i2c_watchdog_driver.c : surveillance timeout
- i2c_power_driver.c : lecture seule
- i2c_health_driver.c : sante du bus
- i2c_retry_driver.c : reprise automatique
- i2c_recovery_driver.c : recuperation du bus

Le package compile les 8 modules contre le noyau Buildroot et les installe dans /root/ de l'image cible.

## Script de demarrage

Fichier : buildroot/overlay/etc/init.d/S99station

- modprobe i2c-dev
- modprobe i2c-bcm2835
- insmod /root/station_i2c_driver.ko
- insmod /root/i2c_security_driver.ko
- insmod /root/i2c_stats_driver.ko
- insmod /root/i2c_watchdog_driver.ko
- insmod /root/i2c_power_driver.ko
- insmod /root/i2c_health_driver.ko
- insmod /root/i2c_retry_driver.ko
- insmod /root/i2c_recovery_driver.ko
- lancement du dashboard /radar_final3 sur /dev/tty1

## Ce que Buildroot package pour l'I2C

- noyau avec support I2C
- modules i2c-dev et i2c-bcm2835
- package station-i2c-driver avec les 8 drivers noyau
- overlay S99station
- configuration station_defconfig

## Image produite

Sortie : buildroot/output/images/sdcard.img

Contient :

- noyau Image et device trees bcm2711
- rootfs.ext4
- boot.vfat
- modules I2C et drivers station-i2c
- script S99station
- application dashboard

## Verification sur le Pi

lsmod
ls /dev/i2c*
i2cdetect -y 1
i2cget -y 1 0x08 0x00 w
