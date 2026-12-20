# Optional audio output for X11. Native Pulse protocol 15 on the local
# Unix socket only. No helpers, shared memory, cookie file or input stream.
# sound_mode = 0 headless, 1 connecting, 2 playing, 3 muted, 4 offline.
.global sound_mode, sound_switch
.extern mix_reset, mix_frames
.section .rodata
audio_env: .asciz "XENOLAB_AUDIO="
run_env:   .asciz "XDG_RUNTIME_DIR="
suffix:    .asciz "/pulse/native"
.equ suffix_len,.-suffix

# Packet descriptor (20 bytes), command, tag and native tagstruct values.
.macro be32 n
    .byte ((\n)>>24)&255, ((\n)>>16)&255, ((\n)>>8)&255, (\n)&255
.endm
.macro uint32 n
    .byte 'L'
    be32 \n
.endm
.macro command end,op,tag
.Lpacket\@:
    be32 \end-.Lpacket\@-20
    .long -1,0,0,0
    uint32 \op
    uint32 \tag
.endm
.macro property key
    .ascii "Pt\key\0"
    uint32 8
    .byte 'x'
    be32 8
    .ascii "Xenolab\0N"
.endm
greeting:
    command .Lname_packet,8,0                # AUTH by same UID on the local socket
    uint32 15
    .byte 'x'
    be32 256
    .zero 256
.Lname_packet:
    command .Lplay_packet,9,1                 # SET_CLIENT_NAME
    property application.name
.Lplay_packet:
    command .Lhello_end,3,2                # CREATE_PLAYBACK_STREAM
    .byte 'a',3,2                  # stereo, signed 16-bit little-endian
    be32 24000
    .byte 'm',2,1,2                # front left, front right
    uint32 -1
    .byte 'N'                      # default output
    uint32 16384                   # maxlength
    .byte '0'                      # uncorked
    uint32 7680                    # 80 ms target and prebuffer
    uint32 7680
    uint32 1536                    # 16 ms minimum request
    uint32 0
    .byte 'v',2
    be32 65536
    be32 65536
    .ascii "000000000"
    property media.name
    .ascii "00000"                 # including volume_set=false
.Lhello_end:
.equ hello_bytes,.-greeting
.purgem be32
.purgem uint32
.purgem command
.purgem property

.section .bss
sound_mode: .skip 4
audio_path: .skip 110
opening:    .skip 8
received:   .skip 4
control:    .skip 4096
packet:     .skip 20
pcm:        .skip 16384
.text
sound_setup:
    mov edi,offset run_env
    call lookup
    test rax,rax
    jz .Lpreference
    cmp byte ptr [rax],'/'
    jne .Lpreference
    mov rsi,rax
    mov edi,offset audio_path+2
    mov ecx,109-suffix_len
1:  lodsb
    test al,al
    jz 2f
    stosb
    loop 1b
    jmp .Lpreference
2:  mov esi,offset suffix
    mov ecx,suffix_len
    rep movsb
    mov byte ptr [audio_path],1
.Lpreference:
    mov edi,offset audio_env
    call lookup
    test rax,rax
    jz sound_open
    cmp byte ptr [rax],'0'
    je sound_mute
sound_open:
    cmp byte ptr [audio_path],1
    jne sound_fail
    mov eax,41
    mov edi,1
    mov esi,2049                   # SOCK_STREAM | SOCK_NONBLOCK
    xor edx,edx
    syscall
    test eax,eax
    js sound_fail
    mov [audio_fd],eax
    mov edi,eax
    mov eax,42
    mov esi,offset audio_path
    mov edx,110
    syscall
    test eax,eax
    jnz sound_fail
    call clock_ms
    mov [opening],rax
    mov dword ptr [received],0
    mov dword ptr [sound_mode],1
    mov esi,offset greeting
    mov edx,hello_bytes
    jmp sound_send
sound_switch:
    cmp byte ptr [minimized],0
    jne .Lno_window
    cmp dword ptr [sound_mode],0
    je .Lno_window
    cmp dword ptr [sound_mode],3
    jae sound_open
sound_mute:
    mov dword ptr [sound_mode],3
    jmp sound_close
sound_fail:
    mov dword ptr [sound_mode],4
sound_close:
    mov edi,[audio_fd]
    mov dword ptr [audio_fd],-1
    test edi,edi
    js .Lno_window
    mov eax,3
    syscall
.Lno_window:
    ret

# Don't stall the flight on a broken server. A short write invalidates
# framing. Discard the connection, let U retry from a clean state.
sound_send:
    mov edi,[audio_fd]
    mov r10d,0x4000                # MSG_NOSIGNAL
    xor r8d,r8d
    xor r9d,r9d
    mov eax,44
    syscall
    cmp eax,edx
    jne sound_fail
    ret

# Read exactly one complete packet at a time. Partial descriptors and
# partial tagstructs survive across polls. Limit work per event loop pass.
sound_read:
    mov esi,offset control
    mov edx,20
    mov r8d,[received]
    cmp r8d,20
    jb .Lmore
    mov edx,[rsi]
    bswap edx
    lea eax,[rdx-10]
    cmp eax,4096-20-10
    ja sound_fail
    add edx,20
    cmp edx,r8d
    je .Ldispatch_sound
.Lmore:
    sub edx,r8d
    add rsi,r8
    mov edi,[audio_fd]
    xor eax,eax
    syscall
    cmp eax,-11
    je .Lno_window
    cmp eax,-4
    je .Lno_window
    test eax,eax
    jle sound_fail
    add [received],eax
    jmp sound_read
.Ldispatch_sound:
    mov dword ptr [received],0
    add esi,20
    cmp dword ptr [rsi-16],-1   # only tagstruct control packets
    jne sound_fail
    cmp byte ptr [rsi+5],'L'
    jne sound_fail
    cmp byte ptr [rsi],'L'
    jne sound_fail
    mov eax,[rsi+1]
    bswap eax
    cmp eax,1                      # server error or protocol failure
    jbe sound_fail
    cmp eax,64                     # PLAYBACK_STREAM_KILLED
    je sound_fail
    cmp eax,61                     # REQUEST
    je .Lrequest
    cmp eax,2                      # REPLY to CREATE_PLAYBACK_STREAM
    jne .Lno_window
    cmp dword ptr [rsi+6],0x02000000
    jne .Lno_window
    cmp edx,45
    jb sound_fail
    cmp dword ptr [sound_mode],1
    jne sound_fail
    mov eax,[rsi+11]
    mov [packet+4],eax             # opaque channel id, already big-endian
    mov dword ptr [sound_mode],2
    call mix_reset
    mov eax,[control+41]
    jmp .Lcredit
.Lrequest:
    cmp edx,40
    jne sound_fail
    cmp dword ptr [sound_mode],2
    jne sound_fail
    mov eax,[rsi+11]
    cmp eax,[packet+4]
    jne sound_fail
    mov eax,[rsi+16]
.Lcredit:
    mov [packet],eax
    bswap eax
    test eax,eax
    jz .Lquiet
    test al,3
    jnz sound_fail
    cmp eax,16384
    ja sound_fail
    push rax
    mov edi,offset pcm
    mov esi,eax
    shr esi,2
    call mix_frames
    pop rdx
    add edx,20
    mov esi,offset packet
    jmp sound_send
.Lquiet:
    ret
