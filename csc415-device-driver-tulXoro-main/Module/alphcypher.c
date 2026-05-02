/**************************************************************
* Class:  CSC-415-01 Spring 2023
* Name: Tim Lor
* Student ID: 921465737
* GitHub ID: tulXoro
* Project: Assignment 6 – Device Driver
*
* File: alphcypher.c
*
* Description: device driver that encrypts or decrypts a string
* using a caesar cipher
*
**************************************************************/

#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/ioctl.h>
#include <linux/slab.h>

MODULE_LICENSE("GPL");

// Function prototypes
static int dev_open(struct inode*, struct file*);
static int dev_release(struct inode*, struct file*);
static ssize_t dev_read(struct file*, char*, size_t, loff_t*);
static ssize_t dev_write(struct file*, const char*, size_t, loff_t*);
static long dev_ioctl(struct file*, unsigned int, unsigned long);

static char* dev_msg = NULL;

static short state = 0;
static long key = 1;

// Uses linux kernel's api to change properties of the device
static struct file_operations dev_fops = {
    .open = dev_open,
    .release = dev_release,
    .owner = THIS_MODULE,
    .read = dev_read,
    .write = dev_write,
    .unlocked_ioctl = dev_ioctl
};

static int dev_open(struct inode* inode, struct file* fp) {
    printk("Alphcypher opened\n");
    return 0;
}

static int dev_release(struct inode* inode, struct file* fp) {
    printk("Alphcypher closed\n");
    return 0;
}

static ssize_t dev_read(struct file* fp, char* buf, size_t len, loff_t* off) {
    printk("Alphcypher has been read.\n");

    // Copy the message to the user space
    if (copy_to_user(buf, dev_msg, len)) {
        printk("Error: copy_to_user failed\n");
        return -1;
    }

    return 0;
}

static ssize_t dev_write(struct file* fp, const char* buf, size_t len, loff_t* off) {
    int i;

    // Accept a string from user space
    dev_msg = kmalloc(len, GFP_KERNEL);

    if (dev_msg == NULL) {
        printk("Error: kmalloc failed\n");
        return -1;
    }

    if (copy_from_user(dev_msg, buf, len)) {
        printk("Error: copy_from_user failed\n");
        return -1;
    }

    printk("Alphcypher was written to.\n");

    // Encrypt or decrypt the string

    // Encrypt
    if (state == 0) {
        for (i = 0; i < len; i++) {
            // If the character is a letter, we will encrypt it
            // by adding the key to it. This works because
            // when we add an integer to a character, it
            // will add the ASCII value of the integer to
            // the ASCII value of the character.
            if (dev_msg[i] >= 'a' && dev_msg[i] <= 'z') {
                dev_msg[i] = (dev_msg[i] + key - 'a') % 26 + 'a';
            }
            else if (dev_msg[i] >= 'A' && dev_msg[i] <= 'Z') {
                dev_msg[i] = (dev_msg[i] + key - 'A') % 26 + 'A';
            }
        }
    }
    // Decrypt
    else if (state == 1) {
        for (i = 0; i < len; i++) {
            // If the character is a letter, we will decrypt it
            // by subtracting the key from it.
            if (dev_msg[i] >= 'a' && dev_msg[i] <= 'z') {
                dev_msg[i] = (dev_msg[i] - key - 'a') % 26 + 'a';
            }
            else if (dev_msg[i] >= 'A' && dev_msg[i] <= 'Z') {
                dev_msg[i] = (dev_msg[i] - key - 'A') % 26 + 'A';
            }
        }
    }

    printk("Alphcypher: %s\n", dev_msg);

    return len;
}

// Used to change from encryption to decryption
static long dev_ioctl(struct file* fp, unsigned int cmd, unsigned long arg) {
    printk("Alphcypher ioctl\n");

    key = arg;

    switch (cmd) {
        case 0:
            printk("Alphcypher: Encryption\n");
            state = 0;
            break;
        case 1:
            printk("Alphcypher: Decryption\n");
            state = 1;
            break;
        default:
            printk("Alphcypher: Invalid command\n");
            break;

    }

    printk("Alphcypher: Key set to %ld\n", key);
    printk("Alphcypher: State set to %d\n", state);

    return 0;
}

static int __init dev_start(void) {
    int res = register_chrdev(113, "alphcypher", &dev_fops);

    if (res < 0) {
        printk("Alphcypher failed to load\n");
        return res;
    }

    printk("Alphcypher loaded\n");

    return res;
}

static void __exit dev_end(void) {
    unregister_chrdev(113, "alphcypher");
    printk("Alphcypher exit\n");
}

module_init(dev_start);
module_exit(dev_end);