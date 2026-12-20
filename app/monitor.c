#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#define I2C_BUS  "/dev/i2c-1"
#define I2C_ADDR 0x08

int main(void)
{
    int fd = open(I2C_BUS, O_RDWR);
    if (fd < 0) {
        perror("open I2C");
        return 1;
    }

    if (ioctl(fd, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("ioctl I2C_SLAVE");
        close(fd);
        return 1;
    }

    printf("Station I2C - lecture Arduino 0x08\n");

    while (1) {
        uint8_t buf[3];
        if (read(fd, buf, 3) == 3) {
            int detected = buf[0];
            int angle    = buf[1];
            int distance = buf[2];

            printf("ETAT=%d  ANGLE=%d°  DISTANCE=%d cm  ",
                   detected, angle, distance);

            if (detected)
                printf("ALERTE : Careful, someone is there!\n");
            else
                printf("OK : zone degagee\n");
        } else {
            perror("read I2C");
        }
        usleep(200000);
    }

    close(fd);
    return 0;
}
