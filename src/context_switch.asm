BITS 32
global context_switch_asm

; void context_switch_asm(cpu_context_t* old, cpu_context_t* new)
; old ở [esp+4], new ở [esp+8]
context_switch_asm:
    push ebp
    mov  ebp, esp

    mov  eax, [ebp+8]      ; old
    mov  edx, [ebp+12]     ; new

    ; --- save old ---
    mov  [eax+0],  edi
    mov  [eax+4],  esi
    mov  [eax+8],  ebx
    mov  [eax+12], edx     ; (ghi tạm, không dùng lại edx của old)
    mov  [eax+16], ecx
    mov  [eax+20], eax     ; lưu eax

    mov  [eax+24], ebp
    mov  ecx, [ebp+4]      ; return address (giả lập old->eip)
    mov  [eax+28], ecx
    pushfd
    pop  ecx
    mov  [eax+32], ecx
    mov  [eax+36], esp

    ; --- restore new ---
    mov  edi, [edx+0]
    mov  esi, [edx+4]
    mov  ebx, [edx+8]
    mov  ebp, [edx+24]
    mov  esp, [edx+36]
    push dword [edx+32]    ; eflags
    popfd
    push dword [edx+28]    ; eip
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
