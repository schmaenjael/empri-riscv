# Minimal build for empri-riscv
# Based on https://github.com/mit-pdos/xv6-riscv

# Source folder of the kernel.
K = src/kernel

# Build output goes into B, never into the source folders.
# =!> make B=/tmp/empri-build
B ?= build

# Object files and the kernel image.
BK     = $B/kernel
KERNEL = $B/kernel.elf

OBJS = \
	$(BK)/entry.o \
	$(BK)/start.o \
	$(BK)/main.o \
	$(BK)/spinlock.o \
	$(BK)/proc.o \
	$(BK)/drivers/uart16550.o \
	$(BK)/platform/qemu_vm.o \
	$(BK)/console.o \


# Prefix of the cross toolchain
# =!> make TOOLPREFIX=riscv64-unknown-elf-
TOOLPREFIX ?= riscv64-linux-gnu-

CC      = $(TOOLPREFIX)gcc
LD      = $(TOOLPREFIX)ld
OBJDUMP = $(TOOLPREFIX)objdump
QEMU    = qemu-system-riscv64

# Compiler flags.
CFLAGS  = -Wall -Werror -Wswitch-enum -std=c23 -O -ggdb -gdwarf-2 -fno-omit-frame-pointer
# 64-bit RISC-V, medany
CFLAGS += -march=rv64gc -mcmodel=medany
# no stdlib
CFLAGS += -ffreestanding -nostdlib -fno-builtin
# disable security features
CFLAGS += -fno-common -fno-stack-protector -fno-pie
# -MD writes a .d file per object file.
CFLAGS += -MD
CFLAGS += -I includes

LDFLAGS = -z max-page-size=4096

# Number of CPUs (harts).
# =!> make qemu CPUS=3
CPUS ?= 1

QEMUOPTS = -machine virt -bios none -kernel $(KERNEL) -m 128M -smp $(CPUS) -nographic

# ---------------------------------------------------------------------
# 2. Rules
#    target: prerequisites
#    <TAB>command
#    $@ = the target, $< = the first prerequisite, $^ = all prerequisites
# ---------------------------------------------------------------------

# The first target is the default target of a plain "make".
$(KERNEL): $(OBJS) $K/kernel.ld
	$(LD) $(LDFLAGS) -T $K/kernel.ld -o $@ $(OBJS)
	$(OBJDUMP) -S $@ > $B/kernel.asm

# Compile a C file to an object file.
# $(@D) is the folder part of the target, for example build/kernel/drivers.
# "mkdir -p" creates it, also for subfolders such as drivers/.
$(BK)/%.o: $K/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c -o $@ $<

# Assemble an assembly file. Capital .S means: run the C preprocessor first.
$(BK)/%.o: $K/%.S
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c -o $@ $<

# Rebuild an object file when one of its headers changes.
# -MD writes each .d file next to its .o file.
# The "-" ignores missing files on the first build.
-include $(OBJS:.o=.d)

# Start the kernel in QEMU. To exit QEMU, press Ctrl-a, then x.
qemu: $(KERNEL)
	$(QEMU) $(QEMUOPTS)

# Start QEMU and wait for GDB. In a second terminal, run the command it prints.
GDBPORT = $(shell expr `id -u` % 5000 + 25000)
qemu-gdb: $(KERNEL)
	@echo "*** In another terminal: gdb-multiarch $(KERNEL) -ex 'target remote :$(GDBPORT)'"
	$(QEMU) $(QEMUOPTS) -S -gdb tcp::$(GDBPORT)

clean:
	rm -rf $B

# These targets are names of actions, not names of files.
.PHONY: qemu qemu-gdb clean
