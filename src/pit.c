// src/pit.c
#include <stdint.h>
static inline void outb(uint16_t p, uint8_t v){ __asm__ volatile("outb %0,%1"::"a"(v),"Nd"(p)); }

#define PIT_BASE 1193182u

void pit_init(unsigned hz){
    if (hz == 0) hz = 100;
    uint16_t div = (uint16_t)(PIT_BASE / hz);
    outb(0x43, 0x36);                 // ch0, lobyte/hibyte, mode 3, binary
    outb(0x40, (uint8_t)(div & 0xFF));
    outb(0x40, (uint8_t)(div >> 8));
}
