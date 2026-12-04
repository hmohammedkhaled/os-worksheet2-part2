# UFCFWK-15-2 Operating Systems — Worksheet 2 (Part 2): Inputs & Interrupts

A 32-bit x86 metal kernel which builds on the VGA frame buffer code from Part 1 by also implementing PIC re-mapping, an IDT, keyboard (IRQ1) interrupt support, a ring buffer and a command line interface.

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
│   ├── keyboard.c / .h                    # PS/2 scan code reader & circular input buffer
│   ├── pic.c / .h                         # 8259 PIC remapping & EOI acknowledgment
│   ├── types.h                            # Fixed-width integer type definitions
│   └── terminal.c / .h                    # Interactive myos> command shell
├── images/
│   ├── task1.png                          # Task 1 keyboard IRQ verification screenshot
│   ├── task2.png                          # Task 2 circular input buffer screenshot
│   └── task3.png                          # Task 3 shell verification screenshot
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
PIC Redirection (drivers/pic.c and drivers/pic.h)
The Master and Slave PICs were redirected to interrupt table addresses 0x20 and 0x28 so that hardware and CPU interrupts could be distinguished. All PIC interrupt lines were masked, except for IRQ1 (0xFD). Following each key press, End-of-Interrupt (0x20) was generated.
IDT and Assembly Interrupt Service Routines (drivers/interrupts.c, drivers/interrupt_asm.asm and drivers/interrupt_handlers.asm)
A 256-element 32-bit Interrupt Descriptor Table was constructed. The function ‘interrupt_handler_33’ was then added to the IDT as a 32-bit interrupt gate (0x8E). Finally, the IDTR was initialised using lidt and the CPU was then allowed to receive hardware interrupts by executing sti.
PS/2 Scan Code Translation (drivers/keyboard.c and drivers/keyboard.h)
Whilst the keyboard’s status port (0x64) indicated that data was available, make/break scan codes were retrieved from the keyboard’s data port (0x60). Key release scan codes (where bit 7 was set) were ignored. US QWERTY keyboard scan codes were translated to ASCII. Characters, including backspace (\b) and newline (\n), were then immediately output to the framebuffer.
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

### Task 2: Circular Input Buffer API (`getc` & `readline`) (20%)
Interrupt Safe Buffer (drivers/keyboard.c and drivers/keyboard.h)
A 256 byte circular buffer (input_buffer) was introduced, along with read and write indexes. When the buffer becomes full, extra bytes are discarded to avoid overflow. This was used as an alternative to screen printing within ISRs.
getc()
The hardware’s interrupts are masked and unmasked (cli/sti) during getc() so as to avoid race conditions with IRQ1. On an empty buffer, 0 is returned in a controlled manner.
readline()
Whilst in an ‘hlt’ state, the CPU polls getc(). As well as repeating getc(), it also outputs visual feedback for readable input. Backspace (\b) is dealt with safely so as not to remove prompt information. An upper limit of max_len - 1 is strictly observed. Finally, the buffer is null terminated on encountering a newline character (\n).

```c
char getc(void)
{
    char c;

    disable_hardware_interrupts();
    if (buffer_count == 0) {
        enable_hardware_interrupts();
        return 0;
    }

    c = (char)input_buffer[read_idx];
    read_idx = (read_idx + 1) % INPUT_BUFFER_SIZE;
    buffer_count--;
    enable_hardware_interrupts();

    return c;
}
```

![Task 2 Input Buffer Verification](images/task2.png)

### Task 3: Interactive `myos>` Command Shell (40%)
Command Table and Dispatcher (drivers/terminal.c / drivers/terminal.h)
A command table was created to translate command strings including help, echo, clear, version and shutdown into function pointers (`void (function)(char args)`).
Input Handling and Validation
User input is obtained using readline(). Leading spaces are removed and blank lines are ignored. The first word is taken as a command and the rest as arguments. An appropriate error message is displayed if the command is not recognised.
Built In Commands
Commands include help (displays a list of commands), echo [text] (outputs arguments), clear (cleans the VGA frame buffer), version (outputs kernel build information) and shutdown (turns off interrupts and then stops the CPU in an orderly manner).
```c
for (i = 0; i < COMMAND_COUNT; i++) {
    if (str_cmp(cmd, command_table[i].name) == 0) {
        command_table[i].function(args);
        return;
    }
}
```

![Task 3 Shell Verification](images/task3.png)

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
