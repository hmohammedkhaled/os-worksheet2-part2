#include "drivers/framebuffer.h"
#include "drivers/io.h"

#define FB_MEMORY_ADDR    0x000B8000
#define FB_COMMAND_PORT   0x3D4
#define FB_DATA_PORT      0x3D5
#define FB_HIGH_BYTE_CMD  14
#define FB_LOW_BYTE_CMD   15

static char *fb = (char *)FB_MEMORY_ADDR;
static unsigned short cursor_x = 0;
static unsigned short cursor_y = 0;
static unsigned char current_fg = FB_WHITE;
static unsigned char current_bg = FB_BLACK;

static unsigned char fb_color_byte(unsigned char fg, unsigned char bg)
{
    return ((bg & 0x0F) << 4) | (fg & 0x0F);
}

static void fb_write_cell(unsigned int index, char c, unsigned char fg, unsigned char bg)
{
    fb[index * 2] = c;
    fb[index * 2 + 1] = fb_color_byte(fg, bg);
}

static void fb_update_hardware_cursor(void)
{
    unsigned short pos = cursor_y * FB_COLS + cursor_x;
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_CMD);
    outb(FB_DATA_PORT, (unsigned char)((pos >> 8) & 0x00FF));
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_CMD);
    outb(FB_DATA_PORT, (unsigned char)(pos & 0x00FF));
}

static void fb_scroll(void)
{
    unsigned short row, col;

    if (cursor_y < FB_ROWS) {
        return;
    }

    for (row = 0; row < FB_ROWS - 1; row++) {
        for (col = 0; col < FB_COLS; col++) {
            unsigned int dst = (row * FB_COLS + col) * 2;
            unsigned int src = ((row + 1) * FB_COLS + col) * 2;
            fb[dst] = fb[src];
            fb[dst + 1] = fb[src + 1];
        }
    }

    for (col = 0; col < FB_COLS; col++) {
        fb_write_cell((FB_ROWS - 1) * FB_COLS + col, ' ', current_fg, current_bg);
    }

    cursor_y = FB_ROWS - 1;
}

void fb_move(unsigned short x, unsigned short y)
{
    if (x >= FB_COLS) {
        x = FB_COLS - 1;
    }
    if (y >= FB_ROWS) {
        y = FB_ROWS - 1;
    }
    cursor_x = x;
    cursor_y = y;
    fb_update_hardware_cursor();
}

void fb_set_color(unsigned char fg, unsigned char bg)
{
    current_fg = fg & 0x0F;
    current_bg = bg & 0x0F;
}

void fb_clear(void)
{
    unsigned int i;
    for (i = 0; i < FB_COLS * FB_ROWS; i++) {
        fb_write_cell(i, ' ', current_fg, current_bg);
    }
    fb_move(0, 0);
}

void fb_write_char(char c)
{
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\r') {
        cursor_x = 0;
    } else if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
            fb_write_cell(cursor_y * FB_COLS + cursor_x, ' ', current_fg, current_bg);
        }
    } else {
        fb_write_cell(cursor_y * FB_COLS + cursor_x, c, current_fg, current_bg);
        cursor_x++;
        if (cursor_x >= FB_COLS) {
            cursor_x = 0;
            cursor_y++;
        }
    }

    fb_scroll();
    fb_update_hardware_cursor();
}

void fb_write(const char *buf, unsigned int len)
{
    unsigned int i;
    for (i = 0; i < len; i++) {
        fb_write_char(buf[i]);
    }
}

void fb_print(const char *str)
{
    unsigned int i = 0;
    while (str[i] != '\0') {
        fb_write_char(str[i]);
        i++;
    }
}

void fb_print_dec(int num)
{
    char buf[12];
    int i = 0;
    unsigned int u;

    if (num == 0) {
        fb_write_char('0');
        return;
    }

    if (num < 0) {
        fb_write_char('-');
        u = (unsigned int)(-(num + 1)) + 1U;
    } else {
        u = (unsigned int)num;
    }

    while (u > 0) {
        buf[i++] = (char)('0' + (u % 10));
        u /= 10;
    }

    while (i > 0) {
        fb_write_char(buf[--i]);
    }
}

void fb_print_hex(unsigned int num)
{
    const char hex_chars[] = "0123456789ABCDEF";
    int shift;

    fb_print("0x");
    for (shift = 28; shift >= 0; shift -= 4) {
        fb_write_char(hex_chars[(num >> shift) & 0x0F]);
    }
}