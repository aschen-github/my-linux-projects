#include <linux/module.h>
#include <linux/platform_device.h>

#include <linux/fs.h>
#include <linux/errno.h>
#include <linux/miscdevice.h>
#include <linux/kernel.h>
#include <linux/major.h>
#include <linux/mutex.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/stat.h>
#include <linux/init.h>
#include <linux/device.h>
#include <linux/tty.h>
#include <linux/kmod.h>
#include <linux/gfp.h>
#include <linux/gpio.h>
#include <linux/of.h>
#include <linux/sched/types.h>
#include <linux/kthread.h>
#include <linux/delay.h>

#define KER_RW_R8      100
#define KER_RW_R16     101
#define KER_RW_R32     102

#define KER_RW_W8      103
#define KER_RW_W16     104
#define KER_RW_W32     105



/* 1. 确定主设备号                                                                 */
static int major = 0;
static struct class *led_class;
static int led_gpio = 13;

static volatile unsigned int *gpioa;
static volatile unsigned int *rcc_mp_ahb4ensetr;


static long ker_rw_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	volatile unsigned char  *p8;
	volatile unsigned short *p16;
	volatile unsigned int   *p32;
	unsigned int val;
	unsigned int addr;

	unsigned int buf[2];

	//printk("enter ker_rw_ioctl\n");

	if (copy_from_user(buf, (const void __user *)arg, 8))
		printk("error\n");
	addr = buf[0];
	val  = buf[1];
	//printk("ker_ioctl: 0x%x, 0x%x\n", buf[0], buf[1]);
	
	p8  = (volatile unsigned char *) ioremap(addr, 4);
	printk("ioremap(0x%x) = 0x%x\n", addr, p8);
	
	p16 = (volatile unsigned short *)p8;
	p32 = (volatile unsigned int *)p8;

	switch (cmd)
	{
		case KER_RW_R8:
		{
			val = *p8;
			copy_to_user((void __user *)(arg+4), &val, 4);
			break;
		}

		case KER_RW_R16:
		{
			val = *p16;
			copy_to_user((void __user *)(arg+4), &val, 4);
			break;
		}

		case KER_RW_R32:
		{
			val = *p32;
			printk("val = 0x%x\n", val);
			copy_to_user((void __user *)(arg+4), &val, 4);
			break;
		}

		case KER_RW_W8:
		{
			*p8 = val;
			break;
		}

		case KER_RW_W16:
		{
			*p16 = val;
			break;
		}

		case KER_RW_W32:
		{
			*p32 = val;
			break;
		}
	}

	iounmap(p8);
	return 0;
}


/* 3. 实现对应的open/read/write等函数，填入file_operations结构�?                  */
static ssize_t led_drv_read (struct file *file, char __user *buf, size_t size, loff_t *offset)
{
	printk("%s %s line %d\n", __FILE__, __FUNCTION__, __LINE__);
	return 0;
}

/* write(fd, &val, 1); */
static ssize_t led_drv_write (struct file *file, const char __user *buf, size_t size, loff_t *offset)
{
	int err;
	char status;
	//struct inode *inode = file_inode(file);
	//int minor = iminor(inode);
	
	printk("%s %s line %d\n", __FILE__, __FUNCTION__, __LINE__);
	err = copy_from_user(&status, buf, 1);

	/* 根据次设备号和status控制LED */
	printk("gpio_set_value : gpio%d = %d\n", led_gpio, status);
	gpio_set_value(led_gpio, status);

	printk("gpioa_mode(0x%x) = 0x%x\n", gpioa, ioread32(gpioa));
	
	return 1;
}

static int led_drv_open (struct inode *node, struct file *file)
{
	//int minor = iminor(node);
	
	printk("%s %s line %d\n", __FILE__, __FUNCTION__, __LINE__);
	/* 根据次设备号初始化LED */
	gpio_direction_output(led_gpio, 0);
	
	return 0;
}

static int led_drv_close (struct inode *node, struct file *file)
{
	printk("%s %s line %d\n", __FILE__, __FUNCTION__, __LINE__);
	return 0;
}

/* 定义自己的file_operations结构�?                                             */
static struct file_operations led_drv = {
	.owner	 = THIS_MODULE,
	.open    = led_drv_open,
	.read    = led_drv_read,
	.write   = led_drv_write,
	.release = led_drv_close,
	.unlocked_ioctl   = ker_rw_ioctl,
};



/* 2. 在入口函数注册platform_driver */
static int __init led_init(void)
{
	int err;
	int i;

	
	printk("%s %s line %d\n", __FILE__, __FUNCTION__, __LINE__);
	rcc_mp_ahb4ensetr = ioremap(0x50000a28, 4);
	gpioa = ioremap(0x50002004, 4);

	*rcc_mp_ahb4ensetr |= (1<<0);
	*gpioa &= ~(1<<13);
	
	printk("ioremap(0x50002000) = 0x%x\n", gpioa);

	printk("register val before gpio_request:\n");
	for (i = 0; i < 10; i++)
		printk("gpioa_mode = 0x%x\n", *gpioa);

    err = gpio_request(led_gpio, "test");
	if (err) {
		printk("Failed to get GPIO for test\n");
		return -1;
	}

	printk("register val after gpio_request:\n");
	for (i = 0; i < 10; i++)
		printk("gpioa_mode = 0x%x\n", *gpioa);

	mdelay(5000);
	printk("register val after 5s:\n");
	for (i = 0; i < 10; i++)
		printk("gpioa_mode = 0x%x\n", *gpioa);
    
	/* 4.2 注册file_operations 	*/
	major = register_chrdev(0, "100ask_led", &led_drv);  /* /dev/led */

	led_class = class_create(THIS_MODULE, "100ask_led_class");
	if (IS_ERR(led_class)) {
		printk("%s %s line %d\n", __FILE__, __FUNCTION__, __LINE__);
		unregister_chrdev(major, "led");
		gpio_free(led_gpio);
		return PTR_ERR(led_class);
	}

	device_create(led_class, NULL, MKDEV(major, 0), NULL, "100ask_led%d", 0); /* /dev/100ask_led0 */



	
	printk("ioremap(0x50002000) = 0x%x\n", gpioa);

	for (i = 0; i < 10; i++)
		printk("gpioa_mode = 0x%x\n", *gpioa);

	/* 3. 创建内核线程检测GPIO引脚 */
	//kthread_run(register_rw, NULL, "test");

	
	return 0;
}

/* 3. 有入口函数就应该有出口函数：卸载驱动程序时，就会去调用这个出口函�? *     卸载platform_driver
 */
static void __exit led_exit(void)
{
	printk("%s %s line %d\n", __FILE__, __FUNCTION__, __LINE__);

	gpio_free(led_gpio);

	device_destroy(led_class, MKDEV(major, 0));
	class_destroy(led_class);
	unregister_chrdev(major, "100ask_led");
	iounmap(gpioa);
	iounmap(rcc_mp_ahb4ensetr);
}


/* 7. 其他完善：提供设备信息，自动创建设备节点                                     */

module_init(led_init);
module_exit(led_exit);

MODULE_LICENSE("GPL");


