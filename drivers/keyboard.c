#include "drivers/keyboard.h"
#include "drivers/io.h"
#include "drivers/framebuffer.h"
#include "drivers/hardware_interrupt_enabler.h"

#define KEYBOARD_DATA_PORT 0x60

static volatile u8int  input_buffer[INPUT_BUFFER_SIZE];
static volatile u32int read_idx = 0;
static volatile u32int write_idx = 0;
static volatile u32int buffer_count = 0;

u8int keyboard_read_scan_code(void)
{
    return inb(KEYBOARD_DATA_PORT);
}

void keyboard_buffer_put(char c)
{
    if (buffer_count >= INPUT_BUFFER_SIZE) {
        return; /* Drop character safely if buffer is full */
    }

    input_buffer[write_idx] = (u8int)c;
    write_idx = (write_idx + 1) % INPUT_BUFFER_SIZE;
    buffer_count++;
}

char getc(void)
{
    char c;

    disable_hardware_interrupts();
    if (buffer_count == 0) {
        enable_hardware_interrupts();
        return 0; /* Empty buffer */
    }

    c = (char)input_buffer[read_idx];
    read_idx = (read_idx + 1) % INPUT_BUFFER_SIZE;
    buffer_count--;
    enable_hardware_interrupts();

    return c;
}

u32int readline(char *buf, u32int max_len)
{
    u32int i = 0;
    char c;

    if (buf == 0 || max_len == 0) {
        return 0;
    }

    while (1) {
        c = getc();
        if (c == 0) {
            __asm__ __volatile__("hlt");
            continue;
        }

        if (c == '\n') {
            fb_write_char('\n');
            buf[i] = '\0';
            return i;
        } else if (c == '\b') {
            if (i > 0) {
                i--;
                fb_write_char('\b');
            }
        } else if (i < max_len - 1) {
            buf[i++] = c;
            fb_write_char(c);
        }
    }
}

u8int keyboard_scan_code_to_ascii(u8int scan_code)
{
    /* Ignore key releases (bit 7 set) */
    if (scan_code & 0x80) {
        return 0;
    }

    switch (scan_code) {
        /* Numbers row */
        case 0x02: return '1';
        case 0x03: return '2';
        case 0x04: return '3';
        case 0x05: return '4';
        case 0x06: return '5';
        case 0x07: return '6';
        case 0x08: return '7';
        case 0x09: return '8';
        case 0x0A: return '9';
        case 0x0B: return '0';
        case 0x0C: return '-';
        case 0x0D: return '=';
        case 0x0E: return '\b'; /* Backspace */

        /* Top letter row */
        case 0x10: return 'q';
        case 0x11: return 'w';
        case 0x12: return 'e';
        case 0x13: return 'r';
        case 0x14: return 't';
        case 0x15: return 'y';
        case 0x16: return 'u';
        case 0x17: return 'i';
        case 0x18: return 'o';
        case 0x19: return 'p';
        case 0x1A: return '[';
        case 0x1B: return ']';
        case 0x1C: return '\n'; /* Enter */

        /* Middle letter row */
        case 0x1E: return 'a';
        case 0x1F: return 's';
        case 0x20: return 'd';
        case 0x21: return 'f';
        case 0x22: return 'g';
        case 0x23: return 'h';
        case 0x24: return 'j';
        case 0x25: return 'k';
        case 0x26: return 'l';
        case 0x27: return ';';
        case 0x28: return '\'';
        case 0x29: return '`';

        /* Bottom letter row */
        case 0x2B: return '\\';
        case 0x2C: return 'z';
        case 0x2D: return 'x';
        case 0x2E: return 'c';
        case 0x2F: return 'v';
        case 0x30: return 'b';
        case 0x31: return 'n';
        case 0x32: return 'm';
        case 0x33: return ',';
        case 0x34: return '.';
        case 0x35: return '/';
        case 0x39: return ' '; /* Space bar */

        /* Numpad */
        case 0x37: return '*';
        case 0x47: return '7';
        case 0x48: return '8';
        case 0x49: return '9';
        case 0x4A: return '-';
        case 0x4B: return '4';
        case 0x4C: return '5';
        case 0x4D: return '6';
        case 0x4E: return '+';
        case 0x4F: return '1';
        case 0x50: return '2';
        case 0x51: return '3';
        case 0x52: return '0';
        case 0x53: return '.';

        default:   return 0;
    }
}