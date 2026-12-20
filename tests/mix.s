# A second entry point for offline PCM tests. Assemble the game unchanged,
# call its controls and use the same mixer as the X11 poll loop.
.include "src/main.s"
.bss
samples: .skip 816*4
.text
.global test_mix
test_mix:
    cld
    cmp qword ptr [rsp],4
    jne exit_bad
    mov rdi,[rsp+32]
    call parse_u64
    jc exit_bad
    dec rax
    cmp rax,815
    ja exit_bad
    lea ebp,[rax+1]
    mov dword ptr [no_save],1
    mov rdi,[rsp+16]
    call start_selection
    mov dword ptr [sound_mode],2
    call mix_reset
    mov r12,[rsp+24]
.Lsteps:
    movzx edi,byte ptr [r12]
    inc r12
    test edi,edi
    jz exit_ok
    cmp edi,'.'
    je .Lrender_mix
    cmp edi,'_'
    jne 1f
    mov edi,13
1:  cmp edi,'~'
    jne 2f
    mov edi,27
2:  call ui_key
.Lrender_mix:
    call ui_draw
    # 34 ms at 24000 Hz. Subdivide at arbitrary request boundaries.
    mov r13d,816
.Lblocks:
    mov r14d,ebp
    cmp r14d,r13d
    cmova r14d,r13d
    mov esi,r14d
    mov edi,offset samples
    call mix_frames
    lea edx,[r14*4]
    mov esi,offset samples
    mov edi,1
    call write_all
    sub r13d,r14d
    jnz .Lblocks
    jmp .Lsteps
