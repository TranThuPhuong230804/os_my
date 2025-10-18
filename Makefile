# ===== Toolchains =====
AS_NASM := nasm          # cho .asm (NASM)
AS_GAS  := gcc           # cho .s (GAS, AT&T) — giữ nếu sau này có file .s
CC      := gcc
LD      := ld

# ===== Dirs =====
SRCDIR   := src
INCDIR   := include
BUILDDIR := build

# ===== Sources =====
C_SOURCES          := $(wildcard $(SRCDIR)/*.c) kernel.c
ASM_GAS_SOURCES    := $(wildcard *.s)                 # (nếu có .s ở root)
ASM_NASM_SRC_ROOT  := $(wildcard *.asm)               # ví dụ: boot.asm ở root
ASM_NASM_SRC_SRC   := $(wildcard $(SRCDIR)/*.asm)     # ví dụ: idt.asm, isr.asm

# ===== Objects =====
C_OBJS             := $(patsubst %.c,             $(BUILDDIR)/%.o, $(notdir $(C_SOURCES)))
ASM_GAS_OBJS       := $(patsubst %.s,             $(BUILDDIR)/%.o, $(notdir $(ASM_GAS_SOURCES)))
ASM_NASM_OBJS_ROOT := $(patsubst %.asm,           $(BUILDDIR)/%.o, $(notdir $(ASM_NASM_SRC_ROOT)))
ASM_NASM_OBJS_SRC  := $(patsubst $(SRCDIR)/%.asm, $(BUILDDIR)/%.o, $(ASM_NASM_SRC_SRC))
OBJS               := $(ASM_GAS_OBJS) $(ASM_NASM_OBJS_ROOT) $(ASM_NASM_OBJS_SRC) $(C_OBJS)

# ===== Target =====
TARGET := $(BUILDDIR)/myos.bin

# ===== Flags =====
ASFLAGS_NASM := -f elf32
ASFLAGS_GAS  := -m32 -c
CFLAGS  := -m32 -I$(INCDIR) -ffreestanding -fno-pic -fno-builtin -fno-stack-protector \
           -O2 -Wall -Wextra -c
LDFLAGS := -m elf_i386 -T linker.ld -nostdlib

# ===== Phony =====
.PHONY: all run clean

# ===== Default =====
all: $(BUILDDIR) $(TARGET)

# ===== Link =====
$(TARGET): | $(BUILDDIR)
$(TARGET): $(OBJS)
	$(LD) $(LDFLAGS) -o $(TARGET) $(OBJS)

# ===== Build dir =====
$(BUILDDIR):
	mkdir -p $(BUILDDIR)

# ===== Compile C (kernel.c ở root) =====
$(BUILDDIR)/kernel.o: kernel.c | $(BUILDDIR)
	$(CC) $(CFLAGS) $< -o $@

# ===== Compile C (src/*.c) =====
$(BUILDDIR)/%.o: $(SRCDIR)/%.c | $(BUILDDIR)
	$(CC) $(CFLAGS) $< -o $@

# ===== Assemble GAS .s (root) =====
$(BUILDDIR)/%.o: %.s | $(BUILDDIR)
	$(AS_GAS) $(ASFLAGS_GAS) $< -o $@

# ===== Assemble NASM .asm (root) =====
$(BUILDDIR)/%.o: %.asm | $(BUILDDIR)
	$(AS_NASM) $(ASFLAGS_NASM) $< -o $@

# ===== Assemble NASM .asm (src/*.asm) =====
$(BUILDDIR)/%.o: $(SRCDIR)/%.asm | $(BUILDDIR)
	$(AS_NASM) $(ASFLAGS_NASM) $< -o $@

# ===== Run in QEMU =====
run: $(TARGET)
	qemu-system-i386 -kernel $(TARGET) -smp 4 -m 512M

# ===== Clean =====
clean:
	rm -rf $(BUILDDIR)
