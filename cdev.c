// C Kernel headers
// C Kernel headers start with linux/...
#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>

// The major device number which will be allocated by our kernel module
static int major;

// Read function for our character device
static ssize_t my_read(struct file *f, char __user *u, size_t l, loff_t *o) {
    pr_info("cdev - Read function called\n");
    return 0;
}

// File operations structure defining the character device's operations
static struct file_operations fops = {
    // Overloading the read function from file_operations structure with our my_read function
    .read = my_read,
};

// Kernel module initialization function
static int __init my_init(void) {
    // Allocation of the device number, creates a character device, links device number to character device.
    major = register_chrdev(0, "cdev", &fops);

    // Check if the major number allocation was successful. If the major number is less than 0, then an error has occured.
    if (major < 0) {
        // Log an error message to the kernel log
        pr_err("cdev - Failed to register character device\n");
        // Return the error code whihch is the invalid major number
        return major;
    }

    // Log a message to the kernel log indicating successful registration
    pr_info("cdev - Registered character device with major number %d\n", major);

    return 0;
}

// Kernel module exit function
static void __exit my_exit(void) {
    // Unregister the character device using the major number and device name.
    // Deletes the character device from the system and frees the device number.
    unregister_chrdev(major, "cdev");
}

// Register module entry and exit points
module_init(my_init);
module_exit(my_exit);

// Module information
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Atlas");
MODULE_DESCRIPTION("A sample driver for a simple character device");