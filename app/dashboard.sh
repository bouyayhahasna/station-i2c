#!/bin/sh
G='\033[1;32m'; R='\033[1;31m'; C='\033[1;36m'; Y='\033[1;33m'
B='\033[1;34m'; M='\033[1;35m'; W='\033[1;37m'; Z='\033[0m'
count=0

while true; do
  raw=$(i2cget -y 1 0x08 0x00 w)
  hex=$(echo "$raw" | sed 's/0x//')
  angle=$((0x${hex%??}))
  state=$((0x${hex#??}))
  now=$(date '+%H:%M:%S')
  day=$(date '+%d/%m/%Y')

  dist=$(i2ctransfer -y 1 r3@0x08 2>/dev/null | awk '{print $3}' | sed 's/0x//')
  if [ -z "$dist" ]; then dist=0; fi
  dist=$((0x$dist))

  if [ "$state" -eq 1 ]; then
    count=$((count+1))
    COLOR=$R
    ETAT="ALERTE : PERSONNE DETECTEE"
    DETAIL="Careful, someone is there..."
  else
    COLOR=$G
    ETAT="ZONE DEGAGEE - SURVEILLANCE ACTIVE"
    DETAIL="Aucun objet detecte"
  fi

  pos=$((angle * 60 / 180))
  line=""
  i=0
  while [ $i -le 60 ]; do
    if [ $i -eq $pos ]; then
      line="${line}${COLOR}¦${Z}"
    else
      line="${line}${C}-${Z}"
    fi
    i=$((i+1))
  done

  clear
  printf "${C}+------------------------------------------------------------------------------------------------+${Z}\n"
  printf "${C}¦${W}        EMBEDDED LINUX I2C - RADAR DE SURVEILLANCE INTELLIGENT - RASPBERRY PI 4              ${C}¦${Z}\n"
  printf "${C}+------------------------------------------------------------------------------------------------+${Z}\n"
  printf "  ${Y}DATE :${Z} ${W}%s${Z}    ${Y}HEURE :${Z} ${W}%s${Z}    ${Y}ANGLE :${Z} ${W}%s°${Z}    ${Y}DISTANCE :${Z} ${W}%s cm${Z}    ${Y}ALERTES :${Z} ${M}%s${Z}\n\n" "$day" "$now" "$angle" "$dist" "$count"

  printf "  ${C}+------------------------------------------------------------------------------------------------+${Z}\n"
  printf "  ${C}¦${Z}     ${G}  _  _  ${Z}                                  ${B}  .--.  ${Z}                                 ${C}¦${Z}\n"
  printf "  ${C}¦${Z}     ${G} | | | | ${Z}     ${Y}RASPBERRY PI 4${Z}                 ${B} |o_o | ${Z}        ${Y}LINUX${Z}                ${C}¦${Z}\n"
  printf "  ${C}¦${Z}     ${R} | | | | ${Z}                                  ${B} |:_/ | ${Z}                              ${C}¦${Z}\n"
  printf "  ${C}¦${Z}     ${R} |_| |_| ${Z}     ${W}Linux + I2C${Z}                  ${B}//   \\\\${Z}                              ${C}¦${Z}\n"
  printf "  ${C}¦${Z}     ${G}  /   \\  ${Z}                                  ${B}\\\\    //${Z}                              ${C}¦${Z}\n"
  printf "  ${C}¦${Z}                                                      ${B} \\\\__// ${Z}                              ${C}¦${Z}\n"
  printf "  ${C}¦${Z}        ${M}?  ?  ?  ?  ?  ?  ?  ?  ?  ?  ?  ?  ?  ?  ?${Z}                                   ${C}¦${Z}\n"
  printf "  ${C}+------------------------------------------------------------------------------------------------+${Z}\n\n"

  printf "  ${Y}ANGLE SERVO 0° -------------------------------------------------------------------------- 180°${Z}\n"
  printf "  %b\n\n" "$line"

  printf "  ${C}+----------------------------------------------------------------------------------------------+${Z}\n"
  printf "  ${C}¦${W}  TECHNOLOGIES : Raspberry Pi 4 - Linux - I2C - Arduino Uno - Ultrason HC-SR04               ${C}¦${Z}\n"
  printf "  ${C}¦${W}  DRIVER I2C   : i2c-dev + i2c-bcm2835 - /dev/i2c-1 - esclave 0x08                          ${C}¦${Z}\n"
  printf "  ${C}¦${W}  ACTION       : balayage servo 180 - alerte buzzer + LCD + dashboard                       ${C}¦${Z}\n"
  printf "  ${C}+----------------------------------------------------------------------------------------------+${Z}\n\n"

  printf "  ${C}+----------------------------------------------------------------------------------------------+${Z}\n"
  printf "  ${C}¦${W}  ETAT SYSTEME :${Z} ${COLOR}%s${Z}\n" "$ETAT"
  printf "  ${C}¦${W}  DETAIL       :${Z} ${W}%s${Z}\n" "$DETAIL"
  printf "  ${C}+----------------------------------------------------------------------------------------------+${Z}\n\n"

  printf "  ${C}+----------------------------------------------------------------------------------------------+${Z}\n"
  printf "  ${C}¦${W}  ARDUINO 1 : ultrason + buzzer + I2C 0x08                      STATUS :${Z} ${COLOR}%s${Z}\n" "$([ $state -eq 1 ] && echo ALERTE || echo OK)"
  printf "  ${C}¦${W}  ARDUINO 2 : servo 180 + LCD + PWM angle                        ANGLE  :${Z} ${W}%s°${Z}\n" "$angle"
  printf "  ${C}¦${W}  PI 4      : Linux + /dev/i2c-1 + dashboard                     DIST   :${Z} ${W}%s cm${Z}\n" "$dist"
  printf "  ${C}+----------------------------------------------------------------------------------------------+${Z}\n"

  if [ "$state" -eq 1 ]; then
    printf "${R}${W}  !!! DANGER : PERSONNE DETECTEE - Careful, someone is there... !!!  ${Z}\n"
    printf "\a"
  fi

  clear > /dev/tty1 2>/dev/null
  printf "${C}+------------------------------------------------------------------------------------------------+${Z}\n" > /dev/tty1
  printf "${C}¦${W}        EMBEDDED LINUX I2C - RADAR DE SURVEILLANCE INTELLIGENT - RASPBERRY PI 4              ${C}¦${Z}\n" > /dev/tty1
  printf "${C}+------------------------------------------------------------------------------------------------+${Z}\n" > /dev/tty1
  printf "  ${Y}DATE :${Z} %s    ${Y}HEURE :${Z} %s    ${Y}ANGLE :${Z} %s°    ${Y}DISTANCE :${Z} %s cm    ${Y}ALERTES :${Z} %s\n\n" "$day" "$now" "$angle" "$dist" "$count" > /dev/tty1
  printf "  ${C}+------------------------------------------------------------------------------------------------+${Z}\n" > /dev/tty1
  printf "  ${C}¦${Z}     ${G}  _  _  ${Z}                                  ${B}  .--.  ${Z}                                 ${C}¦${Z}\n" > /dev/tty1
  printf "  ${C}¦${Z}     ${G} | | | | ${Z}     ${Y}RASPBERRY PI 4${Z}                 ${B} |o_o | ${Z}        ${Y}LINUX${Z}                ${C}¦${Z}\n" > /dev/tty1
  printf "  ${C}¦${Z}     ${R} | | | | ${Z}                                  ${B} |:_/ | ${Z}                              ${C}¦${Z}\n" > /dev/tty1
  printf "  ${C}¦${Z}     ${R} |_| |_| ${Z}     ${W}Linux + I2C${Z}                  ${B}//   \\\\${Z}                              ${C}¦${Z}\n" > /dev/tty1
  printf "  ${C}¦${Z}     ${G}  /   \\  ${Z}                                  ${B}\\\\    //${Z}                              ${C}¦${Z}\n" > /dev/tty1
  printf "  ${C}¦${Z}                                                      ${B} \\\\__// ${Z}                              ${C}¦${Z}\n" > /dev/tty1
  printf "  ${C}¦${Z}        ${M}?  ?  ?  ?  ?  ?  ?  ?  ?  ?  ?  ?  ?  ?  ?${Z}                                   ${C}¦${Z}\n" > /dev/tty1
  printf "  ${C}+------------------------------------------------------------------------------------------------+${Z}\n\n" > /dev/tty1
  printf "  ${Y}ANGLE SERVO 0° -------------------------------------------------------------------------- 180°${Z}\n" > /dev/tty1
  printf "  %b\n\n" "$line" > /dev/tty1
  printf "  ${C}+----------------------------------------------------------------------------------------------+${Z}\n" > /dev/tty1
  printf "  ${C}¦${W}  TECHNOLOGIES : Raspberry Pi 4 - Linux - I2C - Arduino Uno - Ultrason HC-SR04               ${C}¦${Z}\n" > /dev/tty1
  printf "  ${C}¦${W}  DRIVER I2C   : i2c-dev + i2c-bcm2835 - /dev/i2c-1 - esclave 0x08                          ${C}¦${Z}\n" > /dev/tty1
  printf "  ${C}¦${W}  ACTION       : balayage servo 180 - alerte buzzer + LCD + dashboard                       ${C}¦${Z}\n" > /dev/tty1
  printf "  ${C}+----------------------------------------------------------------------------------------------+${Z}\n\n" > /dev/tty1
  printf "  ${C}+----------------------------------------------------------------------------------------------+${Z}\n" > /dev/tty1
  printf "  ${C}¦${W}  ETAT SYSTEME :${Z} ${COLOR}%s${Z}\n" "$ETAT" > /dev/tty1
  printf "  ${C}¦${W}  DETAIL       :${Z} ${W}%s${Z}\n" "$DETAIL" > /dev/tty1
  printf "  ${C}+----------------------------------------------------------------------------------------------+${Z}\n\n" > /dev/tty1
  printf "  ${C}+----------------------------------------------------------------------------------------------+${Z}\n" > /dev/tty1
  printf "  ${C}¦${W}  ARDUINO 1 : ultrason + buzzer + I2C 0x08                      STATUS :${Z} ${COLOR}%s${Z}\n" "$([ $state -eq 1 ] && echo ALERTE || echo OK)" > /dev/tty1
  printf "  ${C}¦${W}  ARDUINO 2 : servo 180 + LCD + PWM angle                        ANGLE  :${Z} ${W}%s°${Z}\n" "$angle" > /dev/tty1
  printf "  ${C}¦${W}  PI 4      : Linux + /dev/i2c-1 + dashboard                     DIST   :${Z} ${W}%s cm${Z}\n" "$dist" > /dev/tty1
  printf "  ${C}+----------------------------------------------------------------------------------------------+${Z}\n" > /dev/tty1
  if [ "$state" -eq 1 ]; then
    printf "${R}${W}  !!! DANGER : PERSONNE DETECTEE - Careful, someone is there... !!!  ${Z}\n" > /dev/tty1
  fi

  sleep 1
done
