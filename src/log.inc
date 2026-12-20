# XLAB v1. Header = 8-byte rules tag, seed, initial hash, record count.
# 16-byte records = op:u32, ordinal:u32, chained state hash:u64.
# A complete log has exactly the declared number of records.
.section .data
logfd: .long -1
logname: .ascii "xeno-"
lognum: .ascii "0000000000000000"
        .asciz ".xlog"
.section .rodata
magic: .ascii "XLAB01R2"
fieldhead: .ascii "event op hash tick used hold leak outcome doses credits plant bacteria fungus feed toxin uv bio_err chem_err trials last_delta award a_plant b_plant a_bacteria b_bacteria a_fungus b_fungus a_feed b_feed a_toxin b_toxin slide_err\n"
.equ flen,.-fieldhead
hexchars: .ascii "0123456789abcdef"
divmsg: .asciz "Replay divergence at event "
okmsg: .asciz "Replay verified\n"
filerr: .asciz "Cannot create log (use a new filename)\n"
badlog: .asciz "Invalid, incomplete or unsupported Xenolab log\n"
badaction: .asciz "Invalid operation at event "
.section .bss
.balign 8
header: .skip 32
record: .skip 16
saved_error: .skip 4
detected_case: .skip 4
bad_event: .skip 4
replay_buf: .skip 1024
line: .skip 512
.text
# edi fd, rsi ptr, edx count. Zero on success. Report stream errors are fatal.
write_all:
    mov eax,1
    syscall
    cmp rax,-4
    je write_all
    test rax,rax
    jle 1f
    add rsi,rax
    sub rdx,rax
    jnz write_all
    xor eax,eax
    ret
1:  cmp edi,1
    je exit_bad
    mov eax,-1
    ret
puterr:
    mov edi,2
    jmp putz
putout:
    mov edi,1
putz:
    xor edx,edx
1:  cmp byte ptr [rsi+rdx],0
    je write_all
    inc edx
    jmp 1b
# Decimal conversion to rdi, no terminator; returns end in rdi.
decimal:
    mov ecx,10
    xor r8d,r8d
1:  xor edx,edx
    div rcx
    push rdx
    inc r8d
    test rax,rax
    jnz 1b
2:  pop rax
    add al,'0'
    stosb
    dec r8d
    jnz 2b
    ret
hex64:
    mov ecx,16
1:  rol rax,4
    mov edx,eax
    and edx,15
    mov dl,hexchars[rdx]
    mov [rdi],dl
    inc rdi
    loop 1b
    ret
field:
    mov byte ptr [rdi],' '
    inc rdi
    test eax,eax
    jns decimal
    neg eax
    mov byte ptr [rdi],'-'
    inc rdi
    jmp decimal
print_row:
    mov edi,offset line
    mov eax,[event_no]
    call decimal
    mov eax,[last_op]
    call field
    mov byte ptr [rdi],' '
    inc rdi
    mov rax,[chain]
    call hex64
    .irp f,tick,used,hold,dirt,outcome,doses,credits,reading,reading+4,reading+8,reading+12,reading+16,reading+20,bio_err,chem_err,nslides
        mov eax,[\f]
        call field
    .endr
    mov eax,[nslides]
    test eax,eax
    jz 1f
    dec eax
    shl eax,9
    mov eax,slides[rax+A_DIFF]
1:  call field
    mov eax,[nslides]
    test eax,eax
    jz 2f
    dec eax
    shl eax,9
    mov eax,slides[rax+A_EARN]
2:  call field
    mov r9d,[nslides]
    test r9d,r9d
    jz 3f
    dec r9d
    shl r9d,9
    add r9d,offset slides
3:  .irp pos,168,336,172,340,176,344,180,348,184,352,A_NOISE
        xor eax,eax
        test r9d,r9d
        jz 4f
        mov eax,[r9+\pos]
4:      call field
    .endr
    mov al,10
    stosb
    mov edx,edi
    sub edx,offset line
    mov esi,offset line
    mov edi,1
    jmp write_all
report_start:
    mov edi,1
    mov esi,offset fieldhead
    mov edx,flen
    call write_all
    jmp print_row

close_log:
    mov edi,-1
    xchg edi,[logfd]
    test edi,edi
    js 1f
    mov eax,3
    syscall
1:  ret
start_log:
    mov eax,2
    mov esi,0xc1                   # WRONLY | CREAT | EXCL
    mov edx,384
    syscall
    test rax,rax
    js io_fail
    cmp eax,3
    jae 1f
    # If a standard stream was closed, keep stdout/stderr off the new file.
    mov edi,eax
    mov eax,72
    xor esi,esi
    mov edx,3
    syscall
    push rax
    mov eax,3
    syscall
    pop rax
    test rax,rax
    js io_fail
1:
    mov [logfd],eax
    mov edi,eax
    cmp dword ptr [fork_pending],0
    jne .Lfork
    cmp dword ptr [event_no],0
    jne .Lfork
    mov rax,[magic]
    mov [header],rax
    mov rax,[seed]
    mov [header+8],rax
    mov rax,[chain]
    mov [header+16],rax
    mov qword ptr [header+24],0
    mov esi,offset header
    mov edx,32
    jmp .Lcommit_header
.Lfork:
    # A verified continuation preserves the original log and starts a
    # second one from its byte-exact prefix.
    mov esi,offset replay_buf
    mov edx,[replay_buf+24]       # excludes the first move after Continue
    shl edx,4
    add edx,32
.Lcommit_header:
    call write_all
    test eax,eax
    js io_fail
    xor eax,eax
    ret
save_event:
    mov edi,[logfd]
    test edi,edi
    js .Lskipwrite
    mov eax,[last_op]
    mov [record],eax
    mov eax,[event_no]
    mov [record+4],eax
    mov [header+24],eax
    mov rax,[chain]
    mov [record+8],rax
    mov esi,offset record
    mov edx,16
    call write_all
    test eax,eax
    js io_fail
    mov eax,18                     # pwrite64 count, leaves offset unchanged
    mov edi,[logfd]
    mov esi,offset header+24
    mov edx,8
    mov r10d,24
    syscall
    cmp eax,8
    jne io_fail
.Lskipwrite:
    xor eax,eax
    ret
io_fail:
    call close_log
    mov dword ptr [saved_error],1
    mov esi,offset filerr
    call puterr
    mov eax,1
    ret

# CLI verification prints rows. The flight deck uses the same verifier silently.
replay:
    call verify_file
    test eax,eax
    jz 1f
    cmp eax,2
    jne malformed
    mov esi,offset divmsg
    mov r12d,[bad_event]
    jmp show_index
1:  cmp dword ptr [reopen],0
    jne resume_ui
    mov esi,offset okmsg
    call putout
    jmp exit_ok

# verify_file(path) -> 0 valid, 1 malformed, 2 divergence. On success the
# game, trace, drops and replay_buf are ready for a byte-exact continuation.
verify_file:
    push rbp
    push rbx
    push r12
    push r13
    mov dword ptr [detected_case],0
    mov eax,2
    xor esi,esi
    cmp dword ptr [reopen],2
    jne 1f
    mov esi,0x20900               # catalogue: local regular files only
1:  xor edx,edx
    syscall
    test rax,rax
    js .Lmalformed
    mov edi,eax
    cmp dword ptr [reopen],2
    jne 1f
    call catalog_regular
    jne .Lread_failed
1:
    xor ebp,ebp
1:  xor eax,eax
    lea rsi,replay_buf[rbp]
    mov edx,1024
    sub edx,ebp
    syscall
    cmp rax,-4
    je 1b
    test rax,rax
    js .Lread_failed
    jz 2f
    add ebp,eax
    cmp ebp,1024
    jb 1b
.Lread_failed:
    xor ebp,ebp
2:  mov eax,3
    syscall
    cmp ebp,32
    jb .Lmalformed
    mov rbx,[replay_buf+24]
    cmp rbx,40
    ja .Lmalformed
    mov rax,[magic]
    cmp [replay_buf],rax
    je .Lrules_ok
    call validate_case
    test eax,eax
    jnz .Lmalformed
.Lrules_ok:
    mov rdi,[replay_buf+8]
    call new_game
    cmp dword ptr [reopen],0
    jne 5f
    call report_start
5:  xor r12d,r12d
    mov rax,[chain]
    cmp [replay_buf+16],rax
    jne .Ldivergent
    mov r13d,32
3:  cmp r12d,ebx
    je 4f
    inc r12d
    add r13d,16
    cmp r13d,ebp
    ja .Ldivergent
    cmp replay_buf[r13-12],r12d
    jne .Ldivergent
    mov edi,replay_buf[r13-16]
    call apply
    test eax,eax
    jnz .Ldivergent
    mov rax,[chain]
    cmp replay_buf[r13-8],rax
    jne .Ldivergent
    cmp dword ptr [reopen],0
    jne 3b
    call print_row
    jmp 3b
4:  cmp ebp,r13d
    jne .Lmalformed
    xor eax,eax
    jmp .Lverified
.Ldivergent:
    mov [bad_event],r12d
    mov eax,2
    jmp .Lverified
.Lmalformed:
    mov eax,1
.Lverified:
    pop r13
    pop r12
    pop rbx
    pop rbp
    ret
bad_op:
    mov esi,offset badaction
    mov r12d,[event_no]
    inc r12d
show_index:
    call puterr
    mov edi,offset line
    mov eax,r12d
    call decimal
    mov word ptr [rdi],10
    mov esi,offset line
    jmp die
malformed:
    mov esi,offset badlog
    jmp die
