#include <stdint.h>
#include "std.h"
#include "process.h"

extern void context_switch_asm(cpu_context_t* old, cpu_context_t* new);

/* Hàng đợi READY dạng single-linked bằng chỉ số pid */
static pcb_t   procs[MAX_PROCS];
static int     current = -1;
static int     rq_head = -1, rq_tail = -1;

static uint8_t kstacks[MAX_PROCS][KSTACK_SIZE];
extern uint32_t timer_ticks(void);  // đã có từ timer.c

static void rq_push(int pid){
    procs[pid].next = -1;
    if (rq_tail < 0) rq_head = rq_tail = pid;
    else { procs[rq_tail].next = pid; rq_tail = pid; }
}
static int rq_pop(void){
    if (rq_head < 0) return -1;
    int pid = rq_head;
    rq_head = procs[pid].next;
    if (rq_head < 0) rq_tail = -1;
    procs[pid].next = -1;
    return pid;
}

void proc_init(void){
    for (int i=0;i<MAX_PROCS;i++){
        procs[i].pid = i;
        procs[i].state = PROC_UNUSED;
        procs[i].next = -1;
        procs[i].kstack_base = &kstacks[i][0];
    }
    // idle (pid 0) – sẽ được chọn lần đầu nếu chưa có task nào
    procs[0].state = PROC_READY;
    rq_push(0);
}

static void setup_entry_ctx(cpu_context_t* ctx, void (*entry)(void), uint8_t* stack_top){
    ctx->edi=ctx->esi=ctx->ebx=ctx->edx=ctx->ecx=ctx->eax=0;
    ctx->ebp = (uint32_t)stack_top;
    ctx->esp = (uint32_t)stack_top;
    ctx->eip = (uint32_t)entry;
    ctx->eflags = 0x202; // IF=1
}

int proc_create(void (*entry)(void)){
    int pid=-1;
    for (int i=1;i<MAX_PROCS;i++) if (procs[i].state == PROC_UNUSED){ pid=i; break; }
    if (pid<0) return -1;
    uint8_t* top = procs[pid].kstack_base + KSTACK_SIZE;
    setup_entry_ctx(&procs[pid].ctx, entry, top);
    procs[pid].state = PROC_READY;
    rq_push(pid);
    return pid;
}

int proc_current_pid(void){ return current; }

static void switch_to(int next){
    int prev = current;
    current = next;
    procs[next].state = PROC_RUNNING;

    if (prev < 0){
        cpu_context_t dummy = {0};
        context_switch_asm(&dummy, &procs[next].ctx);
    } else if (prev != next) {
        procs[prev].state = PROC_READY;
        rq_push(prev);
        context_switch_asm(&procs[prev].ctx, &procs[next].ctx);
    }
}

void schedule_on_tick(void){
    // Nếu chưa có current -> chọn từ queue
    if (current < 0){
        int n = rq_pop();
        if (n>=0) switch_to(n);
        return;
    }
    // Round-Robin: lấy tiến trình tiếp theo (nếu có)
    int next = rq_pop();
    if (next >= 0 && next != current){
        switch_to(next);
    }
}

void proc_yield(void){
    schedule_on_tick();
}

/* Sleep bận-đợi đơn giản theo tick (luồng cơ-nồ) */
void proc_sleep_ticks(uint32_t ticks){
    uint32_t start = timer_ticks();
    while (timer_ticks() - start < ticks) {
        __asm__ __volatile__("hlt"); // chờ ngắt để đỡ tốn CPU
    }
}
