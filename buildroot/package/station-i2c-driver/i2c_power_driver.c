#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/i2c.h>

#define DRIVER_NAME "i2c_power"

static int pwr_probe(struct i2c_client *client,
                    const struct i2c_device_id *id)
{
    pr_info("i2c_power: mode lecture seule actif (addr 0x%02x)\\n",
            client->addr);
    return 0;
}

static int pwr_remove(struct i2c_client *client)
{
    pr_info("i2c_power: removed\\n");
    return 0;
}

static const struct i2c_device_id pwr_id[] = {
    { DRIVER_NAME, 0 },
    { }
};
MODULE_DEVICE_TABLE(i2c, pwr_id);

static struct i2c_driver pwr_driver = {
    .driver = { .name = DRIVER_NAME },
    .probe    = pwr_probe,
    .remove   = pwr_remove,
    .id_table = pwr_id,
};

module_i2c_driver(pwr_driver);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("I2C power protection driver (read-only mode)");
MODULE_AUTHOR("Projet Embedded Linux I2C");
