
ifneq ($(KERNELRELEASE),)
obj-m := spectre_victim.o
ccflags-y := -DDEBUG

ifeq ($(MITIGATION),1)
$(info Using kernel barrier implementation as counter measure)
ccflags-y := -DMITIGATION_BUILTIN_LOAD_NO_SPECULATE
endif
else

KDIR ?= /lib/modules/`uname -r`/build
ARCH ?=
CROSS_COMPILE ?=
INSTALL_MOD_PATH ?=

default:
	make -C $(KDIR) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) M=$$PWD

clean:
	rm -f *.o *.ko
	rm -f modules.order *.mod.c Module.symvers
	rm -f .*.cmd
	rm -f *.mod
	rm -Rf .tmp_versions

install:
	make -C $(KDIR) ARCH=$(ARCH) INSTALL_MOD_PATH=$(INSTALL_MOD_PATH) M=$$PWD modules_install

endif

