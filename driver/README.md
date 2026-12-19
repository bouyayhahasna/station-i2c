# Driver I2C

Ce dossier contient uniquement les modules I2C generiques (i2c-dev, i2c-bcm2835) et un exemple de module noyau.

Le projet utilise le bus I2C du Raspberry Pi 4 avec les modules noyau generiques :

- i2c-dev : expose /dev/i2c-1
- i2c-bcm2835 : controleur I2C du Broadcom

Ces modules sont charges au demarrage par /etc/init.d/S99dashboard.

Le maitre I2C est le Raspberry Pi 4. L'esclave est l'Arduino 1 a l'adresse 0x08.

L'Arduino 1 envoie 3 octets :

1. etat de detection (0 ou 1)
2. angle du servo (0 a 180)
3. distance ultrason en cm (0 a 255)

Le dashboard Linux lit ces octets via /dev/i2c-1 et affiche les resultats en temps reel.
