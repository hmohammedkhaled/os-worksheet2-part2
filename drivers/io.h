#ifndef INCLUDE_IO_H
#define INCLUDE_IO_H

/* Send a byte of data to the specified I/O port */
void outb(unsigned short port, unsigned char data);

/* Read a byte of data from the specified I/O port */
unsigned char inb(unsigned short port);

#endif /* INCLUDE_IO_H */