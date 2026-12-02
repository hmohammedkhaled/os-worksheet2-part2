# UFCFWK-15-2 Operating Systems — Worksheet 2 (Part 2): Inputs & Interrupts

A bare-metal 32-bit x86 kernel extending the VGA framebuffer driver from Part 1 with Programmable Interrupt Controller (PIC) remapping, an Interrupt Descriptor Table (IDT), hardware keyboard interrupt handling (IRQ1), a circular input buffer, and an interactive command shell.

## Repository Structure

```text
os-worksheet2-part2/
├── drivers/
│   ├── framebuffer.c / .h                 # 80x25 VGA text-mode framebuffer driver
│   ├── hardware_interrupt_enabler.asm / .h# sti / cli interrupt control wrappers
│   ├── interrupt_asm.asm                  # Common IRQ stub & ISR 33 entry point
│   ├── interrupt_handlers.asm             # lidt assembly wrapper
│   ├── interrupts.c / .h                  # IDT setup & keyboard interrupt dispatcher
│   ├── io.asm / .h                        # x86 port I/O (inb / outb)
│   ├── keyboard.c / .h                    # PS/2 scan code reader & US QWERTY mapper
│   ├── pic.c / .h                         # 8259 PIC remapping & EOI acknowledgment
│   └── types.h                            # Fixed-width integer type definitions
├── images/
│   └── task1.png                          # Task 1 verification screenshot
├── iso/
│   └── boot/grub/                         # GRUB stage2 bootloader & menu.lst
├── source/
│   ├── kmain.c                            # Kernel entry point
│   ├── link.ld                            # Linker script (1 MB load address)
│   └── loader.asm                         # Multiboot header & 4 KB kernel stack
└── Makefile                               # Build and QEMU curses automation
```

---

## Tasks & Implementation

### Task 1: Interrupt Handling & Live Keyboard Echo (20%)
* **8259 PIC Remapping (`drivers/pic.c` & `drivers/pic.h`):** Remapped Master and Slave PIC vectors to IDT offsets `0x20` and `0x28` so hardware IRQs do not conflict with CPU exceptions, masking all lines except IRQ1 (`0xFD`) and sending End-of-Interrupt (`0x20`) signals after handling each keystroke.
* **IDT & Assembly ISR Stubs (`drivers/interrupts.c`, `drivers/interrupt_asm.asm`, `drivers/interrupt_handlers.asm`):** Populated a 256-entry 32-bit Interrupt Descriptor Table, registered `interrupt_handler_33` as a 32-bit interrupt gate (`0x8E`), loaded `IDTR` via `lidt`, and enabled hardware interrupts with `sti`.
* **PS/2 Scan Code Decoding (`drivers/keyboard.c` & `drivers/keyboard.h`):** Read make/break scan codes from data port `0x60` whenever status port `0x64` indicates data is ready, filtered out key-release codes (`bit 7`), mapped US QWERTY keys to ASCII, and rendered characters—including `\b` (backspace) and `\n` (newline)—directly to the framebuffer.

```c
case INTERRUPTS_KEYBOARD:
    while (inb(0x64) & 1) {
        input = keyboard_read_scan_code();

        if (!(input & 0x80) && input <= KEYBOARD_MAX_ASCII) {
            ascii = keyboard_scan_code_to_ascii(input);
            if (ascii != 0) {
                fb_write_char(ascii);
            }
        }
    }
    pic_acknowledge(interrupt);
    break;
```

![Task 1 Keyboard IRQ Verification](images/task1.png)

---

## Build & Verification

1. **Compile `kernel.elf`, package `os.iso`, and launch QEMU in curses mode:**
   ```bash
   make clean && make run
   ```
   *(To exit QEMU cleanly, open a second terminal tab, run `telnet localhost 45832`, and enter `quit` at the `(qemu)` prompt.)*

2. **Clean build artifacts:**
   ```bash
   make clean
   ```