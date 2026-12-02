#include "drivers/framebuffer.h"
#include "drivers/interrupts.h"
#include "drivers/hardware_interrupt_enabler.h"
#include "drivers/keyboard.h"

void kmain(void)
{
    char line[128];
    u32int len;

    fb_set_color(FB_WHITE, FB_BLACK);
    fb_clear();

    fb_set_color(FB_LIGHT_CYAN, FB_BLUE);
    fb_print("  UWE Operating Systems - Worksheet 2 Part 2 (Task 2: Input Buffer)  \n\n");

    fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
    fb_print("Circular buffer active (getc & readline). Test typing and Backspace:\n\n");

    interrupts_install_idt();
    enable_hardware_interrupts();

    while (1) {
        fb_set_color(FB_LIGHT_BROWN, FB_BLACK);
        fb_print("input> ");
        fb_set_color(FB_WHITE, FB_BLACK);

        len = readline(line, sizeof(line));

        fb_set_color(FB_LIGHT_GREY, FB_BLACK);
        fb_print("Read (");
        fb_print_dec((int)len);
        fb_print(" chars): ");
        fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
        fb_print(line);
        fb_print("\n\n");
    }
}