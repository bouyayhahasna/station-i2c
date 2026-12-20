#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/i2c.h>
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include <linux/uaccess.h>

#define DRIVER_NAME "station_i2c"
#define SLAVE_ADDR  0x08
#define BUF_SIZE    3

struct station_data {
    u8 detected;
    u8 angle;
    u8 distance;
};

static struct station_data st;

static int station_i2c_probe(struct i2c_client *client,
                             const struct i2c_device_id *id)
{
    u8 buf[BUF_SIZE];
    int ret;

    ret = i2c_master_recv(client, buf, BUF_SIZE);
    if (ret == BUF_SIZE) {
        st.detected = buf[0];
        st.angle    = buf[1];
        st.distance = buf[2];
        pr_info("station_i2c: detected=%u angle=%u distance=%u\n",
                st.detected, st.angle, st.distance);
    } else {
        pr_warn("station_i2c: read failed (%d)\n", ret);
    }
    return 0;
}

static int station_i2c_remove(struct i2c_client *client)
{
    pr_info("station_i2c: removed\n");
    return 0;
}

static const struct i2c_device_id station_i2c_id[] = {
    { DRIVER_NAME, 0 },
    { }
};
MODULE_DEVICE_TABLE(i2c, station_i2c_id);

static const struct of_device_id station_i2c_of_match[] = {
    { .compatible = "station,i2c" },
    { }
};
MODULE_DEVICE_TABLE(of, station_i2c_of_match);

static struct i2c_driver station_i2c_driver = {
    .driver = {
        .name = DRIVER_NAME,
        .of_match_table = station_i2c_of_match,
    },
    .probe    = station_i2c_probe,
    .remove   = station_i2c_remove,
    .id_table = station_i2c_id,
};

static ssize_t station_read(struct file *file, char __user *buf,
                            size_t len, loff_t *off)
{
    char kbuf[64];
    int n;

    n = snprintf(kbuf, sizeof(kbuf), "%u %u %u\n",
                 st.detected, st.angle, st.distance);
    if (*off >= n)
        return 0;
    if (len > n - *off)
        len = n - *off;

    if (copy_to_user(buf, kbuf + *off, len))
        return -EFAULT;

    *off += len;
    return len;
}

static const struct file_operations station_fops = {
    .owner = THIS_MODULE,
    .read  = station_read,
};

static struct miscdevice station_misc = {
    .minor = MISC_DYNAMIC_MINOR,
    .name  = "station_i2c",
    .fops  = &station_fops,
};

static int __init station_i2c_init(void)
{
    int ret;

    ret = i2c_add_driver(&station_i2c_driver);
    if (ret) {
        pr_err("station_i2c: i2c_add_driver failed (%d)\n", ret);
        return ret;
    }

    ret = misc_register(&station_misc);
    if (ret) {
        pr_err("station_i2c: misc_register failed (%d)\n", ret);
        i2c_del_driver(&station_i2c_driver);
        return ret;
    }

    pr_info("station_i2c: driver loaded (addr 0x%02x)\n", SLAVE_ADDR);
    return 0;
}

static void __exit station_i2c_exit(void)
{
    misc_deregister(&station_misc);
    i2c_del_driver(&station_i2c_driver);
    pr_info("station_i2c: driver unloaded\n");
}

module_init(station_i2c_init);
module_exit(station_i2c_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("I2C driver for Arduino station (0x08): detected, angle, distance");
MODULE_AUTHOR("Projet Embedded Linux I2C");
