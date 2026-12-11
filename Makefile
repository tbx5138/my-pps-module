obj-m += pps_unlock.o

all:
	$(MAKE) -C $(KDIR) ARCH=arm64 LLVM=1 M=$(PWD) modules
