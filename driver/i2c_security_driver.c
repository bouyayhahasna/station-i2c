#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/i2c.h>

#define DRIVER_NAME "i2c_security"
#define ALLOWED_ADDR 0x08

static int sec_probe(struct i2c_client *client,
                    const struct i2c_device_id *id)
{
    if (client->addr != ALLOWED_ADDR) {
        pr_warn("i2c_security: adresse 0x%02x bloquee (seule 0x%02x autorisee)\\n",
                client->addr, ALLOWED_ADDR);
        return -EACCES;
    }
    pr_info("i2c_security: adresse 0x%02x autorisee\\n", client->addr);
    return 0;
}

static int sec_remove(struct i2c_client *client)
{
    pr_info("i2c_security: removed\\n");
    return 0;
}

static const struct i2c_device_id sec_id[] = {
    { DRIVER_NAME, 0 },
    { }
};
MODULE_DEVICE_TABLE(i2c, sec_id);

static struct i2c_driver sec_driver = {
    .driver = { .name = DRIVER_NAME },
    .probe    = sec_probe,
    .remove   = sec_remove,
    .id_table = sec_id,
};

module_i2c_driver(sec_driver);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("I2C security filter: only address 0x08 allowed");
MODULE_AUTHOR("Projet Embedded Linux I2C");
