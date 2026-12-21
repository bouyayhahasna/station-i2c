#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/i2c.h>
#include <linux/timer.h>

#define DRIVER_NAME "i2c_health"
#define HEALTH_INTERVAL_MS 2000
#define SLAVE_ADDR 0x08

static struct timer_list health_timer;
static struct i2c_client *health_client;
static unsigned long ok_count;
static unsigned long err_count;

static void health_tick(struct timer_list *t)
{
    u8 buf[3];
    int ret;

    if (health_client) {
        ret = i2c_master_recv(health_client, buf, 3);
        if (ret == 3) {
            ok_count++;
            pr_info("i2c_health: OK (%lu/%lu)\\n", ok_count, err_count);
        } else {
            err_count++;
            pr_warn("i2c_health: ERREUR (%lu/%lu)\\n", ok_count, err_count);
        }
    }
    mod_timer(&health_timer, jiffies + msecs_to_jiffies(HEALTH_INTERVAL_MS));
}

static int health_probe(struct i2c_client *client,
                        const struct i2c_device_id *id)
{
    health_client = client;
    pr_info("i2c_health: probe 0x%02x\\n", client->addr);
    return 0;
}

static int health_remove(struct i2c_client *client)
{
    health_client = NULL;
    pr_info("i2c_health: removed\\n");
    return 0;
}

static const struct i2c_device_id health_id[] = {
    { DRIVER_NAME, 0 },
    { }
};
MODULE_DEVICE_TABLE(i2c, health_id);

static struct i2c_driver health_driver = {
    .driver = { .name = DRIVER_NAME },
    .probe    = health_probe,
    .remove   = health_remove,
    .id_table = health_id,
};

static int __init health_init(void)
{
    int ret = i2c_add_driver(&health_driver);
    if (ret)
        return ret;
    timer_setup(&health_timer, health_tick, 0);
    mod_timer(&health_timer, jiffies + msecs_to_jiffies(HEALTH_INTERVAL_MS));
    pr_info("i2c_health: loaded\\n");
    return 0;
}

static void __exit health_exit(void)
{
    del_timer_sync(&health_timer);
    i2c_del_driver(&health_driver);
    pr_info("i2c_health: unloaded\\n");
}

module_init(health_init);
module_exit(health_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("I2C health monitor: periodic OK/error check");
MODULE_AUTHOR("Projet Embedded Linux I2C");
