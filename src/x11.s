# Local X11 core protocol, little-endian. No Xlib and no extension dependencies.
#
# System V AMD64 at module boundaries:
#   int x11_run(char **envp)       0 on clean close, 1 with diagnostic on failure
#   void ui_ready(void)           begin recording after display setup
#   void ui_draw(void)             draw fb[360][640] (uint32 0x00RRGGBB)
#   int ui_key(int k, int x, int y)   return 1 to close
# Keys are lowercase ASCII, 128..131 left/right/up/down, or 132 for a left
# click in logical coordinates. Internal leaf helpers have private conventions.
.intel_syntax noprefix
.global x11_run
.extern fb, ui_ready, ui_draw, ui_key
.equ W,640
.equ H,360

.section .rodata
display_env: .asciz "DISPLAY="
auth_env:    .asciz "XAUTHORITY="
home_env:    .asciz "HOME="
host_env:    .asciz "XAUTHLOCALHOSTNAME="
scale_env:   .asciz "XENOLAB_SCALE="
auth_suffix: .asciz "/.Xauthority"
err_local:   .asciz "Xenolab needs a local X display. Check DISPLAY and XWayland.\n"
err_auth:    .asciz "X server refused the connection. Check XAUTHORITY.\n"
err_format:  .asciz "Xenolab needs a 24-bit X display with 32-bit little-endian pixels.\n"
err_io:      .asciz "X connection closed unexpectedly or the server reported an error.\n"

# Static wire packets. The server assigns a disjoint resource ID range per
# client. Patch all IDs, dimensions and dynamic atoms before the window maps.
.section .data
sockaddr:
    .short 1                       # AF_UNIX
    .byte 0                        # abstract namespace
sockpath:
    .ascii "/tmp/.X11-unix/X"
display_num:
    .equ socklen_base,display_num-sockaddr
    .zero 8
.balign 4
pollfd:
    .long -1
    .short 1,0                     # POLLIN
audio_fd:                          # polled beside X11
    .long -1
    .short 1,0
setup:
    .byte 'l',0
    .short 11,0,0,0,0
auth_name:
    .ascii "MIT-MAGIC-COOKIE-1"
    .short 0
cookie:
    .zero 16
get_keys:
    .byte 101,0
    .short 2
    .byte 0,0,0,0
wm_atoms:
    .byte 16,0                     # InternAtom
    .short 5,12,0
    .ascii "WM_PROTOCOLS"
    .byte 16,0
    .short 6,16,0
    .ascii "WM_DELETE_WINDOW"
    .byte 16,0
    .short 5,11,0
    .ascii "_NET_WM_PID"
    .byte 0
    .byte 16,0
    .short 5,12,0
    .ascii "_NET_WM_ICON"
wm_atoms_end:

.balign 4
create:
    .byte 1,0                      # CreateWindow, CopyFromParent
    .short 10
window: .long 0
root:   .long 0
    .short 0,0
size: .short 0,0
    .short 0,1                     # border=0, InputOutput
    .long 0,0x802                  # visual, CWBackPixel | CWEventMask
    .long 0,0x220007               # black, Focus | Structure | ButtonPress | KeyPress/Release

    .byte 18,0                     # WM_NAME
    .short (title_end-title+24)/4
title_win: .long 0,39,31,8,title_len
title: .ascii "XENOLAB"
    .equ title_len, .-title
    .balign 4
title_end:
    .byte 18,0                     # WM_CLASS
    .short 10
class_win: .long 0,67,31,8,16
    .asciz "xenolab", "Xenolab"
    .byte 18,0                     # WM_NORMAL_HINTS
    .short 24
hints_win: .long 0,40,41,32,18
    .long 48,0,0,0,0               # PMinSize | PMaxSize
min_size: .long 0,0
max_size: .long 0,0
    .zero 9*4
    .byte 18,0                     # WM_PROTOCOLS
    .short 7
protocol_win: .long 0
protocol: .long 0,4,32,1           # type ATOM
wm_delete: .long 0
    .byte 18,0                     # _NET_WM_PID
    .short 7
pid_win: .long 0
pid_atom: .long 0,6,32,1           # type CARDINAL
pid: .long 0
    .byte 18,0                     # _NET_WM_ICON, ARGB pixels
    .short 8+32*32
icon_win: .long 0
icon_atom: .long 0,6,32,2+32*32
    .long 32,32
    .pushsection .rodata
    .include "src/icon.inc"
    .popsection
after_icon:

    .byte 53,24                    # CreatePixmap
    .short 4
pixmap:   .long 0
pix_win:  .long 0
pix_size: .long 0
    .byte 55,0                     # CreateGC
    .short 5
gc: .long 0
gc_win: .long 0,65536,0            # no graphics exposure events
    .byte 8,0                      # MapWindow
    .short 2
map_win: .long 0
create_end:

copy:
    .byte 62,0                     # CopyArea (one atomic present)
    .short 7
copy_pix: .long 0
copy_win: .long 0
copy_gc: .long 0
    .short 0,0,0,0
copy_size: .long 0

.section .bss
.balign 64
# An X11 PutImage request is at most 65535 words including its 24 byte header.
stripe:
    .skip 262144
reply:
    .skip 262144
auth_path:
    .skip 4096
uts:
    .skip 390
.balign 8
event:
    .skip 32
keymap:
    .skip 256*2
key_held:
    .skip 256
ts:
    .skip 16
last_up:
    .skip 8
scale:
    .skip 4
chunk_rows:
    .skip 4
setup_size:
    .skip 4
minimized:
    .skip 1

.section .text
# lookup(rdi=NUL terminated "NAME=", rbp=envp) -> rax=value or 0
lookup:
    mov rsi,rbp
.Lenv:
    lodsq
    test rax,rax
    jz .Lfound
    xor ecx,ecx
.Lcmp:
    mov dl,[rdi+rcx]
    test dl,dl
    jz .Lvalue
    inc rcx
    cmp dl,[rax+rcx-1]
    jne .Lenv
    jmp .Lcmp
.Lvalue:
    add rax,rcx
.Lfound:
    ret

# Read an Xauthority counted string (big-endian length, not NUL terminated).
# rsi cursor advances, rdx one past end. Returns rdi=data, ecx=size, CF=error.
auth_field:
    add rsi,2
    cmp rdx,rsi
    jb .Lfield_ret
    movzx ecx,word ptr [rsi-2]
    xchg ch,cl
    mov rdi,rsi
    add rsi,rcx
    cmp rdx,rsi
.Lfield_ret:
    ret

# Prepare the connection setup, including a local MIT cookie if present.
# r12d=display number string length. Absence of a cookie still permits
# servers configured with local user ACLs. Never print authority data.
load_auth:
    push rbx
    mov dword ptr [setup_size],12
    lea rdi,[host_env]
    call lookup
    test rax,rax
    jnz .Lhost
    mov eax,63                     # uname
    lea rdi,[uts]
    syscall
    lea rax,[uts+65]               # nodename
.Lhost:
    mov r10,rax
    lea rdi,[auth_env]
    call lookup
    test rax,rax
    jz .Lhome
    cmp byte ptr [rax],0
    jne .Lopen
.Lhome:
    lea rdi,[home_env]
    call lookup
    test rax,rax
    jz .Lauth_end
    mov rsi,rax
    lea rdi,[auth_path]
    mov ecx,4080
.Lpath:
    lodsb
    test al,al
    jz .Lsuffix
    stosb
    loop .Lpath
    jmp .Lauth_end
.Lsuffix:
    lea rsi,[auth_suffix]
    mov ecx,13
    rep movsb
    lea rax,[auth_path]
.Lopen:
    mov rdi,rax
    mov eax,2                      # open, O_RDONLY | O_NONBLOCK
    mov esi,2048
    syscall
    test eax,eax
    js .Lauth_end
    mov edi,eax
    xor eax,eax
    lea rsi,[reply]
    mov edx,262144
    syscall
    mov r8,rax
    mov eax,3
    syscall
    test r8,r8
    jle .Lauth_end
    lea rdx,[rsi+r8]
.Lrecord:
    add rsi,2
    cmp rsi,rdx
    ja .Lauth_end
    movzx ebx,word ptr [rsi-2]
    call auth_field                 # address
    jc .Lauth_end
    xor r8d,r8d
    cmp bx,65535                    # FamilyWild
    je .Lhost_ok
    cmp bx,1                        # FamilyLocal, 256 big-endian
    jne .Lnumber
    xor eax,eax
.Lcompare_host:
    cmp eax,ecx
    je .Lhost_end
    mov r9b,[r10+rax]
    test r9b,r9b
    jz .Lnumber
    cmp r9b,[rdi+rax]
    jne .Lnumber
    inc eax
    jmp .Lcompare_host
.Lhost_end:
    cmp byte ptr [r10+rax],0
    jne .Lnumber
.Lhost_ok:
    inc r8d
.Lnumber:
    call auth_field                 # display number
    jc .Lauth_end
    test ecx,ecx
    jz .Lname
    cmp ecx,r12d
    jne .Lother
    mov r9,rsi
    lea rsi,[display_num]
    repe cmpsb
    mov rsi,r9
    je .Lname
.Lother:
    xor r8d,r8d
.Lname:
    call auth_field
    jc .Lauth_end
    cmp ecx,18
    jne .Lskip
    mov r9,rsi
    lea rsi,[auth_name]
    repe cmpsb
    mov rsi,r9
    jne .Lskip
    call auth_field
    jc .Lauth_end
    test r8d,r8d
    jz .Lrecord
    cmp ecx,16
    jne .Lrecord
    mov rsi,rdi
    lea rdi,[cookie]
    rep movsb
    mov word ptr [setup+6],18
    mov word ptr [setup+8],16
    mov dword ptr [setup_size],48
    jmp .Lauth_end
.Lskip:
    call auth_field
    jnc .Lrecord
.Lauth_end:
    pop rbx
    ret

# read_exact / send_all (rsi buffer, edx count), return ZF on success.
# Keep all transfers on a blocking local stream. Short reads are legal.
read_exact:
    mov edi,[pollfd]
.Lrecv:
    xor eax,eax
    syscall
    cmp rax,-4
    je .Lrecv
    test rax,rax
    jle .Lioerr
    add rsi,rax
    sub edx,eax
    jnz .Lrecv
    ret
send_all:
    mov edi,[pollfd]
    mov r10d,0x4000                 # MSG_NOSIGNAL
    xor r8d,r8d
    xor r9d,r9d
.Lsend:
    mov eax,44                     # sendto
    syscall
    cmp rax,-4
    je .Lsend
    test rax,rax
    jle .Lioerr
    add rsi,rax
    sub edx,eax
    jnz .Lsend
    ret
.Lioerr:
    or eax,1
    ret

.macro tx start, length
    lea rsi,[\start]
    mov edx,\length
    call send_all
    jne .Lio
.endm
.macro rx start, length
    lea rsi,[\start]
    mov edx,\length
    call read_exact
    jne .Lio
.endm

# keysym(eax) -> eax ASCII or our extended UI key, 0 for unmapped.
keysym:
    cmp eax,'A'
    jb .Lnormal
    cmp eax,'Z'
    ja .Lnormal
    add eax,32
.Lnormal:
    cmp eax,32
    jb .Lunknown
    cmp eax,126
    jbe .Lknown
    cmp eax,0xffbe                 # F1
    je .Lhelp
    cmp eax,0xff8d                 # KP_Enter
    je .Lspecial
    cmp eax,0xff08
    je .Lspecial
    cmp eax,0xff09
    je .Lspecial
    cmp eax,0xff0d
    je .Lspecial
    cmp eax,0xff1b
    je .Lspecial
    cmp eax,0xffb0
    jb .Larrows
    cmp eax,0xffb9
    ja .Lunknown
    sub eax,0xff80
    ret
.Larrows:
    sub eax,0xff51
    cmp eax,3
    ja .Lunknown
    movzx eax,byte ptr [dirs+rax]
    ret
dirs: .byte 128,130,129,131
.Lspecial:
    and eax,127
    ret
.Lhelp:
    mov eax,'?'
    ret
.Lunknown:
    xor eax,eax
.Lknown:
    ret

# clock_ms -> rax milliseconds on CLOCK_MONOTONIC
clock_ms:
    mov eax,228
    mov edi,1
    lea rsi,[ts]
    syscall
    mov eax,[ts+8]
    xor edx,edx
    mov ecx,1000000
    div ecx
    imul rcx,[ts],1000
    add rax,rcx
    ret

.include "src/pulse.inc"

x11_run:
    push rbp
    push rbx
    push r12
    push r13
    push r14
    push r15
    sub rsp,8
    mov rbp,rdi
    lea rdi,[display_env]
    call lookup
    test rax,rax
    jz .Llocal_err
    cmp byte ptr [rax],'u'
    jne .Lcolon
    cmp dword ptr [rax],0x78696e75  # "unix"
    jne .Llocal_err
    add rax,4
    cmp byte ptr [rax],'/'
    jne .Lcolon
    inc rax
.Lcolon:
    cmp byte ptr [rax],':'
    jne .Llocal_err
    xor r12d,r12d
.Ldigits:
    inc rax
    mov dl,[rax]
    cmp dl,'0'
    jb .Ldigits_end
    cmp dl,'9'
    ja .Llocal_err
    cmp r12d,5
    jae .Llocal_err
    mov [display_num+r12],dl
    inc r12d
    jmp .Ldigits
.Ldigits_end:
    test r12d,r12d
    jz .Llocal_err
    test dl,dl
    jz .Lsocket
    cmp word ptr [rax],0x302e       # .0
    jne .Llocal_err
    cmp byte ptr [rax+2],0
    jne .Llocal_err
.Lsocket:
    mov eax,41
    mov edi,1
    mov esi,1
    xor edx,edx
    syscall
    test eax,eax
    js .Llocal_err
    mov [pollfd],eax
    mov edi,eax
    lea rsi,[sockaddr]
    lea edx,[r12+socklen_base]
    mov eax,42
    syscall
    test eax,eax
    jz .Lconnected
    # Same sockaddr length including a trailing NUL instead of the leading one.
    mov word ptr [sockaddr+1],1
    inc rsi
    mov eax,42
    syscall
    test eax,eax
    jnz .Llocal_err
.Lconnected:
    call load_auth
    tx setup,[setup_size]
    xor eax,eax
    mov [cookie],rax
    mov [cookie+8],rax
    lea rdi,[reply]
    mov ecx,262144/8
    rep stosq
    rx event,8
    cmp byte ptr [event],1
    jne .Lauth_err
    movzx edx,word ptr [event+6]
    shl edx,2
    cmp edx,32
    jb .Lio
    lea r14,[reply+rdx]
    rx reply,edx
    cmp byte ptr [reply+22],0       # LSBFirst
    jne .Lformat
    movzx ecx,word ptr [reply+16]
    add ecx,3
    and ecx,-4
    lea rbx,[reply+32+rcx]
    movzx ecx,byte ptr [reply+21]
    lea r13,[rbx+8*rcx]
    lea rax,[r13+40]
    cmp rax,r14
    ja .Lio
.Lpixcheck:
    cmp rbx,r13
    jae .Lformat
    cmp word ptr [rbx],0x2018       # depth=24, bits-per-pixel=32
    je .Lscreen
    add rbx,8
    jmp .Lpixcheck
.Lscreen:
    cmp byte ptr [r13+38],24
    jne .Lformat
    mov eax,[r13]
    mov [root],eax
    mov ebx,1
    cmp word ptr [r13+20],1280
    jb .Loverride
    cmp word ptr [r13+22],768
    jb .Loverride
    inc ebx
    cmp word ptr [r13+20],1920
    jb .Loverride
    cmp word ptr [r13+22],1160
    jb .Loverride
    inc ebx
.Loverride:
    lea rdi,[scale_env]
    call lookup
    test rax,rax
    jz .Lsize
    movzx ecx,byte ptr [rax]
    sub ecx,'1'
    cmp ecx,3
    ja .Lsize
    lea ebx,[rcx+1]
.Lsize:
    mov [scale],ebx
    imul ecx,ebx,W
    imul edx,ebx,H
    mov [size],cx
    mov [size+2],dx
    mov [max_size],ecx
    mov [min_size],ecx
    mov [max_size+4],edx
    mov [min_size+4],edx
    mov [stripe+12],cx
    imul ecx,ebx                    # words per scaled logical row
    movzx eax,word ptr [reply+18]   # maximum request length
    cmp eax,8+32*32                 # must also fit the window icon
    jb .Lformat
    sub eax,6
    xor edx,edx
    div ecx
    test eax,eax
    jz .Lformat
    mov [chunk_rows],eax
    mov eax,[size]
    mov [pix_size],eax
    mov [copy_size],eax
    mov eax,[reply+4]
    mov [window],eax
    mov [title_win],eax
    mov [class_win],eax
    mov [hints_win],eax
    mov [protocol_win],eax
    mov [pid_win],eax
    mov [icon_win],eax
    mov [pix_win],eax
    mov [gc_win],eax
    mov [map_win],eax
    mov [copy_win],eax
    inc eax
    mov [pixmap],eax
    mov [copy_pix],eax
    mov [stripe+4],eax
    inc eax
    mov [gc],eax
    mov [copy_gc],eax
    mov [stripe+8],eax
    mov word ptr [stripe],0x0248     # PutImage ZPixmap
    mov byte ptr [stripe+21],24

    # Ask the server for its mapping instead of assuming evdev keycodes.
    movzx r12d,byte ptr [reply+26]
    movzx r13d,byte ptr [reply+27]
    mov eax,r13d
    sub eax,r12d
    jb .Lio
    inc eax
    mov [get_keys+4],r12b
    mov [get_keys+5],al
    tx get_keys,8
    rx event,32
    cmp byte ptr [event],1
    jne .Lio
    movzx r14d,byte ptr [event+1]
    test r14d,r14d
    jz .Lio
    mov eax,r13d
    sub eax,r12d
    inc eax
    imul eax,r14d
    cmp [event+4],eax
    jne .Lio
    shl eax,2
    rx reply,eax
    lea rbx,[reply]
.Lmap:
    mov eax,[rbx]
    call keysym
    mov [keymap+2*r12],al
    mov [keymap+2*r12+1],al
    cmp r14d,2
    jb .Lnext
    mov eax,[rbx+4]
    call keysym
    test eax,eax
    jz .Lnext
    mov [keymap+2*r12+1],al
.Lnext:
    lea rbx,[rbx+4*r14]
    inc r12d
    cmp r12d,r13d
    jbe .Lmap
    tx wm_atoms,wm_atoms_end-wm_atoms
    rx event,32
    cmp byte ptr [event],1
    jne .Lio
    mov eax,[event+8]
    mov [protocol],eax
    rx event,32
    cmp byte ptr [event],1
    jne .Lio
    mov eax,[event+8]
    mov [wm_delete],eax
    rx event,32
    cmp byte ptr [event],1
    jne .Lio
    mov eax,[event+8]
    mov [pid_atom],eax
    rx event,32
    cmp byte ptr [event],1
    jne .Lio
    mov eax,[event+8]
    mov [icon_atom],eax
    mov eax,39                     # getpid
    syscall
    mov [pid],eax
    # Reuse the server setup buffer after the last atom reply. The packed
    # flower expands directly into the outgoing request, once per window.
    mov edi,offset reply
    mov esi,offset create
    mov ecx,after_icon-create
    rep movsb
    mov esi,offset .Licon
    mov ecx,512
1:  movzx edx,byte ptr [rsi]
    inc esi
    mov eax,edx
    and eax,15
    mov eax,.Lpalette[rax*4]
    stosd
    shr edx,4
    mov eax,.Lpalette[rdx*4]
    stosd
    loop 1b
    mov esi,offset after_icon
    mov ecx,create_end-after_icon
    rep movsb
    tx reply,create_end-create+4096
    call ui_ready
    call sound_setup

    # Pace complete swaps on a monotonic deadline, servicing queued input
    # between frames. Draw into a server-side pixmap to conceal stripe updates.
    mov ebx,[scale]
.Lframe:
    cmp byte ptr [minimized],0
    jne .Lservice
    call clock_ms
    lea rbp,[rax+34]
    cmp dword ptr [sound_mode],1
    jne 1f
    sub rax,[opening]
    cmp rax,2000
    jb 1f
    call sound_fail
1:
    call ui_draw
    lea r12,[fb]
    xor r13d,r13d                   # y, logical
.Lstripe:
    mov r14d,H
    sub r14d,r13d
    cmp r14d,[chunk_rows]
    cmova r14d,[chunk_rows]
    mov eax,r13d
    imul eax,ebx
    mov [stripe+18],ax
    add r13d,r14d
    mov eax,r14d
    imul eax,ebx
    mov [stripe+14],ax
    lea rdi,[stripe+24]
    mov rsi,r12
.Lrow:
    mov r15,rdi
    mov ecx,W
    cmp ebx,2
    je .Lx2
    jb .Lx1
    cmp ebx,3
    je .Lx3
.Lx4:
    lodsd
    movd xmm0,eax
    pshufd xmm0,xmm0,0
    movdqu [rdi],xmm0
    add rdi,16
    dec ecx
    jnz .Lx4
    jmp .Lvert
.Lx3:
    lodsd
    stosd
    stosd
    stosd
    dec ecx
    jnz .Lx3
    jmp .Lvert
.Lx2:
    movdqu xmm0,[rsi]
    pshufd xmm1,xmm0,0x50
    pshufd xmm0,xmm0,0xfa
    movdqu [rdi],xmm1
    movdqu [rdi+16],xmm0
    add rsi,16
    add rdi,32
    sub ecx,4
    jnz .Lx2
    jmp .Lvert
.Lx1:
    rep movsd
    jmp .Ldone_row
.Lvert:
    mov r12,rsi
    lea edx,[rbx-1]
.Lduplicate:
    mov rsi,r15
    imul ecx,ebx,W/2
    rep movsq
    dec edx
    jnz .Lduplicate
    mov rsi,r12
.Ldone_row:
    dec r14d
    jnz .Lrow
    mov r12,rsi
    lea rsi,[stripe]
    sub rdi,rsi
    mov edx,edi
    shr edi,2
    mov [stripe+2],di
    call send_all
    jne .Lio
    cmp r13d,H
    jb .Lstripe
    tx copy,28
.Lservice:
    mov r15d,64

.Lwait:
    dec r15d
    jz .Lframe
    mov edx,-1
    cmp byte ptr [minimized],0
    jne .Lpoll                     # wait for Remap without producing frames
    call clock_ms
    mov rdx,rbp
    sub rdx,rax
    jg .Lpoll
    xor edx,edx                    # even a slow frame must service input
.Lpoll:
    lea rdi,[pollfd]
    mov esi,2
    mov eax,7
    syscall
    cmp eax,-4
    je .Lwait
    test eax,eax
    js .Lio
    jz .Lframe
    cmp word ptr [audio_fd+6],0
    je 1f
    call sound_read
    cmp word ptr [pollfd+6],0
    je .Lwait
1:  rx event,32
    mov al,[event]
    and al,127
    jz .Lio
    movzx ecx,byte ptr [event+1]
    cmp al,2
    je .Ldown
    cmp al,3
    je .Lup
    cmp al,4
    je .Lclick
    cmp al,10
    je .Lfocus_out
    cmp al,18                      # UnmapNotify
    je .Lunmap
    cmp al,19                      # MapNotify
    je .Lmap_notify
    cmp al,33
    jne .Lwait
    mov eax,[event+8]
    cmp eax,[protocol]
    jne .Lwait
    mov eax,[event+12]
    cmp eax,[wm_delete]
    je .Lquit
    jmp .Lwait
.Lunmap:
    call sound_close
    mov byte ptr [minimized],1
    jmp .Lwait
.Lmap_notify:
    cmp byte ptr [minimized],0
    je .Lwait
    cmp dword ptr [sound_mode],3
    jae 1f
    call sound_open
1:
    mov byte ptr [minimized],0
    jmp .Lwait
.Lfocus_out:
    lea rdi,[key_held]
    mov ecx,32
    xor eax,eax
    rep stosq
    mov [last_up],rax
    jmp .Lwait
.Lup:
    mov byte ptr [key_held+rcx],0
    mov [last_up],ecx
    mov eax,[event+4]
    mov [last_up+4],eax
    jmp .Lwait
.Ldown:
    movzx eax,byte ptr [event+28]
    and eax,1
    movzx edi,byte ptr [keymap+rax+2*rcx]
    test edi,edi
    jz .Lwait
    cmp edi,128                    # allow navigation and deletion to repeat
    jae .Laccept
    cmp edi,8
    je .Laccept
    cmp byte ptr [key_held+rcx],0
    jne .Lwait
    cmp ecx,[last_up]
    jne .Laccept
    mov eax,[event+4]              # core repeat = release/press, same time
    test eax,eax
    jz .Laccept
    cmp eax,[last_up+4]
    je .Lwait
.Laccept:
    mov byte ptr [key_held+rcx],1
    xor esi,esi
    xor edx,edx
    jmp .Ldispatch
.Lclick:
    cmp ecx,1
    jne .Lwait
    movzx eax,word ptr [event+24]
    cmp ax,[size]
    jae .Lwait
    xor edx,edx
    div ebx
    mov esi,eax
    movzx eax,word ptr [event+26]
    cmp ax,[size+2]
    jae .Lwait
    xor edx,edx
    div ebx
    mov edx,eax
    mov edi,132
.Ldispatch:
    call ui_key
    cmp eax,1
    jne .Lwait
.Lquit:
    xor ebx,ebx
    jmp .Lclose
.Llocal_err:
    lea rsi,[err_local]
    jmp .Lerror
.Lauth_err:
    lea rsi,[err_auth]
    jmp .Lerror
.Lformat:
    lea rsi,[err_format]
    jmp .Lerror
.Lio:
    lea rsi,[err_io]
.Lerror:
    xor edx,edx
.Llen:
    inc edx
    cmp byte ptr [rsi+rdx],0
    jne .Llen
    mov eax,1
    mov edi,2
    syscall
    mov ebx,1
.Lclose:
    mov edi,[pollfd]
    test edi,edi
    js .Lret
    mov eax,3
    syscall
.Lret:
    mov eax,ebx
    add rsp,8
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbx
    pop rbp
    ret
.section .note.GNU-stack,"",@progbits
