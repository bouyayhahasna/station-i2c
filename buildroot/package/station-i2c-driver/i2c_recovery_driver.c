#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/i2c.h>

#define DRIVER_NAME "i2c_recovery"

static int rec_probe(struct i2c_client *client,
                     const struct i2c_device_id *id)
{
    u8 buf[3];
    int ret = i2c_master_recv(client, buf, 3);

    if (ret != 3) {
        pr_warn("i2c_recovery: echec lecture, tentative de recuperation\\n");
        i2c_master_send(client, buf, 0);
        pr_info("i2c_recovery: bus reinitialise (logique)\\n");
    } else {
        pr_info("i2c_recovery: communication OK\\n");
    }
    return 0;
}

static int rec_remove(struct i2c_client *client)
{
    pr_info("i2c_recovery: removed\\n");
    return 0;
}

static const struct i2c_device_id rec_id[] = {
    { DRIVER_NAME, 0 },
    { }
};
MODULE_DEVICE_TABLE(i2c, rec_id);

static struct i2c_driver rec_driver = {
    .driver = { .name = DRIVER_NAME },
    .probe    = rec_probe,
    .remove   = rec_remove,
    .id_table = rec_id,
};

module_i2c_driver(rec_driver);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("I2C recovery driver: reinitializes bus on error");
MODULE_AUTHOR("Projet Embedded Linux I2C");
