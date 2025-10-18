// src/std.c
#include <stdint.h>
#include "define.h"
#include "std.h"

/* Định nghĩa biến con trỏ màn hình chung (khai báo extern trong define.h) */
int CURSOR_X = 0;
int CURSOR_Y = 0;

static inline uint16_t vga_entry(char c, uint8_t attr) {
    return (uint16_t)(uint8_t)c | ((uint16_t)attr << 8);
}

void scroll(void)
{
    volatile uint16_t *vga = (volatile uint16_t *)VGA_ADDRESS;

    // Đẩy mọi dòng lên 1
    for (int y = 0; y < VGA_HEIGHT - 1; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            vga[y * VGA_WIDTH + x] = vga[(y + 1) * VGA_WIDTH + x];
        }
    }
    // Xoá dòng cuối
    for (int x = 0; x < VGA_WIDTH; x++) {
        vga[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = vga_entry(' ', 0x07);
    }
    CURSOR_Y = VGA_HEIGHT - 1;
}

void putchar(char c)
{
    volatile uint16_t *vga = (volatile uint16_t *)VGA_ADDRESS;

    if (c == '\r') {                 // xử lý CR nếu có
        CURSOR_X = 0;
        return;
    }
    if (c == '\n') {                 // xuống dòng
        CURSOR_X = 0;
        CURSOR_Y++;
    } else {
        vga[CURSOR_Y * VGA_WIDTH + CURSOR_X] = vga_entry(c, 0x07);
        CURSOR_X++;
    }

    if (CURSOR_X >= VGA_WIDTH) {
        CURSOR_X = 0;
        CURSOR_Y++;
    }
    if (CURSOR_Y >= VGA_HEIGHT) {
        scroll();
    }
}

void std_clear_screen(void)
{
    volatile uint16_t *vga = (volatile uint16_t *)VGA_ADDRESS;
    for (int y = 0; y < VGA_HEIGHT; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            vga[y * VGA_WIDTH + x] = vga_entry(' ', 0x07);
        }
    }
    CURSOR_X = 0;
    CURSOR_Y = 0;
}

void std_print(const char *str)
{
    for (int i = 0; str[i] != '\0'; i++) {
        putchar(str[i]);
    }
}
