/**
 * seconds.c
 *
 * Kernel module that communicates with /proc file system.
 *
 * Operating System Concepts - 10th Edition
 * Copyright John Wiley & Sons - 2018
 */

#include <linux/version.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/jiffies.h>
#include <asm/uaccess.h>

#define BUFFER_SIZE 128
#define PROC_NAME "seconds"
#define USERNAME "matthewarsenault3"

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5,6,0)
#define HAVE_PROC_OPS
#endif

unsigned long init_jiffies = 0;

/**
 * Function prototypes
 */
static ssize_t seconds_read(struct file *file, char __user *buf, size_t count, loff_t *pos);

#ifdef HAVE_PROC_OPS
static const struct proc_ops proc_ops = {
        .seconds_read = seconds_read,
};
#else
static const struct file_operations proc_ops = {
        .owner = THIS_MODULE,
        .read = seconds_read,
};
#endif

/* This function is called when the module is loaded. */
static int seconds_init(void)
{
    // creates the /proc/seconds entry
    proc_create(PROC_NAME, 0, NULL, &proc_ops);
    init_jiffies = jiffies;
    printk(KERN_INFO "/proc/%s created at %lu jiffies\n", PROC_NAME, init_jiffies);
	return 0;
}

/* This function is called when the module is removed. */
static void seconds_exit(void) {
        // removes the /proc/seconds entry
        remove_proc_entry(PROC_NAME, NULL);
        unsigned long current_jiffies = jiffies;
        printk(KERN_INFO "/proc/%s removed at %lu jiffies\n", PROC_NAME, current_jiffies);
}

/**
 * This function is called each time the /proc/seconds is read.
 * 
 * This function is called repeatedly until it returns 0, so
 * there must be logic that ensures it ultimately returns 0
 * once it has collected the data that is to go into the 
 * corresponding /proc file.
 *
 * params:
 *
 * file:
 * buf: buffer in user space
 * count:
 * pos:
 */
static ssize_t seconds_read(struct file *file, char __user *usr_buf, size_t count, loff_t *pos)
{
    unsigned long current_jiffies = jiffies;
    unsigned long delta = current_jiffies - init_jiffies;
    int rv = 0;
    char buffer[BUFFER_SIZE];
    static int completed = 0;

    if (completed) {
            completed = 0;
            return 0;
    }

    completed = 1;

    rv = sprintf(buffer,
        "%s asked me to count seconds. I started at jiffies %lu. Since then it is now %lu.%02lu seconds.\n",
        USERNAME,
        init_jiffies,
        delta / HZ,
        (delta % HZ) * 100 / HZ
    );

    // copies the contents of buffer to userspace usr_buf
    copy_to_user(usr_buf, buffer, rv);

    return rv;
}


/* Macros for registering module entry and exit points. */
module_init( seconds_init );
module_exit( seconds_exit );

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Seconds Module");
MODULE_AUTHOR("SGG");
