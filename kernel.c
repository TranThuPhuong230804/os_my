// kernel.c
#include "std.h"
#include "intr.h"      // idt_init, pic_remap, pit_init, enable_interrupts
#include "process.h"   // proc_init, proc_create, proc_sleep_ticks, ...

// Một idle task chuẩn: hlt liên tục (để CPU nghỉ)
// NÊN tạo idle dưới dạng task bình thường thay vì dùng kmain làm idle
static void idle_task(void) {
    for (;;) {
        __asm__ __volatile__("hlt");
    }
}

// Hai task demo: in A/B cách nhau ~0.1s
static void taskA(void) {
    for (;;) {
        std_print("A");
        proc_sleep_ticks(10);  // ~0.1s với PIT=100Hz
    }
}

static void taskB(void) {
    for (;;) {
        std_print("B");
        proc_sleep_ticks(10);
    }
}

void kmain(void)
{
    // Màn hình
    std_clear_screen();
    std_print("Welcome to my tiny OS 123!\n");
    std_print("Scheduler: Round-Robin @ 100Hz\n");

    // Ngắt + Timer
    idt_init();
    pic_remap();
    pit_init(100);         // 100Hz

    // Quản lý tiến trình
    proc_init();
    // Quan trọng: tạo idle như một task bình thường
    // để luôn có cái chạy khi hàng đợi trống
    proc_create(idle_task);
    // Task demo
    proc_create(taskA);
    proc_create(taskB);

    enable_interrupts();   // sti

    // kmain không cần làm idle nữa — cứ ngủ
    for (;;) {
        __asm__ __volatile__("hlt");
    }
}
