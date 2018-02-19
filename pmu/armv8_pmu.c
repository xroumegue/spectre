#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/smp.h>

#define DRIVER_NAME "armv8_pmu"

#if !defined(__aarch64__)
#error Module can only be compiled on ARM V8 machines.
#endif

static void
enable_cpu_counters(void* data)
{
  int junk;
  pr_info(": enabling ARMv8 PMU counters CPU #%d", smp_processor_id());

  /*
   * sctrl el1
   */
  asm volatile("mrs %0, sctlr_el1" : "=r"(junk));
  pr_info("sctlr_el1: %x\n", junk);

  /*
   * PMU ctrl el0
   */
  asm volatile("mrs %0, pmcr_el0" : "=r"(junk));
  pr_info("pmcr_el0: %x\n", junk);
  junk |= 1;
  asm volatile("msr pmcr_el0, %0":: "r"(junk));
  asm volatile("mrs %0, pmcr_el0" : "=r"(junk));
  pr_info("pmcr_el0: %x\n", junk);
  junk = (1 << 31);
  asm volatile("msr pmcntenset_el0, %0":: "r"(junk));
  // Enable user mode access
  // Read it
  asm volatile("mrs %0, pmuserenr_el0" : "=r"(junk));
  pr_info("pmuserenr_el0: %x\n", junk);

  asm volatile("msr pmuserenr_el0, %0" :: "r"(0xf));

}

static void
disable_cpu_counters(void* data)
{
  pr_info(": disabling ARM PMU counters on CPU #%d", smp_processor_id());

  // Enable user mode access
  asm volatile("msr pmuserenr_el0, %0" :: "r"(0x0));
}

static int __init
armv8_pmu_init(void)
{
  on_each_cpu(enable_cpu_counters, NULL, 1);
  pr_info(" initialized");

  return (0);
}

static void __exit
armv8_pmu_exit(void)
{
  on_each_cpu(disable_cpu_counters, NULL, 1);
  pr_info(" unloaded");
}

MODULE_AUTHOR("Xavier Roumegue <xroumegue@gmail.com>");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Enable ARMv8 PMU counters access from userspace");
MODULE_VERSION("0.1");

module_init(armv8_pmu_init);
module_exit(armv8_pmu_exit);
