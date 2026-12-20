# Driver I2C

Le projet utilise le bus I2C du Raspberry Pi 4 avec les modules noyau generiques :

- i2c-dev : expose /dev/i2c-1
- i2c-bcm2835 : controleur I2C du Broadcom

Chargement au demarrage par /etc/init.d/S99station (overlay Buildroot).

## Preuves sur le Pi
modprobe i2c-dev
modprobe i2c-bcm2835
lsmod
ls /dev/i2c*
i2cdetect -y 1
i2cget -y 1 0x08 0x00 w

Resultat attendu :
- i2c_dev et i2c_bcm2835 dans lsmod
- /dev/i2c-1 present
- adresse 08 dans i2cdetect -y 1

## Role du dossier driver/
- README.md : documentation
- hello_mod.c : module noyau exemple ARM64 (pas utilise pour I2C)

Code applicatif I2C : app/dashboard.sh
Code esclave I2C : arduino/arduino1_ultrason_buzzer_i2c.ino (adresse 0x08)
