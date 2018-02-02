
ifneq ($(KERNELRELEASE),)
obj-m := spectre_victim.o
ccflags-y := -DDEBUG
else

KDIR ?= /lib/modules/`uname -r`/build
ARCH ?=
CROSS_COMPILE ?=

default:
	make -C $(KDIR) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) M=$$PWD

clean:
	rm -f *.o *.ko
	rm -f modules.order *.mod.c Module.symvers
	rm -f .*.cmd
	rm -f *.mod
	rm -Rf .tmp_versions

install:
	make -C $(KDIR) M=$$PWD modules_install

endif

