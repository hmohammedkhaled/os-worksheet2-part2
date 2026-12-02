#include "drivers/framebuffer.h"
#include "drivers/interrupts.h"
#include "drivers/hardware_interrupt_enabler.h"
#include "drivers/terminal.h"

void kmain(void)
{
    fb_set_color(FB_WHITE, FB_BLACK);
    fb_clear();

    fb_set_color(FB_LIGHT_CYAN, FB_BLUE);
    fb_print("  UWE Operating Systems - MyOS Interactive Shell (Task 3)  \n\n");

    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_print("Welcome to MyOS! Type 'help' to list available commands.\n\n");

    interrupts_install_idt();
    enable_hardware_interrupts();

    terminal_run();
}