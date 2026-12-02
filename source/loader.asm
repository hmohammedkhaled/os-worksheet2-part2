global loader                   ; the entry symbol for ELF
extern kmain                    ; C kernel entry function in kmain.c

MAGIC_NUMBER equ 0x1BADB002     ; multiboot magic number
FLAGS        equ 0x0            ; multiboot flags
CHECKSUM     equ -MAGIC_NUMBER  ; checksum (magic + flags + checksum = 0)
KERNEL_STACK_SIZE equ 4096      ; 4 KB stack size in bytes

section .bss
align 4                         ; align stack on a 4-byte boundary
kernel_stack:
    resb KERNEL_STACK_SIZE      ; reserve 4096 bytes for the kernel stack

section .text
align 4                         ; Multiboot header must be 4-byte aligned
    dd MAGIC_NUMBER
    dd FLAGS
    dd CHECKSUM

loader:
    mov esp, kernel_stack + KERNEL_STACK_SIZE   ; point esp to top of stack
    call kmain                                  ; transfer control to C kernel

.loop:
    jmp .loop                                   ; loop forever after kmain returns