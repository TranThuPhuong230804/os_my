#ifndef PROCESS_H_
#define PROCESS_H_

#include <stdint.h>

typedef enum {
    PROC_UNUSED = 0,
    PROC_READY,
    PROC_RUNNING,
    PROC_BLOCKED,
    PROC_ZOMBIE,
} proc_state_t;

/* Ngữ cảnh tối thiểu cho switch trong kernel-mode (ring0) */
typedef struct cpu_context {
    uint32_t edi, esi, ebx, edx, ecx, eax;
    uint32_t ebp;
    uint32_t eip;
    uint32_t eflags;
    uint32_t esp;
} cpu_context_t;

#define MAX_PROCS   16
#define KSTACK_SIZE 4096

typedef struct pcb {
    int           pid;
    proc_state_t  state;
    cpu_context_t ctx;
    uint8_t*      kstack_base;   // gốc stack (để debug/free)
    int           next;          // liên kết hàng đợi READY (chỉ số pid kế tiếp), -1 nếu none
} pcb_t;

/* API */
void  proc_init(void);
int   proc_create(void (*entry)(void));
void  schedule_on_tick(void);    // gọi mỗi tick từ IRQ0
void  proc_yield(void);          // tiến trình tự nhường
int   proc_current_pid(void);
void  proc_sleep_ticks(uint32_t ticks); // sleep bận-đợi đơn giản theo tick

#endif /* PROCESS_H_ */
