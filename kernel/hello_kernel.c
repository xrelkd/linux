#include <linux/kernel.h>
#include <linux/syscalls.h>
#include <linux/uaccess.h> // for copy_from_user

SYSCALL_DEFINE1(hello_kernel, const char __user *, msg)
{
    char buf[64];
    long n;

    // copy string from User space to Kernel space
    n = copy_from_user(buf, msg, sizeof(buf) - 1);
    if (n) {
        return -EFAULT;
    }

    buf[63] = '\0';
    printk(KERN_INFO "Kernel says: Received message: %s\n", buf);

    return 0;
}
