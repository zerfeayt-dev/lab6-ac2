// SPDX-License-Identifier: GPL-2.0
// #define DEBUG
#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/types.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include "hello1.h"

MODULE_AUTHOR("Chigarev Oleksandr <zerfeayt@gmail.com>");
MODULE_DESCRIPTION("Hello1: print_hello() with timing list");
MODULE_LICENSE("Dual BSD/GPL");

struct hello_event {
	struct list_head list;
	ktime_t time_before;
	ktime_t time_after;
};

static LIST_HEAD(hello_list);

void print_hello(void)
{
	struct hello_event *ev;

	ev = kmalloc(sizeof(*ev), GFP_KERNEL);
	if (!ev)
		return;

	ev->time_before = ktime_get();
	pr_info("Hello, world!\n");
	ev->time_after = ktime_get();

	list_add_tail(&ev->list, &hello_list);
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("hello1: loaded\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_event *ev, *tmp;
	ktime_t diff;

	pr_debug("hello1: list print start\n");
	list_for_each_entry_safe(ev, tmp, &hello_list, list) {
		diff = ktime_sub(ev->time_after, ev->time_before);
		pr_debug("hello1: print took %lld ns\n", ktime_to_ns(diff));
		list_del(&ev->list);
		kfree(ev);
	}
	pr_debug("hello1: list print end\n");
	pr_info("hello1: unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
