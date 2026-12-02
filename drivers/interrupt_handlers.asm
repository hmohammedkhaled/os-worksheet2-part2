global load_idt

; load_idt - loads the interrupt descriptor table (IDT)
; stack: [esp + 4] address of the IDT struct
;        [esp    ] return address
load_idt:
    mov eax, [esp + 4]
    lidt [eax]
    ret