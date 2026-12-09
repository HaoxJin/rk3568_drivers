KERNEL_DIR := /home/alientek/rk3568_linux_sdk/kernel
CUR_DIR    := $(shell pwd)

obj-m := hello.o

all:
	$(MAKE) -C $(KERNEL_DIR) M=$(CUR_DIR) ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu- modules

clean:
	$(MAKE) -C $(KERNEL_DIR) M=$(CUR_DIR) ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu- clean