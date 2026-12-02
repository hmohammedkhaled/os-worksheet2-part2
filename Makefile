ASM = nasm
ASMFLAGS = -f elf
CC = gcc
CFLAGS = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
         -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -I. -c
LD = ld
LDFLAGS = -T ./source/link.ld -melf_i386

OBJECTS = source/loader.o \
          source/kmain.o \
          drivers/io.o \
          drivers/framebuffer.o \
          drivers/pic.o \
          drivers/interrupt_handlers.o \
          drivers/interrupt_asm.o \
          drivers/hardware_interrupt_enabler.o \
          drivers/interrupts.o \
          drivers/keyboard.o \
          drivers/terminal.o

all: os.iso

%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

%.o: %.asm
	$(ASM) $(ASMFLAGS) $< -o $@

kernel.elf: $(OBJECTS)
	$(LD) $(LDFLAGS) $(OBJECTS) -o kernel.elf

os.iso: kernel.elf
	cp kernel.elf iso/boot/kernel.elf
	genisoimage -R \
		-b boot/grub/stage2_eltorito \
		-no-emul-boot \
		-boot-load-size 4 \
		-A os \
		-input-charset utf8 \
		-quiet \
		-boot-info-table \
		-o os.iso \
		iso

run: os.iso
	qemu-system-i386 -display curses -monitor telnet::45832,server,nowait -serial mon:stdio -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

clean:
	rm -f source/*.o drivers/*.o kernel.elf iso/boot/kernel.elf os.iso logQ.txt

.PHONY: all run clean