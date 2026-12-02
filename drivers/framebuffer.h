#ifndef INCLUDE_FRAMEBUFFER_H
#define INCLUDE_FRAMEBUFFER_H

#define FB_COLS 80
#define FB_ROWS 25

/* VGA 16-color palette */
#define FB_BLACK         0
#define FB_BLUE          1
#define FB_GREEN         2
#define FB_CYAN          3
#define FB_RED           4
#define FB_MAGENTA       5
#define FB_BROWN         6
#define FB_LIGHT_GREY    7
#define FB_DARK_GREY     8
#define FB_LIGHT_BLUE    9
#define FB_LIGHT_GREEN   10
#define FB_LIGHT_CYAN    11
#define FB_LIGHT_RED     12
#define FB_LIGHT_MAGENTA 13
#define FB_LIGHT_BROWN   14
#define FB_WHITE         15

/* Move hardware and software cursor to 2D coordinates (x, y) */
void fb_move(unsigned short x, unsigned short y);

/* Set active foreground and background colors */
void fb_set_color(unsigned char fg, unsigned char bg);

/* Clear the framebuffer and reset cursor to (0, 0) */
void fb_clear(void);

/* Write a single character at the current cursor position */
void fb_write_char(char c);

/* Write a buffer of length len to the framebuffer */
void fb_write(const char *buf, unsigned int len);

/* Print a null-terminated string */
void fb_print(const char *str);

/* Print a signed decimal integer */
void fb_print_dec(int num);

/* Print an unsigned 32-bit hexadecimal integer */
void fb_print_hex(unsigned int num);

#endif /* INCLUDE_FRAMEBUFFER_H */