# Driver I2C

Ce dossier contient le driver noyau I2C du projet :

- station_i2c_driver.c : driver i2c_driver pour l Arduino 1 a l adresse 0x08
- Makefile : compilation du module (obj-m += station_i2c_driver.o)
- hello_mod.c : module noyau d exemple (cross-compilation ARM64)

## Fonctionnement du driver

Le driver s enregistre comme i2c_driver sur l adresse 0x08.
Il expose /dev/station_i2c (miscdevice) qui renvoie les 3 octets :

1. etat de detection (0 ou 1)
2. angle du servo (0 a 180)
3. distance ultrason en cm (0 a 255)

## Compilation

make -C ~/projet/buildroot-2025.02.14/output/build/linux-custom M=$PWD ARCH=arm64 CROSS_COMPILE=~/projet/buildroot-2025.02.14/output/host/bin/aarch64-linux- modules

Produit : station_i2c_driver.ko (ELF 64-bit ARM aarch64).

## Modules I2C generiques utilises sur le Pi

- i2c-dev : expose /dev/i2c-1
- i2c-bcm2835 : controleur I2C du Broadcom

Chargement au demarrage par /etc/init.d/S99station.

## Preuves sur le Pi

modprobe i2c-dev
modprobe i2c-bcm2835
lsmod
ls /dev/i2c*
i2cdetect -y 1
i2cget -y 1 0x08 0x00 w
