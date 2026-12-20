.section .rodata
version:
    .asciz "Xenolab v2.0\n"
usage:
    .ascii "  ./xenolab                            open the flight deck on local X11\n"
    .ascii "  ./xenolab SEED                       play a seed, or m1..m6 for a rescue\n"
    .ascii "  ./xenolab daily                      play today's UTC seed\n"
    .ascii "  ./xenolab --run SEED SCRIPT [FILE]   print events, optionally record\n"
    .ascii "  ./xenolab --replay FILE              verify recording\n"
    .ascii "  ./xenolab --open FILE                verify, resume or review on X11\n"
    .ascii "  ./xenolab --frame SEED KEYS FRAMES   raw BGRX 640x360 to stdout\n"
    .ascii "  ./xenolab --drive SEED KEYS GAP FILE record UI keys with GAP frames between\n"
    .ascii "  ./xenolab --version                  print the game version\n"
    .ascii "  ./xenolab --help                     show this guide\n"
    .ascii "Use m1..m6 for a rescue in --frame and --drive. --run takes a numeric seed.\n"
    .ascii "Scripts: 0 wait  1 UV high  2 low  3 feed  4 toxin  5 antidote  6 cut fungus\n"
    .ascii "         7 purge bacteria  8 sterilise  9 bio  c chem  k calibrate  m mend  d dose\n"
    .ascii "         s6+0 test 6, plant up (1 bacteria, 2 toxin), p1 publish slide 1,\n"
    .ascii "         @0s6+0 same test from archived tick 0 (must precede current tick),\n"
    .ascii "         g1b1 graft slide 1 well b bacteria (0..4 in display order).\n"
    .ascii "U toggles sound. XENOLAB_AUDIO=0 starts silent.\n"
    .asciz "Use ? in the lab for the flight manual. X returns to the deck.\n"
badseed: .asciz "Expected unsigned decimal seed (0..18446744073709551615)\n"
arg_run: .asciz "--run"
arg_replay: .asciz "--replay"
arg_open: .asciz "--open"
arg_frame: .asciz "--frame"
arg_drive: .asciz "--drive"
arg_help: .asciz "--help"
arg_ver: .asciz "--version"
.section .bss
envp: .skip 8
no_save: .skip 4
drive_path: .skip 8
reopen: .skip 4
.text
# Decimal u64 in rax. CF on empty, overflow or stray byte.
parse_u64:
    xor eax,eax
    cmp byte ptr [rdi],0
    je 2f
    mov r8d,10
1:  movzx ecx,byte ptr [rdi]
    sub ecx,48
    cmp ecx,9
    ja 2f
    mul r8
    test rdx,rdx
    jnz 2f
    add rax,rcx
    jc 2f
    inc rdi
    cmp byte ptr [rdi],0
    jne 1b
    ret
2:  stc
    ret
equal:
    mov rdi,[rbp+8]
1:  lodsb
    scasb
    jne 2f
    test al,al
    jnz 1b
2:  ret
.global _start
_start:
    cld
    pop rbx
    mov rbp,rsp
    lea rax,[rbp+rbx*8+8]
    mov [envp],rax
    cmp ebx,1
    jne 1f
    call housing
    inc dword ptr [frame]
    call enter_deck
    jmp start_window
1:
    .irp opt,help,ver,run,replay,open,frame,drive
        mov esi,offset arg_\opt
        call equal
        je mode_\opt
    .endr
    cmp ebx,2
    jne syntax
    mov rdi,[rbp+8]
    call start_selection
start_window:
    mov rdi,[envp]
    call x11_run
    mov edi,eax
    jmp exit
mode_ver:
    cmp ebx,2
    jne syntax
    mov esi,offset version
    call putout
    jmp exit_ok
mode_help:
    mov esi,offset version
    call putout
    mov esi,offset usage
    call putout
exit_ok:
    xor edi,edi
exit:
    mov eax,60
    syscall
seed_err:
    mov esi,offset badseed
    jmp die
syntax:
    mov esi,offset usage
die:
    call puterr
exit_bad:
    mov edi,2
    jmp exit
mode_open:
    mov dword ptr [reopen],1
mode_replay:
    cmp ebx,3
    jne syntax
    mov rdi,[rbp+16]
    jmp replay
mode_drive:
    cmp ebx,6
    jne syntax
    mov rax,[rbp+40]
    mov [drive_path],rax
    jmp render_cli
mode_frame:
    cmp ebx,5
    jne syntax
render_cli:
    mov rdi,[rbp+32]
    call parse_u64
    jc syntax
    cmp rax,10000
    ja syntax
    mov r13,rax
    mov dword ptr [no_save],1
    mov rdi,[rbp+16]
    call start_selection
    mov rdi,[drive_path]
    test rdi,rdi
    jz 6f
    call start_log
    test eax,eax
    jnz exit_bad
6:
    mov r12,[rbp+24]
1:  movzx edi,byte ptr [r12]
    inc r12
    test edi,edi
    jz 2f
    cmp edi,'!'
    jne 3f
    call ui_draw
    jmp 1b
3:  cmp edi,126
    ja syntax
    cmp edi,'_'
    jne 4f
    mov edi,13
4:  cmp edi,'~'
    jne 5f
    mov edi,27
5:  call ui_key
    test eax,eax
    jnz 2f
    cmp qword ptr [drive_path],0
    je 1b
    mov r14,r13
7:  test r14,r14
    jz 1b
    call ui_draw
    dec r14
    jmp 7b
2:  cmp qword ptr [drive_path],0
    je 8f
    cmp dword ptr [saved_error],0
    jne exit_bad
    jmp exit_ok
8:  call ui_draw
    dec r13
    jg 8b
    mov edi,1
    mov esi,offset fb
    mov edx,640*360*4
    call write_all
    jmp exit_ok

mode_run:
    cmp ebx,4
    jb syntax
    cmp ebx,5
    ja syntax
    mov rdi,[rbp+16]
    call parse_u64
    jc seed_err
    mov rdi,rax
    call new_game
    cmp ebx,5
    jne 1f
    mov rdi,[rbp+32]
    call start_log
    test eax,eax
    jnz exit_bad
1:  call report_start
    mov r12,[rbp+24]
next_op:
    xor r14d,r14d
    movzx edi,byte ptr [r12]
    inc r12
    test edi,edi
    jz exit_ok
    cmp edi,32
    je next_op
    cmp edi,'s'
    je parse_slide
    cmp edi,'@'
    je parse_origin
    cmp edi,'p'
    je parse_pub
    cmp edi,'g'
    je parse_graft
    mov eax,10
    cmp edi,'c'
    je perform
    mov eax,CAL
    cmp edi,'k'
    je perform
    mov eax,PATCH
    cmp edi,'m'
    je perform
    mov eax,REFILL
    cmp edi,'d'
    je perform
    lea eax,[rdi-'0']
    cmp eax,9
    ja bad_op
    jmp perform
parse_origin:
    movzx r14d,byte ptr [r12]
    sub r14d,'0'
    cmp r14d,9
    ja bad_op
    inc r12
    cmp byte ptr [r12],'s'
    je 1f
    movzx eax,byte ptr [r12]
    sub eax,'0'
    cmp eax,9
    ja bad_op
    imul r14d,r14d,10
    add r14d,eax
    inc r12
    cmp byte ptr [r12],'s'
    jne bad_op
1:  inc r12
    inc r14d
    shl r14d,8
parse_slide:
    movzx eax,byte ptr [r12]
    sub eax,'1'
    cmp eax,7
    ja bad_op
    lea eax,[rax*8+16]
    cmp byte ptr [r12+1],'-'
    je 1f
    cmp byte ptr [r12+1],'+'
    jne bad_op
    inc eax
1:  movzx edx,byte ptr [r12+2]
    sub edx,'0'
    cmp edx,2
    ja bad_op
    lea eax,[rax+rdx*2]
    or eax,r14d
    add r12,3
    jmp perform
parse_pub:
    call get_leaf
    add eax,PUBLISH
    jmp perform
parse_graft:
    call get_leaf
    imul eax,eax,10
    add eax,GRAFT
    cmp byte ptr [r12],'a'
    je 1f
    cmp byte ptr [r12],'b'
    jne bad_op
    add eax,5
1:  movzx edx,byte ptr [r12+1]
    sub edx,'0'
    cmp edx,4
    ja bad_op
    add eax,edx
    add r12,2
    jmp perform
get_leaf:
    movzx eax,byte ptr [r12]
    sub eax,'1'
    cmp eax,2
    ja bad_op
    inc r12
    ret
perform:
    mov edi,eax
    call apply
    test eax,eax
    jnz bad_op
    call save_event
    test eax,eax
    jnz exit_bad
    call print_row
    jmp next_op
