
ifneq ($(KERNELRELEASE),)
obj-m := spectre_victim.o
ccflags-y := -DDEBUG
else

KDIR ?= /lib/modules/`uname -r`/build

default:
	make -C $(KDIR) M=$$PWD

clean:
	rm -f *.o *.ko
	rm -f modules.order *.mod.c Module.symvers
	rm -f .*.cmd
	rm -f *.mod
	rm -Rf .tmp_versions

install:
	make -C $(KDIR) M=$$PWD modules_install

endif

