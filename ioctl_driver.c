
#include <linux/module.h>
#include <linux/ioctl.h>

#define MY_DEVICE "otp_driver"
static int major_num;

#define MAGIC 'k'
#define IOCTL_WRITE _IOW(MAGIC,1,int)
#define IOCTL_READ _IOR(MAGIC,2,int)

int kernel_buffer = 0; //kernel_buffer

static int my_ioctl(struct file *file_descriptor , unsigned int cmd , unsigned long arg ){

    switch(cmd){

        case IOCTL_READ:
            if (copy_to_user( &kernel_buffer, (int*) arg, sizeof(int))){
                //copy_to_user(source pointer, destination source, size)
                return -EFAULT;
            }
            break;

        case IOCTL_WRITE:
            if (copy_from_user((int*) arg, &kernel_buffer,sizeof(int))){
                //copy_from_user(source,destination,sizetocopy)
                return -EFAULT;
            }
            break;
        
    }
}

static struct file_operations fops{
    .owner = THIS_MODULE
    .ioctl = my_ioctl
}
static int __init my_init(void){

    major_num = register_chrdev(0,MY_DEVICE,&fops);
    printf("major number is %d", major_num);
}

static void __exit my_exit(void){
    unregister_chrdev(major_num, MY_DEVICE);
}

module_init(my_init);
module_exit(my_exit);


