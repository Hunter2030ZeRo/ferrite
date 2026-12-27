KERNELRELEASE ?= $(shell uname -r)
KDIR ?= /lib/modules/$(KERNELRELEASE)/build

ifneq ($(shell grep -s '^CONFIG_CC_IS_CLANG=y' $(KDIR)/include/config/auto.conf),)
LLVM ?= 1
export LLVM
endif

.PHONY: all modules clean
all: modules

modules clean:
	$(MAKE) -C "$(KDIR)" M="$(CURDIR)" $@