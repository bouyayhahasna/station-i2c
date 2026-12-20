#!/bin/sh
PI=root@192.168.100.2
APP=app/monitor
DASH=app/dashboard.sh
if [ ! -f "$APP" ]; then echo "monitor manquant"; exit 1; fi
if [ ! -f "$DASH" ]; then echo "dashboard.sh manquant"; exit 1; fi
sha256sum "$APP" "$DASH" > /tmp/manifest.txt
scp /tmp/manifest.txt $PI:/root/manifest.txt
echo "Manifest cree et envoye"
