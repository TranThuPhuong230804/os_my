#ifndef INTR_H_
#define INTR_H_
#include <stdint.h>

void idt_init(void);
void pic_remap(void);
void pit_init(unsigned hz);
void enable_interrupts(void);
uint32_t timer_ticks(void);

#endif
