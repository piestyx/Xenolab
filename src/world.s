# Xenolab culture dynamics. All values in tenths. SysV AMD64, GNU as.
# No writable globals. The slide, the acceptance gate and the live habitat
# all call the same transition function on caller-owned state.
.intel_syntax noprefix

# Habitat offsets
.equ P, 0
.equ B, 4
.equ F, 8
.equ N, 12
.equ T, 16
.equ U, 20
.equ E, 24

# Recipe. One fixed slot per possible signed edge, 0 means absent.
# Weights stored as magnitudes in hundredths except signed U -> T.
.equ STRAIN, 0
.equ MISSION, 4
.equ FE, 8
.equ UE, 12
.equ EP, 16
.equ TP, 20
.equ TB, 24
.equ BT, 28
.equ NP, 32
.equ FT, 36
.equ LEAK, 40
.equ UT, 44
.equ PN, 48
.equ BN, 52
.equ ATTEMPT, 56
.equ SEED, 64

.section .rodata
# Nine inclusive intervals (FE, UE, EP, TP, TB, BT, NP, FT, reservoir).
# Followed by four equally likely UV threshold weights. Choosing the
# intervals jointly bounds sum(abs(w)) per target by 2.00.
recipes:
    .byte 40,47,108,120,89,92,90,103,88,105,64,73,0,0,0,0,33,36
    .byte 45,42,60,-42
    .byte 30,35,46,49,60,64,63,66,83,103,73,84,66,68,0,0,32,35
    .byte 0,0,0,0
    .byte 30,34,85,98,82,85,104,107,92,112,76,85,0,0,95,110,14,20
    .byte 0,0,0,0
    .byte 90,96,67,70,94,98,90,94,92,111,68,76,0,0,0,0,35,40
    .byte -42,30,36,60
    .byte 32,42,95,105,90,96,91,97,98,112,103,120,0,0,0,0,42,45
    .byte -42,42,45,-42
.text
# Clamp a signed value in eax into [0, 1000]. Uses ecx.
.macro bound
    xor ecx, ecx
    test eax, eax
    cmovs eax, ecx
    mov ecx, 1000
    cmp eax, ecx
    cmova eax, ecx
.endm

# world_tick(recipe*, habitat*, action). Input perturbation, then a single
# ordered tick. Each dependency reads the newest sample.
# r8d = plant, r9d = bacteria, r10d = fungus, r11d = toxin.
.global world_tick
.type world_tick,@function
world_tick:
    push rbx
    xor ebx, ebx
    mov r9d, [rsi+B]
    mov r10d, [rsi+F]
    mov r11d, [rsi+T]
    test edx, edx
    jz .Lenzyme
    cmp edx, 1
    jne 1f
    mov dword ptr [rsi+U], 1000
    jmp .Lenzyme
1:  cmp edx, 2
    jne 2f
    mov dword ptr [rsi+U], 0
    jmp .Lenzyme
2:  cmp edx, 3
    jne 3f
    mov eax, [rsi+N]
    add eax, 200
    bound
    mov [rsi+N], eax
    jmp .Lenzyme
3:  cmp edx, 4
    jne 4f
    lea eax, [r11+200]
    bound
    mov r11d, eax
    jmp .Lenzyme
4:  cmp edx, 5
    jne 5f
    # Unspent neutraliser binds incoming toxin for the rest of this
    # tick. A full dose cannot increase exposure, even in a clean well.
    sub r11d, 200
    jns .Lenzyme
    mov ebx, r11d
    xor r11d, r11d
    jmp .Lenzyme
5:  cmp edx, 6
    jne 6f
    xor r10d, r10d
    jmp .Lenzyme
6:  cmp edx, 7
    jne 7f
    xor r9d, r9d
    jmp .Lenzyme
7:  lea eax, [r10-500]
    bound
    mov r10d, eax

.Lenzyme:
    # Production and denaturation. A step toward the irradiated
    # fungus/UV equilibrium takes one half of the remaining distance.
    mov eax, [rdi+FE]
    imul eax, r10d
    mov ecx, [rdi+UE]
    imul ecx, [rsi+U]
    add eax, ecx
    xor edx, edx
    mov ecx, 104
    div ecx
    bound
    sub eax, [rsi+E]
    cdq
    sub eax, edx
    sar eax, 1
    add [rsi+E], eax

    # Toxin influx, secretion, bacterial scrubbing, UV threshold, decay.
    mov eax, [rdi+FT]
    imul eax, r10d
    mov ecx, [rdi+BT]
    imul ecx, r9d
    sub eax, ecx
    cdq
    mov ecx, 1000
    idiv ecx
    add eax, [rdi+LEAK]
    mov ecx, eax
    mov eax, r11d
    xor edx, edx
    mov r8d, 50
    div r8d
    sub ecx, eax
    # Strong photochemistry after dilution. Below 40, dissolved toxin
    # no longer screens the reservoir. One reaction releases toxin in
    # bright UV, the other leaches in the dark and burns it in light.
    mov eax, [rdi+UT]
    cmp dword ptr [rsi+U], 800
    jae .Lbright
    cmp r11d, 400
    jae 1f
    cmp eax, -40
    jg 1f
    add ecx, 85
    jmp 1f
.Lbright:
    cmp r11d, 400
    jae .Lphoto
    cmp eax, 40
    jl .Lburn
    add ecx, 85
    jmp .Lphoto
.Lburn:
    cmp eax, -40
    jg .Lphoto
    sub ecx, 45
.Lphoto:
    cdq
    mov r8d, 3
    idiv r8d
    add ecx, eax
1:  lea eax, [rcx+r11]
    add eax, ebx
    bound
    mov r11d, eax
    mov [rsi+T], eax

    # Nutrient reservoir, optional consumption or recycling.
    mov r8d, [rsi+P]
    mov eax, [rdi+BN]
    imul eax, r9d
    mov ecx, [rdi+PN]
    imul ecx, r8d
    sub eax, ecx
    cdq
    mov ecx, 5000
    idiv ecx
    add eax, [rsi+N]
    sub eax, 2
    bound
    mov [rsi+N], eax

    # Saturable nutrient uptake, enzyme gain and toxin hazard.
    cmp eax, 500
    mov ecx, 500
    cmova eax, ecx
    imul eax, [rdi+NP]
    lea eax, [rax+rax*4]
    shr eax, 2
    mov ecx, [rdi+EP]
    imul ecx, [rsi+E]
    add eax, ecx
    mov ecx, [rdi+TP]
    imul ecx, r11d
    sub eax, ecx
    cdq
    mov ecx, 1000
    idiv ecx
    lea ebx, [r8+rax-6]
    mov eax, r8d
    xor edx, edx
    mov ecx, 45
    div ecx
    sub ebx, eax
    # Self-shading above 45, membrane damage above 67 toxin.
    sub r8d, 450
    jbe 1f
    shr r8d, 2
    sub ebx, r8d
1:  lea eax, [r11-670]
    test eax, eax
    jle 2f
    xor edx, edx
    mov ecx, 6
    div ecx
    sub ebx, eax
2:  mov eax, ebx
    bound
    mov [rsi+P], eax

    # Mycelium fills available space, limited by its existing load.
    mov eax, r10d
    xor edx, edx
    mov ecx, 5
    div ecx
    mov r8d, eax
    mov eax, 800
    sub eax, r10d
    cdq
    mov ecx, 13
    idiv ecx
    cmp eax, r8d
    cmovg eax, r8d
    add eax, r10d
    mov [rsi+F], eax

    # Dormant spores reseed the scrubbers even after a crash.
    mov eax, r9d
    xor edx, edx
    mov ecx, 40
    div ecx
    sub r9d, eax
    mov eax, r11d
    imul eax, [rdi+TB]
    xor edx, edx
    mov ecx, 1200
    div ecx
    sub r9d, eax
    lea eax, [r9+26]
    bound
    mov [rsi+B], eax
    pop rbx
    ret
.size world_tick,.-world_tick

# Private SplitMix64 stream in rbx. Uniform range by high product.
# edi = base, esi = span, eax = next. Clobbers rax,rdx,rcx.
.Ldraw:
    movabs rcx, 0x9e3779b97f4a7c15
    add rbx, rcx
    mov rax, rbx
    shr rax, 30
    xor rax, rbx
    movabs rcx, 0xbf58476d1ce4e5b9
    imul rax, rcx
    mov rdx, rax
    shr rdx, 27
    xor rax, rdx
    movabs rcx, 0x94d049bb133111eb
    imul rax, rcx
    mov rdx, rax
    shr rdx, 31
    xor rax, rdx
    mul rsi
    lea eax, [rdi+rdx]
    ret

.macro draw first, last
    mov edi, \first
    mov esi, (\last - \first + 1)
    call .Ldraw
.endm

# world_gen(seed, recipe[128], habitat[64]). All padding zeroed for
# deterministic hashing. See docs/world.md for signatures and field layout.
.global world_gen
.type world_gen,@function
world_gen:
    push rbx
    push r12
    push r13
    push r14
    push r15
    mov rbx, rdi
    mov r12, rsi
    mov r13, rdx
    mov rdi, rsi
    xor eax, eax
    mov ecx, 16
    rep stosq
    mov rdi, r13
    mov ecx, 8
    rep stosq
    mov [r12+SEED], rbx
    mov rax, rbx
    xor edx, edx
    mov ecx, 3
    div rcx
    mov [r12+MISSION], edx
    mov rax, rbx
    xor edx, edx
    mov ecx, 5
    div rcx
    mov [r12+STRAIN], edx
    imul r14d, edx, 22
    lea rax, [rip+recipes]
    add r14, rax
.Lcandidate:
    xor r15d, r15d
1:  movzx edi, byte ptr [r14+r15*2]
    movzx esi, byte ptr [r14+r15*2+1]
    sub esi, edi
    inc esi
    call .Ldraw
    mov [r12+FE+r15*4], eax
    inc r15d
    cmp r15d, 9
    jb 1b
    draw 0, 3
    movsx ecx, byte ptr [r14+rax+18]
    mov [r12+UT], ecx
    # One optional feedback edge. Nutrient-dependent worlds always
    # consume stock. No graph exceeds eight edges.
    mov dword ptr [r12+PN], 0
    mov dword ptr [r12+BN], 0
    cmp dword ptr [r12+NP], 0
    jne .Lconsume
    draw 0, 2
    test eax, eax
    jz .Lstart
    cmp eax, 1
    je .Lconsume
    draw 30, 50
    mov [r12+BN], eax
    jmp .Lstart
.Lconsume:
    draw 90, 100
    mov [r12+PN], eax
.Lstart:
    draw 365, 445
    mov [r13+P], eax
    cmp dword ptr [r12+MISSION], 2
    je 1f
    draw 285, 365
    jmp 2f
1:  draw 185, 220
2:  mov [r13+B], eax
    draw 520, 650
    mov [r13+F], eax
    draw 260, 300
    mov [r13+N], eax
    draw 535, 590
    mov [r13+T], eax
    mov dword ptr [r13+U], 500
    draw 260, 380
    mov [r13+E], eax

    call .Laccept
    test eax, eax
    jnz .Ldone
    inc dword ptr [r12+ATTEMPT]
    cmp dword ptr [r12+ATTEMPT], 32
    jb .Lcandidate
    # A single tested draw stream yields a valid fallback across all
    # 15 strain/mission pairs. Preserve both identifiers and seed.
    mov ebx, 2
    jmp .Lcandidate
.Ldone:
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbx
    ret
.size world_gen,.-world_gen

# Acceptance workspace: 64 bytes working copy, 64 bytes branching point
# after three passive ticks, then saved plant deltas. Structural conditions
# are guaranteed by construction. No RNG consumed by the probes.
.macro copy_habitat dst, src
    movdqu xmm0, [\src]
    movdqu xmm1, [\src+16]
    movdqu xmm2, [\src+32]
    movdqu xmm3, [\src+48]
    movdqu [\dst], xmm0
    movdqu [\dst+16], xmm1
    movdqu [\dst+32], xmm2
    movdqu [\dst+48], xmm3
.endm
.macro probe action
    mov rdi, r12
    mov rsi, rsp
    mov edx, \action
    call world_tick
.endm
.macro branch action
    copy_habitat rsp, rsp+64
    .if \action == 61
        probe 6
        probe 1
    .else
        probe \action
    .endif
    .rept 3
        probe 0
    .endr
    mov eax, [rsp+P]
    sub eax, [rsp+64+P]
.endm

.Laccept:
    push rbp
    sub rsp, 144
    copy_habitat rsp, r13
    .rept 3
        probe 0
    .endr
    copy_habitat rsp+64, rsp
    branch 4
    mov eax, [rsp+B]
    sub eax, [rsp+64+B]
    cmp eax, -30
    jg .Lbad

    branch 1
    mov [rsp+128], eax
    cmp dword ptr [r12+STRAIN], 2
    je 1f
    test eax, eax
    js .Lbad
1:  branch 61
    mov [rsp+132], eax
    cdq
    xor eax, edx
    sub eax, edx
    mov ecx, [rsp+128]
    mov edx, ecx
    sar edx, 31
    xor ecx, edx
    sub ecx, edx
    add ecx, 40
    cmp eax, ecx
    jg .Lbad
    mov eax, [r12+STRAIN]
    cmp eax, 3
    je .Lsymbiosis
    cmp eax, 1
    je .Lnutrient
    test eax, eax
    jnz .Lstability
    branch 3
    add eax, 5
    cmp eax, [rsp+128]
    jg .Lbad
    jmp .Lstability
.Lsymbiosis:
    branch 6
    add eax, [rsp+128]
    sub eax, [rsp+132]
    cmp eax, 10
    jl .Lbad
    jmp .Lstability
.Lnutrient:
    branch 3
    mov [rsp+136], eax
    sub eax, [rsp+128]
    cmp eax, 10
    jl .Lbad
    branch 0
    add eax, 30
    cmp eax, [rsp+136]
    jg .Lbad
.Lstability:
    # A rare high bacterial load can start a self-sustaining burn
    # before the first intervention. Reject a lamp-only recovery.
    cmp dword ptr [r12+UT], 0
    jge .Lambient
    copy_habitat rsp, r13
    mov ebp, 30
.Lbright_probe:
    probe 1
    cmp dword ptr [rsp+P], 600
    jae .Lbad
    cmp dword ptr [rsp+T], 400
    jb .Lbad
    dec ebp
    jnz .Lbright_probe
.Lambient:
    # First three ticks cannot saturate from initial conditions.
    copy_habitat rsp, rsp+64
    mov ebp, 3
    xor r15d, r15d
.Lpassive:
    probe 0
    inc ebp
    cmp dword ptr [rsp+P], 950
    jae 1f
    xor r15d, r15d
    jmp 2f
1:  inc r15d
    cmp r15d, 30
    ja .Lbad
2:  cmp ebp, 30
    jne 4f
    mov ecx, P
3:  mov eax, [rsp+rcx]
    sub eax, [r13+rcx]
    cdq
    xor eax, edx
    sub eax, edx
    cmp eax, 50
    jae 4f
    cmp ecx, T
    je .Lbad
    cmp ecx, B
    mov ecx, T
    je 3b
    mov ecx, B
    jmp 3b
4:  cmp ebp, 80
    jb .Lpassive
    mov eax, 1
    jmp .Lfinish
.Lbad:
    xor eax, eax
.Lfinish:
    add rsp, 144
    pop rbp
    ret
.section .note.GNU-stack,"",@progbits
