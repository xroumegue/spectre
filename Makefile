.DEFAULT_GOAL := all


LDFLAGS=
CFLAGS= -fno-strict-overflow -Iinclude -D_GNU_SOURCE -fPIE

ifeq ($(COUNTER),HW)
  CFLAGS += -DUSE_CPU_COUNTER
  $(info Using HW cpu counter for timing measurements)
else ifeq ($(COUNTER),THREAD)
  CFLAGS += -DUSE_THREAD_COUNTER
  LDFLAGS += -lpthread
  $(info Using counting thread for timing measurements)
else ifeq ($(COUNTER),POSIX)
  CFLAGS += -DUSE_POSIX_COUNTER
  LDFLAGS += -lrt
  $(info Using POSIX clock_gettime for timing measurements)
else
 CFLAGS += -DUSE_CPU_COUNTER
 $(info Falback: Using HW cpu counter for timing measurements)
endif

ifdef MITIGATION
CFLAGS += -DMITIGATION_BUILTIN_LOAD_NO_SPECULATE
endif

ifeq ($(ARCH), arm)
   CFLAGS += -marm
endif

CFLAGS_VICTIM= -Os

src/spectre.o: src/spectre.c
	$(CC) -O0 $(CFLAGS) -c -o $@ $<

src/victim_function.o: src/victim_function.c
	$(CC) $(CFLAGS_VICTIM) $(CFLAGS) -c -o $@ $<

spectre: src/spectre.o src/victim_function.o
	$(CC) $(LDFLAGS) -o $@ $^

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