#include "drivers/framebuffer.h"
#include "drivers/interrupts.h"
#include "drivers/hardware_interrupt_enabler.h"

void kmain(void)
{
    fb_set_color(FB_WHITE, FB_BLACK);
    fb_clear();

    fb_set_color(FB_LIGHT_CYAN, FB_BLUE);
    fb_print("  UWE Operating Systems - Worksheet 2 Part 2 (Task 1: Keyboard IRQ)  \n\n");

    fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
    fb_print("IDT installed and IRQ1 enabled. Start typing below:\n\n");

    fb_set_color(FB_WHITE, FB_BLACK);

    interrupts_install_idt();
    enable_hardware_interrupts();

    for (;;) {
        __asm__ __volatile__("hlt");
    }
}