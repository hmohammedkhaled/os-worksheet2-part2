global outb             ; make outb visible to C code
global inb              ; make inb visible to C code

; outb - send a byte to an I/O port
; stack: [esp + 8] data byte
;        [esp + 4] I/O port address
;        [esp    ] return address
outb:
    mov al, [esp + 8]   ; load data byte into al
    mov dx, [esp + 4]   ; load I/O port address into dx
    out dx, al          ; write byte to I/O port
    ret

; inb - read a byte from an I/O port
; stack: [esp + 4] I/O port address
;        [esp    ] return address
inb:
    mov dx, [esp + 4]   ; load I/O port address into dx
    in  al, dx          ; read byte from I/O port into al
    ret