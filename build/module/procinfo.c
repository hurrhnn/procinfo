#include "procinfo.h"

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/mm.h>
#include <linux/cred.h>
#include <linux/uidgid.h>
#include <linux/sched/cputime.h>

static int device_open(struct inode *, struct file *);

static int device_release(struct inode *, struct file *);

static long device_ioctl(struct file *, unsigned int, unsigned long);

static struct file_operations fops = {
        .owner = THIS_MODULE,
        .open = device_open,
        .release = device_release,
        .unlocked_ioctl = device_ioctl,
};

static int major;

static struct class *procinfo_class = NULL;
static struct device *procinfo_device = NULL;

static int __init procinfo_module_init(void) {
    major = register_chrdev(0, DEVICE_NAME, &fops);
    if (major < 0) {
        printk(KERN_ALERT "procinfo module load failed.\n");
        return major;
    }
    printk(KERN_DEBUG "procinfo module has been loaded - major %d\n", major);

    procinfo_class = class_create(DEVICE_NAME);
    if (IS_ERR(procinfo_class)) {
        unregister_chrdev(major, DEVICE_NAME);
        printk(KERN_ALERT "Failed to create class.\n");
        return (int) PTR_ERR(procinfo_class);
    }

    procinfo_device = device_create(procinfo_class, NULL, MKDEV(major, 0), NULL, DEVICE_NAME);
    if (IS_ERR(procinfo_device)) {
        class_destroy(procinfo_class);
        unregister_chrdev(major, DEVICE_NAME);
        printk(KERN_ALERT "Failed to create device.\n");
        return (int) PTR_ERR(procinfo_device);
    }

    return 0;
}

static void __exit procinfo_module_exit(void) {
    device_destroy(procinfo_class, MKDEV(major, 0));
    class_destroy(procinfo_class);
    unregister_chrdev(major, DEVICE_NAME);
    printk(KERN_DEBUG "procinfo module has been unloaded.\n");
}

static int device_open(struct inode *inode, struct file *file) {
    printk(KERN_DEBUG "/dev/procinfo device open\n");
    return 0;
}

static int device_release(struct inode *inode, struct file *file) {
    printk(KERN_DEBUG "/dev/procinfo device release\n");
    return 0;
}

static long device_ioctl(struct file *file, unsigned int ioctl_num, unsigned long ioctl_param) {
    struct proc_info info;
    struct pid *pid_struct;
    struct task_struct *task;

    if (ioctl_num == IOCTL_GET_PROC_INFO) {
        if (copy_from_user(&info, (struct proc_info *) ioctl_param, sizeof(struct proc_info))) {
            return -EFAULT;
        }
        rcu_read_lock();
        pid_struct = find_get_pid(info.pid);
        task = pid_task(pid_struct, PIDTYPE_PID);
        if (task) {
            info.uid = __kuid_val(task_uid(task)); // UID

            // CPU 사용량 (utime + stime)
            info.cpu_usage = task->utime + task->stime;

            // 메모리 사용량 (resident set size)
            info.memory_usage = (task->mm) ? get_mm_rss(task->mm) * PAGE_SIZE : 0;

            // 경과 시간 (jiffies to msecs)
            info.elapsed_time = jiffies_to_msecs(get_jiffies_64() - task->start_time) / 1000;

            put_pid(pid_struct);
        } else {
            rcu_read_unlock();
            return -ESRCH; // No such process
        }
        rcu_read_unlock();

        if (copy_to_user((struct proc_info *)ioctl_param, &info, sizeof(struct proc_info))) {
            return -EFAULT;
        }
    }

    return 0;
}

module_init(procinfo_module_init)
module_exit(procinfo_module_exit)

MODULE_LICENSE("GPL");
MODULE_AUTHOR("hurrhnn");
MODULE_DESCRIPTION("Linux driver for reading process information.");
MODULE_VERSION("0.1");