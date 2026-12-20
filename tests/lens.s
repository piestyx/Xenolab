# Guard both sides of the display. At four extreme port positions, every
# pixel in the disk must be painted XRGB and everything outside untouched.
.intel_syntax noprefix
.include "src/echo.inc"
.global fb
.bss
guard: .skip 2048
fb: .skip 640*360*4
guardend: .skip 2048
reads: .skip 24
.text
.global _start
_start:
 xor ebp,ebp
 mov r12d,45678
.Lrun:
 mov edi,offset guard
 mov eax,0xfeed001d
 mov ecx,640*360+1024
 rep stosd
 mov ecx,5
 mov ebx,101
.Lroll:
 imul r12d,r12d,1664525
 add r12d,1013904223
 mov eax,r12d
 xor edx,edx
 div ebx
 mov [reads+rcx*4],edx
 dec ecx
 jns .Lroll
 mov eax,r12d
 mov ecx,26
 xor edx,edx
 div ecx
 lea r13d,[rdx+113]
 mov r14d,r13d
 mov r15d,r13d
 test bpl,1
 jz 1f
 neg r14d
 add r14d,639
1:
 test bpl,2
 jz 2f
 neg r15d
 add r15d,359
2:
 mov edi,r14d
 mov esi,r15d
 mov edx,r13d
 mov ecx,offset reads
 imul r8d,ebp,17
 mov r9d,r12d
 call specimen
 mov eax,0xfeed001d
 mov ecx,512
 mov edi,offset guard
 repe scasd
 jne .Lfail
 mov ecx,512
 mov edi,offset guardend
 repe scasd
 jne .Lfail
 imul r13d,r13d
 mov edi,offset fb
 xor esi,esi
.Lrow:
 xor edx,edx
 mov ecx,esi
 sub ecx,r15d
 imul ecx,ecx
.Lpx:
 mov ebx,edx
 sub ebx,r14d
 imul ebx,ebx
 add ebx,ecx
 cmp ebx,r13d
 ja .Loutside
 test dword ptr [rdi],0xff000000
 jnz .Lfail
 jmp .Lnext
.Loutside:
 cmp dword ptr [rdi],eax
 jne .Lfail
.Lnext:
 add rdi,4
 inc edx
 cmp edx,640
 jb .Lpx
 inc esi
 cmp esi,360
 jb .Lrow
 inc ebp
 cmp ebp,1000
 jb .Lrun
 # The receiver also has a strict aperture, including with frame wrap.
 xor ebp,ebp
.Lreceiver:
 mov edi,offset guard
 mov eax,0xfeed001d
 mov ecx,640*360+1024
 rep stosd
 mov edi,ebp
 and edi,3
 mov esi,ebp
 shr esi,2
 imul esi,esi,167
 dec esi
 cmp ebp,40
 jb 1f
 # Exercise every phase of the three ice scenes, including frame wrap.
 lea eax,[rbp-40]
 xor edx,edx
 mov ecx,3
 div ecx
 lea esi,[rax-1]
 lea edi,[rdx+1]
 call echo_art
 jmp 2f
1: call signal_art
2:
 mov eax,0xfeed001d
 mov edi,offset guard
 mov ecx,512+49*640+22
 repe scasd
 jne .Lfail
 mov edx,251
.Lsignal_line:
 mov ecx,320
1:
 test dword ptr [rdi],0xff000000
 jnz .Lfail
 add rdi,4
 loop 1b
 mov ecx,320
 repe scasd
 jne .Lfail
 dec edx
 jnz .Lsignal_line
 mov ecx,512+60*640-22
 repe scasd
 jne .Lfail
 inc ebp
 cmp ebp,40+513*3
 jb .Lreceiver
 xor edi,edi
 mov eax,60
 syscall
.Lfail:
 mov edi,1
 mov eax,60
 syscall
.section .note.GNU-stack,"",@progbits
