; src/idt.asm (NASM, 32-bit)
BITS 32
global load_idt
global enable_interrupts

load_idt:
    ; arg: [esp+4] = pointer to idt_ptr
    mov eax, [esp+4]
    lidt [eax]
    ret

enable_interrupts:
    sti
    ret
