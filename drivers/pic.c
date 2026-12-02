#include "drivers/pic.h"
#include "drivers/io.h"

void pic_remap(s32int offset1, s32int offset2)
{
    u8int mask1 = inb(PIC_1_DATA);
    u8int mask2 = inb(PIC_2_DATA);

    /* Start initialization sequence in cascade mode */
    outb(PIC_1_COMMAND, PIC_ICW1_INIT | PIC_ICW1_ICW4);
    outb(PIC_2_COMMAND, PIC_ICW1_INIT | PIC_ICW1_ICW4);

    /* Set vector offsets */
    outb(PIC_1_DATA, (u8int)offset1);
    outb(PIC_2_DATA, (u8int)offset2);

    /* Tell Master PIC there is a slave PIC at IRQ2 (0000 0100) */
    outb(PIC_1_DATA, 0x04);
    /* Tell Slave PIC its cascade identity (0000 0010) */
    outb(PIC_2_DATA, 0x02);

    /* Set 8086/88 mode */
    outb(PIC_1_DATA, PIC_ICW4_8086);
    outb(PIC_2_DATA, PIC_ICW4_8086);

    /* Restore saved masks */
    outb(PIC_1_DATA, mask1);
    outb(PIC_2_DATA, mask2);
}

void pic_acknowledge(u32int interrupt)
{
    if (interrupt < PIC_1_OFFSET || interrupt > PIC_2_END) {
        return;
    }

    if (interrupt >= PIC_2_OFFSET) {
        outb(PIC_2_COMMAND_PORT, PIC_ACKNOWLEDGE);
    }
    outb(PIC_1_COMMAND_PORT, PIC_ACKNOWLEDGE);
}