.DEFAULT_GOAL := all

CFLAGS= -fno-strict-overflow -Iinclude

ifdef MITIGATION
CFLAGS += -DMITIGATION_BUILTIN_LOAD_NO_SPECULATE
endif

src/spectre.o: src/spectre.c
	$(CC) -O0 $(CFLAGS) -c -o $@ $<

src/victim_function.o: src/victim_function.c
	$(CC) -Os $(CFLAGS) -c -o $@ $<

spectre: src/spectre.o src/victim_function.o
	$(CC) -o $@ $^

.PHONY: clean
clean: modules_clean
	rm -f spectre src/*.o

ARCH ?=
CROSS_COMPILE ?=
KDIR ?= /lib/modules/`uname -r`/build
INSTALL_MOD_PATH ?=

.PHONY: modules
modules:
	make -C victim MITIGATION=$(MITIGATION) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) KDIR=$(KDIR)

.PHONY: modules_clean
modules_clean:
	make -C victim clean

.PHONY: modules_install
modules_install:
	make -C victim MITIGATION=$(MITIGATION) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) KDIR=$(KDIR) INSTALL_MOD_PATH=$(INSTALL_MOD_PATH) install

.PHONY: all
all: spectre modules