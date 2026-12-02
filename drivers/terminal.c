#include "drivers/terminal.h"
#include "drivers/framebuffer.h"
#include "drivers/keyboard.h"
#include "drivers/hardware_interrupt_enabler.h"
#include "drivers/types.h"

#define CMD_BUFFER_SIZE 128

struct command {
    const char *name;
    const char *description;
    void (*function)(char *args);
};

static int str_cmp(const char *s1, const char *s2)
{
    while (*s1 != '\0' && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return (unsigned char)*s1 - (unsigned char)*s2;
}

static char *skip_spaces(char *str)
{
    while (*str == ' ' || *str == '\t') {
        str++;
    }
    return str;
}

static void cmd_echo(char *args)
{
    fb_set_color(FB_WHITE, FB_BLACK);
    fb_print(args);
    fb_print("\n");
}

static void cmd_clear(char *args)
{
    (void)args;
    fb_clear();
}

static void cmd_help(char *args)
{
    (void)args;
    fb_set_color(FB_LIGHT_CYAN, FB_BLACK);
    fb_print("Available commands:\n");
    fb_set_color(FB_WHITE, FB_BLACK);
    fb_print("  help         - Show this list of commands\n");
    fb_print("  echo [text]  - Display the provided text\n");
    fb_print("  clear        - Clear the terminal screen\n");
    fb_print("  version      - Display OS version information\n");
    fb_print("  shutdown     - Halt the system safely\n");
}

static void cmd_version(char *args)
{
    (void)args;
    fb_set_color(FB_LIGHT_BROWN, FB_BLACK);
    fb_print("MyOS v1.0 (32-bit x86 Freestanding Kernel - UWE UFCFWK-15-2)\n");
}

static void cmd_shutdown(char *args)
{
    (void)args;
    fb_set_color(FB_LIGHT_RED, FB_BLACK);
    fb_print("Shutting down MyOS... CPU halted.\n");
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_print("You may now close QEMU via Telnet monitor ('quit').\n");

    disable_hardware_interrupts();
    for (;;) {
        __asm__ __volatile__("hlt");
    }
}

static const struct command command_table[] = {
    { "help",     "Show available commands",    cmd_help     },
    { "echo",     "Display the provided text",  cmd_echo     },
    { "clear",    "Clear the screen",           cmd_clear    },
    { "version",  "Display OS version",         cmd_version  },
    { "shutdown", "Prepare system for shutdown", cmd_shutdown }
};

#define COMMAND_COUNT (sizeof(command_table) / sizeof(command_table[0]))

static void terminal_execute(char *input)
{
    char *cmd;
    char *args;
    u32int i;

    cmd = skip_spaces(input);
    if (*cmd == '\0') {
        return; /* Ignore empty input gracefully */
    }

    /* Find end of first word (command name) */
    args = cmd;
    while (*args != '\0' && *args != ' ' && *args != '\t') {
        args++;
    }

    /* Null-terminate command and advance to arguments */
    if (*args != '\0') {
        *args = '\0';
        args++;
        args = skip_spaces(args);
    }

    /* Look up command in dispatch table */
    for (i = 0; i < COMMAND_COUNT; i++) {
        if (str_cmp(cmd, command_table[i].name) == 0) {
            command_table[i].function(args);
            return;
        }
    }

    /* Handle unknown commands gracefully */
    fb_set_color(FB_LIGHT_RED, FB_BLACK);
    fb_print("Unknown command: ");
    fb_print(cmd);
    fb_print("\n");
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_print("Type 'help' to see available commands.\n");
}

void terminal_run(void)
{
    char input[CMD_BUFFER_SIZE];

    while (1) {
        fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
        fb_print("myos> ");
        fb_set_color(FB_WHITE, FB_BLACK);

        readline(input, CMD_BUFFER_SIZE);
        terminal_execute(input);
    }
}