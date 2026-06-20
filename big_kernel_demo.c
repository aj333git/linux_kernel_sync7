#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/spinlock.h>
#include <linux/atomic.h>

static int global_counter;

static atomic_t atomic_counter =
        ATOMIC_INIT(0);

static spinlock_t counter_lock;

static int __init demo_init(void)
{
    unsigned long flags;

    spin_lock_init(&counter_lock);

    spin_lock_irqsave(&counter_lock, flags);

    global_counter++;

    atomic_inc(&atomic_counter);

    printk(KERN_INFO
           "critical section entered\n");

    printk(KERN_INFO
           "global_counter=%d\n",
           global_counter);

    printk(KERN_INFO
           "atomic_counter=%d\n",
           atomic_read(&atomic_counter));

    spin_unlock_irqrestore(&counter_lock,
                           flags);

#if defined(CONFIG_X86)

    printk(KERN_INFO
           "ISA = x86\n");

#elif defined(CONFIG_ARM64)

    printk(KERN_INFO
           "ISA = ARM64\n");

#else

    printk(KERN_INFO
           "ISA = Unknown\n");

#endif

    return 0;
}

static void __exit demo_exit(void)
{
    printk(KERN_INFO
           "module unloaded\n");
}

module_init(demo_init);
module_exit(demo_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Demo");
MODULE_DESCRIPTION("Critical Section + Lock + Atomicity Demo");

