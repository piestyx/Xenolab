# Batch test adapter only. Reads (u64 first seed, u32 count, u32 ticks,
# action bytes) and writes a recipe followed by a trajectory for each seed.
# No call to the game lifecycle, so probes continue after a would-be win.
.intel_syntax noprefix
.bss
.align 16
request: .skip 16+128
record: .skip 128+129*64
.text
.global _start
_start:
    lea rsi, [rip+request]
    mov edx, 16
    call read_exact
    mov edx, [rip+request+12]
    cmp edx, 128
    ja fail
    call read_exact
    mov r12, [rip+request]
    mov r13d, [rip+request+8]
    test r13d, r13d
    jz fail
    lea rbp, [rip+record]
    lea rbx, [rip+request+16]
.Lseed:
    mov rdi, r12
    mov rsi, rbp
    lea r14, [rbp+128]
    mov rdx, r14
    call world_gen
    xor r15d, r15d
.Ltick:
    cmp r15d, [rip+request+12]
    je .Lemit
    mov rsi, r14
    add r14, 64
    mov rdi, r14
    mov ecx, 8
    rep movsq
    movzx edx, byte ptr [rbx+r15]
    mov rdi, rbp
    mov rsi, r14
    call world_tick
    inc r15d
    jmp .Ltick
.Lemit:
    mov rsi, rbp
    lea rdx, [r14+64]
    sub rdx, rbp
1:  mov edi, 1
    mov eax, 1
    syscall
    test rax, rax
    jle fail
    add rsi, rax
    sub rdx, rax
    jnz 1b
    inc r12
    dec r13d
    jnz .Lseed
    xor edi, edi
    jmp quit
read_exact:
    test edx, edx
    jz 2f
1:  xor edi, edi
    xor eax, eax
    syscall
    test eax, eax
    jle fail
    add rsi, rax
    sub rdx, rax
    jnz 1b
2:  ret
fail:
    mov edi, 1
quit:
    mov eax, 60
    syscall
.section .note.GNU-stack,"",@progbits
