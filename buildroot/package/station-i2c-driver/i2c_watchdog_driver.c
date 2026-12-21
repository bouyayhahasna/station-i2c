#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/i2c.h>
#include <linux/timer.h>

#define DRIVER_NAME "i2c_watchdog"
#define TIMEOUT_MS 5000

static struct timer_list wd_timer;
static unsigned long last_seen;

static void wd_expire(struct timer_list *t)
{
    if (time_after(jiffies, last_seen + msecs_to_jiffies(TIMEOUT_MS)))
        pr_warn("i2c_watchdog: aucune reponse I2C depuis %d ms\\n", TIMEOUT_MS);
    mod_timer(&wd_timer, jiffies + msecs_to_jiffies(TIMEOUT_MS));
}

static int wd_probe(struct i2c_client *client,
                    const struct i2c_device_id *id)
{
    last_seen = jiffies;
    pr_info("i2c_watchdog: probe 0x%02x\\n", client->addr);
    return 0;
}

static int wd_remove(struct i2c_client *client)
{
    pr_info("i2c_watchdog: removed\\n");
    return 0;
}

static const struct i2c_device_id wd_id[] = {
    { DRIVER_NAME, 0 },
    { }
};
MODULE_DEVICE_TABLE(i2c, wd_id);

static struct i2c_driver wd_driver = {
    .driver = { .name = DRIVER_NAME },
    .probe    = wd_probe,
    .remove   = wd_remove,
    .id_table = wd_id,
};

static int __init wd_init(void)
{
    int ret;

    ret = i2c_add_driver(&wd_driver);
    if (ret)
        return ret;

    last_seen = jiffies;
    timer_setup(&wd_timer, wd_expire, 0);
    mod_timer(&wd_timer, jiffies + msecs_to_jiffies(TIMEOUT_MS));
    pr_info("i2c_watchdog: loaded\\n");
    return 0;
}

static void __exit wd_exit(void)
{
    del_timer_sync(&wd_timer);
    i2c_del_driver(&wd_driver);
    pr_info("i2c_watchdog: unloaded\\n");
}

module_init(wd_init);
module_exit(wd_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("I2C watchdog driver: warns if Arduino does not respond");
MODULE_AUTHOR("Projet Embedded Linux I2C");
