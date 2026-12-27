// SPDX-License-Identifier: GPL-2.0-only

#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>

static int __init ferrite_init(void) {
    pr_info("Initialized\n");

    return 0;
}

static void __exit ferrite_exit(void) {
    pr_info("Unloaded\n");
}

module_init(ferrite_init);
module_exit(ferrite_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Minchan Kim");
MODULE_DESCRIPTION("Adaptive, intelligent power management for Linux");
MODULE_VERSION("0.1.0");