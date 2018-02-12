/* A lot of inspiration coming from
 * samples/kobject/kobject-example.c
 */
#include <linux/kobject.h>
#include <linux/mm.h>
#include <linux/memory.h>
#include <linux/module.h>
#include <linux/jiffies.h>
#include <linux/sysfs.h>
#include <linux/mutex.h>
#include <linux/miscdevice.h>
#include <linux/fs.h>
#include <linux/slab.h>
#include <asm/cacheflush.h>

#define ARRAY1_SIZE_OFFSET 0
#define ARRAY1_OFFSET 512
#define OFFSET_OFFSET 1024
#define ARRAY2_OFFSET 4096
#define ARRAY2_CHAR_SIZE 512
#define ARRAY2_SIZE (256 * ARRAY2_CHAR_SIZE)
#define FILE_SIZE (ARRAY2_SIZE + ARRAY2_OFFSET)

static uint8_t *file_map;
static uint32_t *array1_size;
static unsigned long *offset;
static uint8_t *array1;
static uint8_t *array2;

static const uint8_t array1_rom[160] = {
  1,
  2,
  3,
  4,
  5,
  6,
  7,
  8,
  9,
  10,
  11,
  12,
  13,
  14,
  15,
  16
};

static uint8_t padding[4096] = {0};
static char *secret = "The quick brown fox jumps over the lazy dog.";

static uint8_t temp = 0; /* Used so compiler won’t optimize out victim_function() */
#ifdef MITIGATION_BUILTIN_LOAD_NO_SPECULATE
#include <asm/barrier.h>
static noinline void victim_function(unsigned long x) {
    uint8_t safe_ptr = 0;
    uint8_t *ptr = nospec_array_ptr(array1, x, *array1_size);
    if (ptr == NULL)
        ptr = &safe_ptr;
    temp &= array2[*ptr * ARRAY2_CHAR_SIZE];
}

#else
static noinline void victim_function(unsigned long x) {
  if (x < *array1_size) {
      temp &= array2[array1[x] * ARRAY2_CHAR_SIZE];
  }
}
#endif

static inline unsigned long get_malicious(void)
{
    return (unsigned long) (secret - (char *) array1);
}

static int init_device_map(void)
{
    file_map = kmalloc(FILE_SIZE , GFP_KERNEL);
    if (!file_map) {
        pr_err("Error while requesting device memory\n");
        return -ENOMEM;
    }
    array1_size = (unsigned int *)&file_map[ARRAY1_SIZE_OFFSET];
    array1 = &file_map[ARRAY1_OFFSET];
    array2 = &file_map[ARRAY2_OFFSET];
    offset = (unsigned long *)&file_map[OFFSET_OFFSET];

    memcpy(array1, array1_rom, sizeof(array1_rom));
    *array1_size = 16;

    return 0;
}

/* gadget */
static ssize_t gadget_show(struct kobject *kobj, struct kobj_attribute *attr,
			 char *buf)
{
    victim_function(*offset);
	return snprintf(buf, 4096, "%lx\n", *offset);
}

static struct kobj_attribute gadget_attribute =
	__ATTR_RO(gadget);

/* secret */
static ssize_t secret_show(struct kobject *kobj, struct kobj_attribute *attr,
		      char *buf)
{
	return snprintf(buf, 4096, "%lx %s\n", get_malicious(), secret);
}

static struct kobj_attribute secret_attribute =
	__ATTR_RO(secret);

static struct attribute *attrs[] = {
	&secret_attribute.attr,
	&gadget_attribute.attr,
	NULL,
};

static struct attribute_group attr_group = {
	.attrs = attrs,
};

static struct kobject *victim_kobj;

int spectre_mmap(struct file *file, struct vm_area_struct *vma)
{
	unsigned long size = vma->vm_end - vma->vm_start;
    unsigned long addr, pfn;
    addr = vma->vm_start;
    pfn = PFN_DOWN(__pa(file_map));

    pr_debug("%s: mapping addr %lx to pfn %lx, size %lx\n,",
        __func__, addr, pfn, size);
    if (size != FILE_SIZE) {
        return -EINVAL;
    }
    if (remap_pfn_range(vma,
            addr,
            pfn,
            size,
            vma->vm_page_prot)) {
        return -EAGAIN;
    }
    return 0;
}

static const struct file_operations spectre_fops = {
	.owner		= THIS_MODULE,
    .mmap       = spectre_mmap,
};
static struct miscdevice spectre_miscdev = {
	.name	= "spectre",
	.fops	= &spectre_fops,
	.minor	= MISC_DYNAMIC_MINOR,
};

static int __init victim_init(void)
{
	int ret;

	pr_debug("Spectre is there..AHAHAH..be scared!\n");
    ret = init_device_map();
    if (ret) {
        return -ENOMEM;
    }

	pr_debug("Spectre layout: arra1_sz: %p, array1: %p, leak: %p, padding: %p, secret: %p\n",
        array1_size, array1, array2, padding, secret);
	pr_debug("The secret is ...:%lx, %s!\n", get_malicious(), secret);

	victim_kobj = kobject_create_and_add("spectre", kernel_kobj);
	if (!victim_kobj)
        goto err_kobj;

	ret = sysfs_create_group(victim_kobj, &attr_group);
	if (ret)
        goto err_sysfs;

	return misc_register(&spectre_miscdev);

err_sysfs:
    kobject_put(victim_kobj);
err_kobj:
    kfree(file_map);

    return -ENOMEM;
}

static void __exit victim_exit(void)
{
	pr_debug("Spectre is leaving!\n");

    kfree(file_map);

	kobject_put(victim_kobj);

	misc_deregister(&spectre_miscdev);
}

module_init(victim_init);
module_exit(victim_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Spectre victim gadget");
