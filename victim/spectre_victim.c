/* A lot of inspiration coming from
 * samples/kobject/kobject-example.c
 */
#include <linux/kobject.h>
#include <linux/module.h>
#include <linux/jiffies.h>
#include <linux/sysfs.h>
#include <linux/mutex.h>

#define VICTIM_MAX_SZ 128

static char secret[VICTIM_MAX_SZ] = "The quick brown fox jumps over the lazy dog.";

module_param_string(id, secret, VICTIM_MAX_SZ, 0);
MODULE_PARM_DESC(id, "Spectre victim function");

/* victim */
static ssize_t victim_store(struct kobject *kobj, struct kobj_attribute *attr,
			 const char *buf, size_t count)
{
    unsigned long offset;
    int ret;
    dump_stack();
    ret = kstrtoul(buf, 0, &offset);
    if (ret)
        return ret;
    pr_debug("spectre: Using %lu as offset\n", offset);

	return count;
}

static struct kobj_attribute victim_attribute =
	__ATTR_WO(victim);

/* secret */
static ssize_t secret_show(struct kobject *kobj, struct kobj_attribute *attr,
		      char *buf)
{
	return snprintf(buf, VICTIM_MAX_SZ, "%p %s\n", secret, secret);
}

static struct kobj_attribute secret_attribute =
	__ATTR_RO(secret);

static struct attribute *attrs[] = {
	&secret_attribute.attr,
	&victim_attribute.attr,
	NULL,
};

static struct attribute_group attr_group = {
	.attrs = attrs,
};

static struct kobject *victim_kobj;

static int __init victim_init(void)
{
	int ret;

	pr_debug("Spectre is there..AHAHAH..be scared!\n");
	pr_debug("The secret is ...:%p, %s!\n", secret, secret);

	victim_kobj = kobject_create_and_add("spectre", kernel_kobj);
	if (!victim_kobj)
		return -ENOMEM;

	ret = sysfs_create_group(victim_kobj, &attr_group);
	if (ret)
		kobject_put(victim_kobj);

	return ret;
}

static void __exit victim_exit(void)
{
	pr_debug("Spectre is leaving!\n");

	kobject_put(victim_kobj);
}

module_init(victim_init);
module_exit(victim_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Spectre victim gadget");
