# Driver I2C

Ce dossier contient les drivers noyau I2C du projet :

- station_i2c_driver.c : driver i2c_driver pour l Arduino 1 (adresse 0x08), expose /dev/station_i2c
- i2c_security_driver.c : filtre de securite, seule l adresse 0x08 est autorisee
- i2c_stats_driver.c : compteurs d acces I2C, expose /dev/i2c_stats
- i2c_watchdog_driver.c : surveillance / timeout si l Arduino ne repond plus
- i2c_power_driver.c : protection lecture seule du bus I2C
- Makefile : compilation des 5 modules
- hello_mod.c : module noyau d exemple ARM64

## Compilation

make -C ~/projet/buildroot-2025.02.14/output/build/linux-custom M=$PWD ARCH=arm64 CROSS_COMPILE=~/projet/buildroot-2025.02.14/output/host/bin/aarch64-linux- modules

Produit : station_i2c_driver.ko, i2c_security_driver.ko, i2c_stats_driver.ko, i2c_watchdog_driver.ko, i2c_power_driver.ko (ELF 64-bit ARM aarch64).

## Chargement sur le Pi

modprobe i2c-dev
modprobe i2c-bcm2835
insmod /root/station_i2c_driver.ko
insmod /root/i2c_security_driver.ko
insmod /root/i2c_stats_driver.ko
insmod /root/i2c_watchdog_driver.ko
insmod /root/i2c_power_driver.ko

## Preuves

lsmod
ls /dev/i2c*
ls /dev/station_i2c
ls /dev/i2c_stats
i2cdetect -y 1
i2cget -y 1 0x08 0x00 w
