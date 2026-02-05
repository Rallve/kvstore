#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/proc_fs.h>

#define PROCFS_MAX_SIZE 1024 

struct proc_dir_entry *Our_Proc_File;

// Handling of processes reading from the proc file
static ssize_t kvstore_read(struct file *file, char __user *buffer, size_t buffer_length, loff_t *offset) 
{
    char *msg = "Testing reading from /proc/kvstore\n";
    int len = strlen(msg);
    if (*offset >= len) {
        pr_info("End of file\n");
        return 0; // End of file
    } else {
        if (copy_to_user(buffer, msg, len) != 0)
        {
            return -EFAULT;
        }
        *offset += len;
        pr_info("we succeeded\n");
        return len;
    }
}

// Handling of processes writing to the proc file
static ssize_t kvstore_write(struct file *file, const char __user *buffer, size_t len, loff_t *offset) 
{
    int procfs_buffer_size = len;
    char procfs_buffer[PROCFS_MAX_SIZE];

    if (procfs_buffer_size >= PROCFS_MAX_SIZE)  
    {
        procfs_buffer_size = PROCFS_MAX_SIZE - 1;
    }
        

    if (copy_from_user(procfs_buffer, buffer, procfs_buffer_size) != 0)
    {
        return -EFAULT;
    }

    

    pr_info("Received %zu bytes from the user\n", procfs_buffer_size);
    pr_info("Data: %s\n", procfs_buffer);
    

    return procfs_buffer_size;
}


struct proc_ops Our_Proc_Ops = {
    // Define proc file operations here
    .proc_read = kvstore_read,
    .proc_write = kvstore_write,
};

static int init_kvstore(void)
{
    printk(KERN_INFO "KVStore module initialized.\n");

    Our_Proc_File = proc_create("kvstore", 0666, NULL, &Our_Proc_Ops);

    
    return 0;
}

static void cleanup_kvstore(void)
{
    proc_remove(Our_Proc_File);
    printk(KERN_INFO "KVStore module exited.\n");
}

module_init(init_kvstore);
module_exit(cleanup_kvstore);


MODULE_LICENSE("GPL");
MODULE_AUTHOR("Sebastian");
MODULE_DESCRIPTION("A simple key-value store kernel module.");