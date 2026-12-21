STATION_I2C_DRIVER_VERSION = 1.0
STATION_I2C_DRIVER_SITE = $(TOPDIR)/../station-i2c/driver
STATION_I2C_DRIVER_SITE_METHOD = local
STATION_I2C_DRIVER_DEPENDENCIES = linux

define STATION_I2C_DRIVER_BUILD_CMDS
$(MAKE) -C $(LINUX_DIR) M=$(STATION_I2C_DRIVER_BUILD_DIR) \
ARCH=arm64 \
CROSS_COMPILE=$(TARGET_CROSS) \
modules
endef

define STATION_I2C_DRIVER_INSTALL_TARGET_CMDS
mkdir -p $(TARGET_DIR)/root
install -m 0644 $(@D)/station_i2c_driver.ko $(TARGET_DIR)/root/
install -m 0644 $(@D)/i2c_security_driver.ko $(TARGET_DIR)/root/
install -m 0644 $(@D)/i2c_stats_driver.ko $(TARGET_DIR)/root/
install -m 0644 $(@D)/i2c_watchdog_driver.ko $(TARGET_DIR)/root/
install -m 0644 $(@D)/i2c_power_driver.ko $(TARGET_DIR)/root/
install -m 0644 $(@D)/i2c_health_driver.ko $(TARGET_DIR)/root/
install -m 0644 $(@D)/i2c_retry_driver.ko $(TARGET_DIR)/root/
install -m 0644 $(@D)/i2c_recovery_driver.ko $(TARGET_DIR)/root/
endef

$(eval $(kernel-module))
$(eval $(generic-package))
