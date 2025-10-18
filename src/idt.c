// src/idt.c
#include <stdint.h>
#include "../include/define.h"   // KERNEL_CS, IDT_SIZE

struct idt_entry {
    uint16_t off_lo, sel;
    uint8_t  zero;
    uint8_t  type_attr;      // 0x8E = present|DPL0|32-bit interrupt gate
    uint16_t off_hi;
} __attribute__((packed));

struct idt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

static struct idt_entry idt[IDT_SIZE];
static struct idt_ptr   idtr;

extern void load_idt(void*);   // định nghĩa trong src/idt.asm
extern void irq0_stub(void);   // định nghĩa trong src/isr.asm

static void idt_set_gate(int n, void* isr, uint8_t flags){
    uint32_t a = (uint32_t)isr;
    idt[n].off_lo   = (uint16_t)(a & 0xFFFF);
    idt[n].sel      = KERNEL_CS;
    idt[n].zero     = 0;
    idt[n].type_attr= flags;          // 0x8E
    idt[n].off_hi   = (uint16_t)(a >> 16);
}

void idt_init(void){
    for (int i=0;i<IDT_SIZE;i++) idt[i] = (struct idt_entry){0};
    idt_set_gate(32, irq0_stub, 0x8E);   // IRQ0 ở vector 32 sau khi remap
    idtr.limit = sizeof(idt) - 1;
    idtr.base  = (uint32_t)&idt[0];
    load_idt(&idtr);
}
