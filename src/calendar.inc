# An offline UTC calendar. Date seeds use the same rules, records and retry
# path as any expedition. Ranked by actions, with a separate research star.
.section .bss
.balign 8
days: .skip 7*16                  # date, best actions, star, treatment
selected_day: .skip 4
.section .rodata
focus: .byte 1,3,6
month_days: .byte 31,28,31,30,31,30,31,31,30,31,30,31
.text
daily_calendar:
    mov eax,201                    # time(NULL) on Linux x86-64
    xor edi,edi
    syscall
    xor edx,edx
    mov ecx,86400
    test rax,rax
    js 1f
    div rcx
    cmp rax,2932896                # last day of 9999
    jbe 2f
1:  mov eax,10059                  # Kestrel's 17 July 1997 if no clock
2:  # eax = days since 1970-01-01, already range checked.
build_calendar:
    mov r8d,eax
    mov r9d,offset days
.Lday:
    mov r10d,r8d
    mov esi,1970
.Lyear:
    mov edi,365
    test esi,3
    jnz 1f
    mov eax,esi
    xor edx,edx
    mov ecx,100
    div ecx
    test edx,edx
    jnz 2f
    test eax,3
    jnz 1f
2:  inc edi
1:  cmp r10d,edi
    jb .Lmonth
    sub r10d,edi
    inc esi
    jmp .Lyear
.Lmonth:
    xor ecx,ecx
1:  movzx eax,byte ptr month_days[rcx]
    inc ecx
    cmp ecx,2
    jne 2f
    cmp edi,366
    jne 2f
    inc eax
2:  cmp r10d,eax
    jb 3f
    sub r10d,eax
    jmp 1b
3:  imul eax,esi,10000
    imul ecx,ecx,100
    add eax,ecx
    lea eax,[rax+r10+1]
    mov [r9],rax
    mov dword ptr [r9+8],0
    mov ecx,3
    xor edx,edx
    div ecx
    xor edx,edx
    div ecx
    movzx eax,byte ptr focus[rdx]
    mov [r9+12],eax
    add r9d,16
    test r8d,r8d
    jz 1f
    dec r8d
1:  cmp r9d,offset days+112
    jb .Lday
    ret
