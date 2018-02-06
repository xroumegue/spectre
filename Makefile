.DEFAULT_GOAL := all

CFLAGS=-O0
spectre: src/spectre.o
	$(CC) -o $@ $<

.PHONY: clean
clean: modules_clean
	rm -f spectre src/spectre.o

ARCH ?=
CROSS_COMPILE ?=
KDIR ?= /lib/modules/`uname -r`/build

.PHONY: modules
modules:
	make -C victim ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) KDIR=$(KDIR)

.PHONY: modules_clean
modules_clean:
	make -C victim clean

.PHONY: all
all: spectre modules