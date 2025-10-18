// src/timer.c
#include <stdint.h>
#include "std.h"        // std_print()
#include "process.h"    // schedule_on_tick(), nếu bạn đã thêm bộ quản lý tiến trình

static volatile uint32_t g_ticks = 0;

uint32_t timer_ticks(void) {
    return g_ticks;
}

void irq0_handler_c(void) {
    g_ticks++;

    // Gọi scheduler mỗi tick (Round-Robin tối thiểu)
    schedule_on_tick();

    // Debug: mỗi ~1 giây (100Hz) in một dấu chấm
    if ((g_ticks % 100) == 0) {
        std_print(".");
    }
}
