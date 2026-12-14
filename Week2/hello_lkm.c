// SPDX-License-Identifier: GPL-2.0
/*
 * hello_lkm.c - Linux Kernel Module อย่างง่ายสำหรับใบงานที่ 2 (ENGCE125)
 *
 * สร้าง: make
 * โหลด: sudo insmod hello_lkm.ko who="ENGCE125"
 * ดูผล: sudo dmesg | tail
 * ถอด: sudo rmmod hello_lkm
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/jiffies.h>
#include <linux/sched.h>

static char *who = "student";
module_param(who, charp, 0444);
MODULE_PARM_DESC(who, "name to greet");

static unsigned long start_jiffies;

static int __init hello_init(void)
{
    start_jiffies = jiffies;

    pr_info("hello_lkm: loaded, hello %s\n", who);
    pr_info("hello_lkm: HZ=%d jiffies=%lu, insmod pid=%d (%s)\n",
            HZ, start_jiffies,
            current->pid, current->comm);

    return 0;   /* ถ้าค่าไม่เป็นศูนย์ การโหลดจะล้มเหลว */
}

static void __exit hello_exit(void)
{
    unsigned long ms = jiffies_to_msecs(jiffies - start_jiffies);

    pr_info("hello_lkm: unloaded after %lu ms, goodbye %s\n",
            ms, who);
}

module_init(hello_init);
module_exit(hello_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("ENGCE125 RMUTL");
MODULE_DESCRIPTION("Simple hello-world kernel module");
