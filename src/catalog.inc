# Recent flights in the working directory. The 64 newest plausible headers
# are replayed, with filename order breaking timestamp ties. Verification
# rebuilds game and replay_buf, so only refresh away from a live flight.
.equ C_NAME,0                   # xeno-0123456789abcdef.xlog + NUL
.equ C_CASE,27                  # byte, 0 for a regular flight
.equ C_OUTCOME,28
.equ C_SEED,32                  # qword
.equ C_USED,40
.equ C_HOLD,44
.equ C_TICK,48
.equ C_NSEC,52
.equ C_SEC,56                   # signed qword
.equ C_LIMIT,64
.equ C_EVENTS,40               # same upper bound as verify_file
.equ C_LOG_SIZE,32+16*C_EVENTS
.section .rodata
cat_cwd: .asciz "."
.section .bss
.balign 8
catalog_count:  .skip 4
catalog_active: .skip 4         # Continue index, or -1
catalog:        .skip (C_LIMIT+1)*64  # extra slot catches displaced tail
cat_stat:       .skip 144       # Linux x86-64 struct stat
cat_header:     .skip 32
cat_entries:    .skip 8192
cat_sealed:     .skip C_LIMIT*C_LOG_SIZE
.text

# catalog_refresh() -> eax verified count. r15 points past the last candidate.
catalog_refresh:
    push rbx
    push r12
    push r13
    push r14
    push r15
    mov dword ptr [catalog_active],-1
    mov r15d,offset catalog
    mov eax,2
    mov edi,offset cat_cwd
    mov esi,0x10000              # O_RDONLY | O_DIRECTORY
    syscall
    test eax,eax
    js .Lcat_verify
    mov r12d,eax
.Lcat_batch:
    mov eax,217                  # getdents64
    mov edi,r12d
    mov esi,offset cat_entries
    mov edx,8192
    syscall
    cmp rax,-4
    je .Lcat_batch
    test eax,eax
    jle .Lcat_done
    mov r13d,esi
    lea r14,[rsi+rax]
.Lcat_next:
    cmp r13,r14
    jae .Lcat_batch
    # linux_dirent64: u16 reclen, u8 type, filename at offsets 16,18,19.
    movzx eax,word ptr [r13+16]
    lea rbx,[r13+19]
    add r13,rax
    cmp eax,46                   # room for all 26 filename bytes and NUL
    jb .Lcat_next
    mov al,[rbx-1]
    test al,al                   # DT_UNKNOWN, fall back to fstat
    jz .Lcat_name
    cmp al,8                     # DT_REG
    jne .Lcat_next
.Lcat_name:
    cmp dword ptr [rbx],0x6f6e6578     # "xeno"
    jne .Lcat_next
    cmp byte ptr [rbx+4],'-'
    jne .Lcat_next
    cmp byte ptr [rbx+21],'.'
    jne .Lcat_next
    cmp dword ptr [rbx+22],0x676f6c78  # "xlog"
    jne .Lcat_next
    cmp byte ptr [rbx+26],0
    jne .Lcat_next
    mov ecx,16
.Lcat_hex:
    mov al,[rbx+rcx+4]
    sub al,'0'
    cmp al,9
    jbe .Lcat_digit
    sub al,'a'-'0'
    cmp al,5
    ja .Lcat_next
.Lcat_digit:
    loop .Lcat_hex
    mov eax,2
    mov rdi,rbx
    mov esi,0x20900              # O_NOFOLLOW | O_NONBLOCK | O_NOCTTY
    syscall
    test eax,eax
    js .Lcat_next
    mov edi,eax
    mov eax,5                    # fstat on the opened file
    mov esi,offset cat_stat
    syscall
    test eax,eax
    js .Lcat_skip
    mov ax,[cat_stat+24]
    and ax,0xf000
    cmp ax,0x8000
    jne .Lcat_skip
.Lcat_read:
    xor eax,eax
    mov esi,offset cat_header
    mov edx,32
    syscall
    cmp eax,-4
    je .Lcat_read
    cmp eax,32
    jne .Lcat_skip
    mov eax,[magic]              # verify_file checks the full rules tag
    cmp [cat_header],eax
    jne .Lcat_skip
    mov rax,[cat_header+24]
    cmp rax,C_EVENTS
    ja .Lcat_skip
    shl eax,4
    add eax,32
    cmp [cat_stat+48],rax
    jne .Lcat_skip
    mov eax,3
    syscall

    # Bounded insertion sort by mtime descending, then ascending name.
    mov rdx,[cat_stat+88]
    mov r8d,[cat_stat+96]
    mov r10,r15
.Lcat_seek:
    cmp r10d,offset catalog
    je .Lcat_insert
    cmp rdx,[r10-64+C_SEC]
    jl .Lcat_insert
    jg .Lcat_shift
    cmp r8d,[r10-64+C_NSEC]
    jb .Lcat_insert
    ja .Lcat_shift
    mov rsi,rbx
    lea rdi,[r10-64]
    mov ecx,27
    repe cmpsb
    jae .Lcat_insert
.Lcat_shift:
    mov rdi,r10
    sub r10,64
    mov rsi,r10
    mov ecx,8
    rep movsq
    jmp .Lcat_seek
.Lcat_insert:
    mov rdi,r10
    mov rsi,rbx
    mov ecx,27
    rep movsb
    # While sorting, keep the untrusted mission digit alongside the name.
    mov eax,-1
    cmp byte ptr [cat_header+6],'M'
    jne 1f
    movzx eax,byte ptr [cat_header+7]
    sub al,'0'
1:  mov [r10+C_CASE],al
    mov [r10+C_SEC],rdx
    mov [r10+C_NSEC],r8d
    cmp r15d,offset catalog+C_LIMIT*64
    jae .Lcat_older
    add r15,64
    jmp .Lcat_next
.Lcat_older:
    # The row at r15 just fell outside Flight Records. A verified rescue
    # still counts there, however many expeditions came after it.
    movzx eax,byte ptr [r15+C_CASE]
    cmp eax,6
    ja .Lcat_next
    bt [rescued],eax
    jc .Lcat_next
    mov rdi,r15
    call verify_file
    test eax,eax
    jnz .Lcat_next
    call count_rescue
    jmp .Lcat_next
.Lcat_skip:
    mov eax,3
    syscall
    jmp .Lcat_next
.Lcat_done:
    mov eax,3
    mov edi,r12d
    syscall

    # Compact in order. Rebuild each row's progress from verified events.
.Lcat_verify:
    mov r12d,offset catalog
    mov r13,r12
    mov r14d,offset cat_sealed
.Lcat_flight:
    cmp r12,r15
    jae .Lcat_return
    mov rdi,r12
    call verify_file
    test eax,eax
    jnz .Lcat_advance
    call count_rescue
    mov rdi,r13
    mov rsi,r12
    mov ecx,8
    rep movsq
    mov al,[detected_case]
    mov [r13+C_CASE],al
    mov rax,[seed]
    mov [r13+C_SEED],rax
    mov eax,[tick]
    mov [r13+C_TICK],eax
    mov eax,[used]
    mov [r13+C_USED],eax
    mov eax,[hold]
    mov [r13+C_HOLD],eax
    mov eax,[outcome]
    mov [r13+C_OUTCOME],eax
    cmp dword ptr [catalog_active],-1
    jne .Lcat_store
    test eax,eax
    jz .Lcat_live

    # Cache only verified wins and losses that precede the Continue choice.
    mov edi,r14d
    mov esi,offset replay_buf
    mov ecx,[replay_buf+24]
    lea ecx,[rcx*2+4]
    rep movsq
    add r14,C_LOG_SIZE
    jmp .Lcat_store

    # Continuing makes a copy. Keep the source selectable on the shelf, but
    # skip it for Continue if a newer sealed flight contains the whole prefix.
.Lcat_live:
    mov r8d,offset cat_sealed
.Lcat_check:
    cmp r8,r14
    jae .Lcat_choose
    mov esi,offset replay_buf
    mov rdi,r8
    mov ecx,3                    # rules/mission, seed, initial state hash
    repe cmpsq
    jne .Lcat_other
    mov ecx,[rsi]                # the sealed flight must have more events
    cmp ecx,[rdi]
    jae .Lcat_other
    add rsi,8
    add rdi,8
    add ecx,ecx                  # two qwords per event
    jz .Lcat_store               # empty prefix
    repe cmpsq
    je .Lcat_store
.Lcat_other:
    add r8,C_LOG_SIZE
    jmp .Lcat_check
.Lcat_choose:
    mov eax,r13d
    sub eax,offset catalog
    shr eax,6
    mov [catalog_active],eax
.Lcat_store:
    add r13,64
.Lcat_advance:
    add r12,64
    jmp .Lcat_flight
.Lcat_return:
    mov eax,r13d
    sub eax,offset catalog
    shr eax,6
    mov [catalog_count],eax
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbx
    ret

count_rescue:
    cmp dword ptr [outcome],1
    jne 1f
    mov eax,[detected_case]
    bts [rescued],eax
1:  ret
