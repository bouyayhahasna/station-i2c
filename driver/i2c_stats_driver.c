#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/i2c.h>
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include <linux/uaccess.h>

#define DRIVER_NAME "i2c_stats"

static unsigned long read_count;
static unsigned long error_count;

static int stats_probe(struct i2c_client *client,
                       const struct i2c_device_id *id)
{
    read_count++;
    pr_info("i2c_stats: probe 0x%02x (reads=%lu errors=%lu)\\n",
            client->addr, read_count, error_count);
    return 0;
}

static int stats_remove(struct i2c_client *client)
{
    pr_info("i2c_stats: removed\\n");
    return 0;
}

static const struct i2c_device_id stats_id[] = {
    { DRIVER_NAME, 0 },
    { }
};
MODULE_DEVICE_TABLE(i2c, stats_id);

static struct i2c_driver stats_driver = {
    .driver = { .name = DRIVER_NAME },
    .probe    = stats_probe,
    .remove   = stats_remove,
    .id_table = stats_id,
};

static ssize_t stats_read(struct file *file, char __user *buf,
                          size_t len, loff_t *off)
{
    char kbuf[64];
    int n;

    n = snprintf(kbuf, sizeof(kbuf), "reads=%lu errors=%lu\\n",
                 read_count, error_count);
    if (*off >= n)
        return 0;
    if (len > n - *off)
        len = n - *off;
    if (copy_to_user(buf, kbuf + *off, len))
        return -EFAULT;
    *off += len;
    return len;
}

static const struct file_operations stats_fops = {
    .owner = THIS_MODULE,
    .read  = stats_read,
};

static struct miscdevice stats_misc = {
    .minor = MISC_DYNAMIC_MINOR,
    .name  = "i2c_stats",
    .fops  = &stats_fops,
};

static int __init stats_init(void)
{
    int ret = i2c_add_driver(&stats_driver);
    if (ret)
        return ret;
    ret = misc_register(&stats_misc);
    if (ret)
        i2c_del_driver(&stats_driver);
    return ret;
}

static void __exit stats_exit(void)
{
    misc_deregister(&stats_misc);
    i2c_del_driver(&stats_driver);
}

module_init(stats_init);
module_exit(stats_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("I2C statistics driver: exposes /dev/i2c_stats");
MODULE_AUTHOR("Projet Embedded Linux I2C");
