#ifndef INCLUDE_KEYBOARD_H
#define INCLUDE_KEYBOARD_H

#include "drivers/types.h"

#define KEYBOARD_MAX_ASCII 83
#define INPUT_BUFFER_SIZE  256

u8int  keyboard_read_scan_code(void);
u8int  keyboard_scan_code_to_ascii(u8int scan_code);
void   keyboard_buffer_put(char c);
char   getc(void);
u32int readline(char *buf, u32int max_len);

#endif /* INCLUDE_KEYBOARD_H */