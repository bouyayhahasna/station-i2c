#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/i2c.h>

#define DRIVER_NAME "i2c_retry"
#define MAX_RETRIES 3

static int retry_probe(struct i2c_client *client,
                       const struct i2c_device_id *id)
{
    u8 buf[3];
    int i, ret = -EIO;

    for (i = 0; i < MAX_RETRIES; i++) {
        ret = i2c_master_recv(client, buf, 3);
        if (ret == 3) {
            pr_info("i2c_retry: lecture OK apres %d essai(s)\\n", i + 1);
            return 0;
        }
        pr_warn("i2c_retry: essai %d echoue (%d)\\n", i + 1, ret);
    }
    pr_err("i2c_retry: echec apres %d essais\\n", MAX_RETRIES);
    return 0;
}

static int retry_remove(struct i2c_client *client)
{
    pr_info("i2c_retry: removed\\n");
    return 0;
}

static const struct i2c_device_id retry_id[] = {
    { DRIVER_NAME, 0 },
    { }
};
MODULE_DEVICE_TABLE(i2c, retry_id);

static struct i2c_driver retry_driver = {
    .driver = { .name = DRIVER_NAME },
    .probe    = retry_probe,
    .remove   = retry_remove,
    .id_table = retry_id,
};

module_i2c_driver(retry_driver);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("I2C retry driver: retries read on failure");
MODULE_AUTHOR("Projet Embedded Linux I2C");
