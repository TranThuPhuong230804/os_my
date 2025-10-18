#ifndef DEFINE_H_
#define DEFINE_H_

/* VGA text mode */
#define VGA_ADDRESS 0xB8000
#define VGA_WIDTH   80
#define VGA_HEIGHT  25
extern int CURSOR_X;   // chuyển biến ra .c nếu cần chia sẻ
extern int CURSOR_Y;

/* IDT/GDT */
#define IDT_SIZE   256
#define KERNEL_CS  0x08   /* selector code segment trong GDT */

#endif /* DEFINE_H_ */
