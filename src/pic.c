// src/pic.c
#include <stdint.h>
static inline void outb(uint16_t p, uint8_t v){ __asm__ volatile("outb %0,%1"::"a"(v),"Nd"(p)); }
static inline uint8_t inb(uint16_t p){ uint8_t r; __asm__ volatile("inb %1,%0":"=a"(r):"Nd"(p)); return r; }

void pic_remap(void){
    uint8_t a1 = inb(0x21);
    uint8_t a2 = inb(0xA1);

    outb(0x20, 0x11);  // ICW1
    outb(0xA0, 0x11);
    outb(0x21, 0x20);  // ICW2: master -> 0x20
    outb(0xA1, 0x28);  // ICW2: slave  -> 0x28
    outb(0x21, 0x04);  // ICW3
    outb(0xA1, 0x02);
    outb(0x21, 0x01);  // ICW4
    outb(0xA1, 0x01);

    /* Unmask IRQ0 (timer) only */
    outb(0x21, 0xFE);  // 1111 1110 -> chỉ mở IRQ0
    outb(0xA1, 0xFF);  // tắt hết slave

    (void)a1; (void)a2; // tránh cảnh báo unused
}
