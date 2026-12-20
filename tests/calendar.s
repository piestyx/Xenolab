# Print consecutive weeks spanning one full Gregorian cycle with the same
# conversion the game uses. No dependence on today's date or timezone.
.intel_syntax noprefix
.include "src/calendar.inc"
.global _start
_start:
    mov ebx,6
1:  mov eax,ebx
    call build_calendar
    mov eax,1
    mov edi,1
    mov esi,offset days
    mov edx,112
    syscall
    cmp eax,112
    jne 2f
    add ebx,7
    cmp ebx,146097
    jb 1b
    xor edi,edi
    jmp 3f
2:  mov edi,1
3:  mov eax,60
    syscall
.section .note.GNU-stack,"",@progbits
