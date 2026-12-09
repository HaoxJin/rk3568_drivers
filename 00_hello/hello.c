#include <linux/module.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/uaccess.h>
#include <linux/string.h>

#define MAJOR_NUM 200
#define DEV_NAME "Hello"

static char kernel_buf[100] = "Hello from RK3568!\n";

static int my_open(struct inode *inode, struct file *filp)
{
    printk("opened.\n");
    return 0;
}

static int my_release(struct inode *inode, struct file *filp)
{
    printk("released.\n");
    return 0;
}

static ssize_t my_read(struct file *filp, char __user *buf, size_t cnt, loff_t *offt)
{
    int ret;
    size_t len = strlen(kernel_buf);

    if (*offt > 0)
        return 0;
    
    if (cnt > len)
        cnt = len;

    ret = copy_to_user(buf, kernel_buf, cnt);
    if (ret == 0) {
        *offt += cnt;
        return cnt;
    }

    return -EFAULT;
}

static ssize_t my_write(struct file *filp, const char __user *buf, size_t cnt, loff_t *offt)
{
    int ret;

    if (cnt > sizeof(kernel_buf) - 1){
        cnt = sizeof(kernel_buf) - 1;
    }

    memset(kernel_buf, 0, sizeof(kernel_buf));

    ret = copy_from_user(kernel_buf, buf, cnt);
    if (ret == 0){
        printk("written %zu bytes.\n", cnt);
        return cnt;
    }

    return -EFAULT;
}

static struct file_operations my_fops = {
    .owner = THIS_MODULE,
    .open  = my_open, 
    .read  = my_read,
    .write = my_write,
    .release = my_release,
};

static int __init my_drv_init(void)
{
    int ret = register_chrdev(MAJOR_NUM, DEV_NAME, &my_fops);
    if (ret < 0){

        printk("Register failed!\n");
        return ret;
    }
    return 0;
}

static void __exit my_drv_exit(void)
{
    unregister_chrdev(MAJOR_NUM, DEV_NAME);
}

module_init(my_drv_init);
module_exit(my_drv_exit);
MODULE_LICENSE("GPL");
