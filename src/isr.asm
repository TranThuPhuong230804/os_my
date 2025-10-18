; src/isr.asm (NASM, 32-bit)
BITS 32
global irq0_stub
extern irq0_handler_c

irq0_stub:
    pusha                 ; save eax..edi
    call irq0_handler_c   ; handler bên C
    mov al, 0x20
    out 0x20, al          ; EOI cho PIC master
    popa
    iretd                 ; hoặc 'iret' (tùy assembler)
