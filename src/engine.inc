# All gameplay state (and ONLY that state) lives between game and game_end.
# 64-byte history records. Row zero is the wreck as found.
.equ H_TICK,24
.equ H_HOLD,28
.equ H_DIRT,32
.equ H_USED,36
.equ H_OP,40
.equ H_BIO,44
.equ H_CHEM,48
.equ H_DOSES,52
.equ H_FUNDS,56
# Notebook leaf, 512 bytes. Two rows of seven 24-byte observations.
.equ A_TAG,0
.equ A_STEP,4
.equ A_EARN,8
.equ A_PUB,12
.equ A_DIFF,16
.equ A_NOISE,20
.equ A_LEFT,24
.equ A_RIGHT,192
.equ A_STOCK,360           # two end-state biopsies, never rendered directly
.equ RESEARCH,8
.equ PUBLISH,80
.equ GRAFT,83
.equ CAL,113
.equ PATCH,114
.equ REFILL,115
.section .bss
.balign 16
game:
seed:     .skip 8
recipe:   .skip 128
.equ kind,recipe
.equ goal,recipe+4
live:     .skip 64
reading:  .skip 24
bio_err:  .skip 4
chem_err: .skip 4
tick:     .skip 4
used:     .skip 4
hold:     .skip 4
dirt:     .skip 4
outcome:  .skip 4           # 0 running, 1 saved, 2 out of power, 3 breach
nslides:  .skip 4
tested:   .skip 4
grafted:  .skip 4
credits:  .skip 4
calib:    .skip 4
seal:     .skip 4
doses:    .skip 4
event_no: .skip 4
last_op:  .skip 4
chain:    .skip 8
slides:   .skip 3*512
game_end:
history:  .skip 48*64
archive:  .skip 31*64      # prior sealed drops; indexed by habitat tick
work:     .skip 64
.section .rodata
risk: .byte 0,0,0,1,2,1,1,1,3,0,0
# Error ceiling by band (live, scan), then calibration level.
bounds: .byte 5,4,3, 8,6,5, 11,9,7, 2,2,1, 3,2,2, 5,4,3
.text
new_game:                              # rdi seed
    push rdi
    xor eax,eax
    mov edi,offset game
    mov ecx,game_end-game
    rep stosb
    pop rdi
    mov [seed],rdi
    mov esi,offset recipe
    mov edx,offset live
    call world_gen
    mov dword ptr [doses],1
    mov dword ptr [dirt],12
    mov dword ptr [last_op],-1
    call read_live
    jmp snapshot

# Hash counter coordinates instead of drawing from a shared RNG. The same tick
# always has the same instrument offset. Both wells share common-mode error.
# edi instrument mode (0 live, 9 scan) -> eax error in display units.
bound:
    mov eax,[dirt]
    cmp eax,20
    jb 1f
    add edi,3
    cmp eax,30
    jb 1f
    add edi,3
1:  add edi,[calib]
    movzx eax,byte ptr bounds[rdi]
    ret

read_live:
    xor edi,edi
    call bound
    mov [bio_err],eax
    mov [chem_err],eax
    mov r8d,[tick]
    mov edi,offset live
    mov esi,offset reading
    xor edx,edx
    mov ecx,6
    jmp measure
# rdi habitat, rsi output, edx first, ecx end, r8d time key, eax bound
measure:
    mov r9d,eax
    mov r10d,edx
    imul r8,r8,0x31c46571
    xor r8,[seed]
    mov rax,0x1d23f47cb9568ae1
    xor r8,rax
1:  imul r11,r10,0x5bd1e995
    xor r11,r8
    mov rax,r11
    shr rax,30
    xor r11,rax
    mov rax,0xbf58476d1ce4e5b9
    imul r11,rax
    mov rax,r11
    shr rax,27
    xor r11,rax
    mov rax,0x94d049bb133111eb
    imul rax,r11
    shr rax,32
    lea r11d,[r9+r9+1]
    xor edx,edx
    div r11d
    sub edx,r9d
    mov r11d,edx
    cmp r10d,5
    jne 2f
    xor r11d,r11d                  # mechanical lamp setting
2:  mov eax,[rdi+r10*4]
    add eax,5
    imul eax,eax,52429
    shr eax,19
    add eax,r11d
    xor edx,edx
    test eax,eax
    cmovs eax,edx
    mov edx,100
    cmp eax,edx
    cmova eax,edx
    mov [rsi+r10*4],eax
    inc r10d
    cmp r10d,ecx
    jb 1b
    ret

snapshot:
    # Never take new material for a scan or paper at the same tick.
    mov eax,[tick]
    shl eax,6
    lea rdi,archive[rax]
    mov esi,offset live
    mov ecx,8
    rep movsq
    mov eax,[event_no]
    shl eax,6
    lea rdi,history[rax]
    mov esi,offset reading
    mov ecx,6
    rep movsd
    .irp name,tick,hold,dirt,used,last_op,bio_err,chem_err,doses,credits
        mov eax,[\name]
        stosd
    .endr
    mov rax,0xcbf29ce484222325
    mov rdx,0x100000001b3
    mov esi,offset game
1:  movzx ecx,byte ptr [rsi]
    xor rax,rcx
    imul rax,rdx
    inc esi
    cmp esi,offset game_end
    jb 1b
    mov [chain],rax
    ret

# Accepted commands only. Errors are side-effect-free. Return index into UI
# error strings. Maximum number of records is 30 actions + 4 free purchases.
# Trial bits 8..12 optionally give the one-based index of an archived tick.
apply:
    push rbx
    mov ebx,edi
    mov eax,1
    cmp dword ptr [outcome],0
    jne rejected
    cmp ebx,255
    jbe 1f
    mov edx,ebx
    shr edx,8
    cmp edx,[tick]
    ja rejected
    movzx edi,bl
    cmp edi,RESEARCH+8
    jb rejected
    cmp edi,PUBLISH
    jb assay
    jmp rejected
1:
    cmp ebx,10
    jbe ordinary
    cmp ebx,RESEARCH+8
    jb rejected
    cmp ebx,PUBLISH
    jb assay
    cmp ebx,GRAFT
    jb publish
    cmp ebx,CAL
    jb graft
    cmp ebx,REFILL
    ja rejected
    mov ecx,2
    cmp ebx,REFILL
    je buy_dose
    mov eax,7
    lea rdx,[rbx-CAL]
    mov esi,[calib+rdx*4]
    cmp esi,2
    jae rejected
    shl ecx,1                      # 2,4
    test esi,esi
    jnz 1f
    shr ecx,1
1:  mov eax,6
    cmp [credits],ecx
    jb rejected
    inc dword ptr [calib+rdx*4]
    jmp spend
buy_dose:
    mov eax,6
    cmp [credits],ecx
    jb rejected
    inc dword ptr [doses]
spend:
    sub [credits],ecx
    jmp accepted
publish:
    lea edi,[rbx-PUBLISH]
    cmp edi,[nslides]
    jae rejected
    shl edi,9
    mov eax,5
    cmp dword ptr slides[rdi+A_PUB],0
    jne rejected
    inc dword ptr slides[rdi+A_PUB]
    mov eax,slides[rdi+A_EARN]
    add [credits],eax
    jmp charged
graft:
    mov eax,8
    cmp dword ptr [grafted],0
    jne rejected
    lea eax,[rbx-GRAFT]
    mov ecx,10
    xor edx,edx
    div ecx
    cmp eax,[nslides]
    jae invalid
    shl eax,9
    cmp edx,5
    jb 1f
    sub edx,5
    add eax,64
1:  mov eax,slides[rax+rdx*4+A_STOCK]
    mov live[rdx*4],eax
    mov [grafted],ebx
    mov edi,8
    call soil
    xor edx,edx
    jmp forward
ordinary:
    cmp ebx,9
    jae scan
    cmp ebx,5
    jne 1f
    mov eax,2
    cmp dword ptr [doses],0
    je rejected
    dec dword ptr [doses]
1:  movzx edi,byte ptr risk[rbx]
    call soil
    mov edx,ebx
forward:
    mov edi,offset recipe
    mov esi,offset live
    call world_tick
    inc dword ptr [tick]
    call read_live
    jmp evaluate
scan:
    mov edi,9
    call bound
    xor edx,edx
    mov ecx,3
    cmp ebx,10
    je 1f
    mov [bio_err],eax
    jmp 2f
1:  mov edx,3
    mov ecx,5
    mov [chem_err],eax
2:  mov edi,offset live
    mov esi,offset reading
    mov r8d,[tick]
    call measure
evaluate:
    mov eax,[goal]
    test eax,eax
    jnz 1f
    cmp dword ptr [live],600
    jae good
    jmp bad
1:  cmp eax,1
    jne 2f
    cmp dword ptr [live+16],150
    jbe good
    jmp bad
2:  cmp dword ptr [live],250
    jb bad
    cmp dword ptr [live+4],250
    jae good
bad:
    mov dword ptr [hold],0
    jmp charged
good:
    inc dword ptr [hold]
charged:
    inc dword ptr [used]
    mov eax,1
    cmp dword ptr [hold],3
    jae resolve
    mov eax,3
    cmp dword ptr [dirt],40
    jae resolve
    dec eax
    cmp dword ptr [used],30
    jb accepted
resolve:
    mov [outcome],eax
accepted:
    mov [last_op],ebx
    inc dword ptr [event_no]
    call snapshot
    xor eax,eax
rejected:
    pop rbx
    ret
invalid:
    mov eax,1
    jmp rejected
soil:
    sub edi,[seal]
    jbe 1f
    add [dirt],edi
1:  ret

# Trial encoding: 8 + treatment*8 + channel*2 + (predict up).
# Pinned channels 0 plant, 1 bacteria, 2 toxin. No self-predictions.
valid_pin:
    mov eax,edi
    shr eax,3
    sub eax,1
    and edi,6
    cmp edi,6
    je 3f
    cmp edi,2
    jne 1f
    cmp eax,7
    je 3f
1:  cmp edi,4
    jne 2f
    cmp eax,4
    je 3f
    cmp eax,5
    je 3f
2:  xor eax,eax
    ret
3:  mov eax,9
    ret
assay:
    call valid_pin
    test eax,eax
    jnz rejected
    mov eax,3
    cmp dword ptr [nslides],3
    jae rejected
    movzx edx,bl
    shr edx,3
    sub edx,1
    mov eax,4
    bts [tested],edx
    jc rejected
    push r12
    push r13
    push r14
    push r15
    mov r12d,[nslides]
    shl r12d,9
    add r12d,offset slides
    movzx eax,bl
    mov [r12+A_TAG],eax
    mov eax,ebx
    shr eax,8
    dec eax
    jns 1f
    mov eax,[tick]
1:
    mov [r12+A_STEP],eax
    mov edi,3
    call soil
    mov edi,9
    call bound
    mov [r12+A_NOISE],eax
    xor r13d,r13d
    lea r14,[r12+A_LEFT]
.Lwell:
    mov esi,[r12+A_STEP]
    shl esi,6
    add esi,offset archive
    mov edi,offset work
    mov ecx,8
    rep movsq
    xor r15d,r15d
.Lgrow:
    test r15d,r15d
    jz .Lsample
    mov edi,offset recipe
    mov esi,offset work
    xor edx,edx
    cmp r15d,1
    jne 1f
    test r13d,r13d
    jz 1f
    movzx edx,bl
    shr edx,3
    sub edx,1
1:  call world_tick
.Lsample:
    mov edi,offset work
    mov rsi,r14
    xor edx,edx
    mov ecx,6
    mov r8d,[r12+A_STEP]
    add r8d,r15d
    add r8d,0x40000000
    mov eax,[r12+A_NOISE]
    call measure
    add r14,24
    inc r15d
    cmp r15d,7
    jb .Lgrow
    mov esi,offset work
    lea rdi,[r12+r13+A_STOCK]
    mov ecx,8
    rep movsq
    add r13d,64
    cmp r13d,128
    jb .Lwell
    mov ecx,ebx
    and ecx,6
    cmp ecx,4
    jne 1f
    mov ecx,8
1:  mov eax,[r12+rcx*2+A_RIGHT+144]
    sub eax,[r12+rcx*2+A_LEFT+144]
    mov [r12+A_DIFF],eax
    mov edx,1
    cmp eax,2
    jge 2f
    cmp eax,-2
    jg 3f
2:  inc edx
    shr eax,31
    xor eax,ebx
    and eax,1
    add edx,eax
3:  mov [r12+A_EARN],edx
    inc dword ptr [nslides]
    pop r15
    pop r14
    pop r13
    pop r12
    jmp charged
