# Raster layer. Logical display is 640x360, 32-bit native XRGB.
.equ INK,   0x060c16
.equ WELL,  0x07191e
.equ DARK,  0x0a2027
.equ RAIL,  0x16353d
.equ COOL,  0x6c98a5
.equ WHITE, 0xffedcc
.equ FOG,   0xabc6c7
.equ GOLD,  0xffbd58
.equ RED,   0xff7860
.equ LIME,  0xccf87d
.equ MINT,  0x63f4d4
.equ BLUE,  0x7cdafa
.equ STEEL, 0x566278
.equ HIGH,  0xb6b4b6
.equ BLACK, 0x03090d
.section .bss
.balign 64
.global fb
fb: .skip 640*360*4
metal: .skip 640*360*4
tube: .skip 40
.section .rodata
# Five-column glass stencil, MSB on the left. ASCII 32 to 95.
typeface:
.byte 0,0,0,0,0,0,0,0
.byte 4,4,4,4,4,0,4,0
.byte 10,10,10,0,0,0,0,0
.byte 10,10,31,10,31,10,10,0
.byte 4,15,20,14,5,30,4,0
.byte 24,25,2,4,8,19,3,0
.byte 12,18,20,8,21,18,13,0
.byte 4,4,8,0,0,0,0,0
.byte 2,4,8,8,8,4,2,0
.byte 8,4,2,2,2,4,8,0
.byte 0,21,14,31,14,21,0,0
.byte 0,4,4,31,4,4,0,0
.byte 0,0,0,0,4,4,8,0
.byte 0,0,0,31,0,0,0,0
.byte 0,0,0,0,0,6,6,0
.byte 0,1,2,4,8,16,0,0
.byte 14,17,19,21,25,17,14,0
.byte 4,12,4,4,4,4,14,0
.byte 14,17,1,2,4,8,31,0
.byte 30,1,1,14,1,1,30,0
.byte 2,6,10,18,31,2,2,0
.byte 31,16,16,30,1,1,30,0
.byte 6,8,16,30,17,17,14,0
.byte 31,1,2,4,8,8,8,0
.byte 14,17,17,14,17,17,14,0
.byte 14,17,17,15,1,2,12,0
.byte 0,6,6,0,6,6,0,0
.byte 0,6,6,0,4,4,8,0
.byte 2,4,8,16,8,4,2,0
.byte 0,0,31,0,31,0,0,0
.byte 8,4,2,1,2,4,8,0
.byte 14,17,1,2,4,0,4,0
.byte 14,17,23,21,23,16,14,0
.byte 14,17,17,31,17,17,17,0
.byte 30,17,17,30,17,17,30,0
.byte 15,16,16,16,16,16,15,0
.byte 30,17,17,17,17,17,30,0
.byte 31,16,16,30,16,16,31,0
.byte 31,16,16,30,16,16,16,0
.byte 15,16,16,23,17,17,15,0
.byte 17,17,17,31,17,17,17,0
.byte 14,4,4,4,4,4,14,0
.byte 7,2,2,2,2,18,12,0
.byte 17,18,20,24,20,18,17,0
.byte 16,16,16,16,16,16,31,0
.byte 17,27,21,21,17,17,17,0
.byte 17,17,25,21,19,17,17,0
.byte 14,17,17,17,17,17,14,0
.byte 30,17,17,30,16,16,16,0
.byte 14,17,17,17,21,18,13,0
.byte 30,17,17,30,20,18,17,0
.byte 15,16,16,14,1,1,30,0
.byte 31,4,4,4,4,4,4,0
.byte 17,17,17,17,17,17,14,0
.byte 17,17,17,17,17,10,4,0
.byte 17,17,17,21,21,27,17,0
.byte 17,17,10,4,10,17,17,0
.byte 17,17,10,4,4,4,4,0
.byte 31,1,2,4,8,16,31,0
.byte 14,8,8,8,8,8,14,0
.byte 0,16,8,4,2,1,0,0
.byte 14,2,2,2,2,2,14,0
.byte 4,10,17,0,0,0,0,0
.byte 0,0,0,0,0,0,31,0
# Instrument rim, inside to outside, paired light and shadow ramps.
rim:
.long 0x98f4d6,0x349488,0x173b43,0x121b24,0x495565,0xd8c5aa,0x918481,0x5c5961
.long 0x95939e,0x666578,0x525568,0x4e5062,0x252a3b,0x171827,0x737586,0xcac2bd,0x242e42,0x0b0f1a,0x050915
.long 0x207167,0x164442,0x091820,0x0b0f19,0x433f43,0x595058,0x332e3e,0x262635
.long 0x444556,0x383e54,0x2d3342,0x222839,0x151a23,0x0c101c,0x35384a,0x514951,0x121621,0x06090d,0x050810
.text
# Let the linker fold identical legends and their common suffixes.
# Fixed captions share a short entry point per ink. Coordinates use
# separate 16-bit halves, leaving the normal label ABI for moving text.
.irp ink,COOL,FOG,GOLD,LIME,MINT,RED,WHITE,BLUE,STEEL
.Lcaption_\ink:
    mov edx,\ink
    jmp .Lcaption
.Lrow_\ink:
    mov edx,\ink
    jmp .Lrow_text
.endr
.Lrow_text:
    mov esi,r12d
    jmp .Lnormal_text
.Lcaption:
    mov esi,edi
    shr esi,16
    movzx edi,di
.Lnormal_text:
    mov r8d,1
    jmp lettering
.macro txt x,y,c,s,scale=1
    .pushsection .rodata.str1.1,"aMS",@progbits,1
.Lstr\@: .asciz "\s"
    .popsection
    mov ecx,offset .Lstr\@
    .ifc \scale,1
      .ifc \y,r12d
        .ifnc \c,r15d
          mov edi,\x
          call .Lrow_\c
          .exitm
        .endif
      .else
        .ifnc \y,esi
          mov edi,(\x)|((\y)<<16)
          call .Lcaption_\c
          .exitm
        .endif
      .endif
    .endif
    label \x,\y,\c,rcx,\scale
.endm
.macro label x,y,c,ptr,scale=1
    .ifnc \ptr,rcx
    mov rcx,\ptr
    .endif
    mov edi,\x
    mov esi,\y
    mov edx,\c
    mov r8d,\scale
    call lettering
.endm
# Local addresses fit in 32 bits in this static image.
.macro small_label x,y,c,ptr,scale=1
    mov ecx,\ptr
    label \x,\y,\c,rcx,\scale
.endm
.macro num x,y,c,n,scale=1
    mov eax,\n
    mov edi,\x
    mov esi,\y
    mov edx,\c
    mov r8d,\scale
    call digits
.endm
.macro delta x,y,c,n
    mov eax,\n
    mov edi,\x
    mov esi,\y
    mov edx,\c
    call signed_digits
.endm
.macro coords x,y,w,h
    mov edi,\x
    mov esi,\y
    mov edx,\w
    mov ecx,\h
.endm
.macro bar x,y,w,h,c
    coords \x,\y,\w,\h
    mov r8d,\c
    call rect
.endm
.macro panel x,y,w,h
    coords \x,\y,\w,\h
    call inset
.endm
.macro bolt x,y
    mov edi,\x
    mov esi,\y
    call screw
.endm
.macro led x,y,c
    mov edi,\x
    mov esi,\y
    mov edx,\c
    call lamp
.endm
# Unsigned, up to 64 bits if called directly.
digits:
    push rdi
    push rsi
    push rdx
    push r8
    mov edi,offset tube
    jmp .Lconvert
signed_digits:
    push rdi
    push rsi
    push rdx
    push 1
    mov edi,offset tube
    mov byte ptr [rdi],'+'
    test eax,eax
    jns 1f
    mov byte ptr [rdi],'-'
    neg eax
1:  inc edi
.Lconvert:
    call decimal
    mov byte ptr [rdi],0
    pop r8
    pop rdx
    pop rsi
    pop rdi
    mov ecx,offset tube
# x,y,color,string,scale. Output end x in eax for chained labels.
lettering:
    push rbx
    push rbp
    push r12
    push r13
    mov r12d,edi
    mov r13d,esi
    imul esi,esi,640
    add edi,esi
    lea rdi,fb[rdi*4]
.Lglyph:
    movzx eax,byte ptr [rcx]
    inc rcx
    test eax,eax
    jz .Lendtext
    sub eax,32
    cmp eax,63
    ja .Lendtext
    lea rsi,typeface[rax*8]
    lea eax,[r12+r8*4]
    add eax,r8d
    cmp eax,640
    ja .Lendtext
    lea eax,[r13+r8*8]
    cmp eax,361
    ja .Lendtext
    xor r9d,r9d
    mov rbx,rdi
.Lrow:
    movzx r10d,byte ptr [rsi+r9]
    mov r11d,5
.Ldot:
    test r10d,16
    jz .Lskip
    mov [rbx],edx
    cmp r8d,1
    je .Lskip
    mov [rbx+4],edx
    mov [rbx+2560],edx
    mov [rbx+2564],edx
.Lskip:
    lea rbx,[rbx+r8*4]
    add r10d,r10d
    dec r11d
    jnz .Ldot
    imul eax,r8d,2540
    add rbx,rax
    inc r9d
    cmp r9d,7
    jb .Lrow
    imul eax,r8d,6
    add r12d,eax
    lea rdi,[rdi+rax*4]
    jmp .Lglyph
.Lendtext:
    mov eax,r12d
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret
# Rect preserves coordinates, r8, r9. Positive in-range rectangles only.
rect:
    test edx,edx
    jle 2f
    test ecx,ecx
    jle 2f
    push rdi
    push rcx
    mov r10d,ecx
    imul eax,esi,640
    add edi,eax
    lea rdi,fb[rdi*4]
    mov r11d,640
    sub r11d,edx
    mov eax,r8d
1:  mov ecx,edx
    rep stosd
    lea rdi,[rdi+r11*4]
    dec r10d
    jnz 1b
    pop rcx
    pop rdi
2:  ret
shrink:
    inc edi
    inc esi
    sub edx,2
    sub ecx,2
    ret
inset:
    mov r8d,0x738299
    call rect
    dec ecx
    mov r8d,0x0a0e16
    call rect
    call shrink
    mov r8d,0x343447
    call rect
    call shrink
    mov r8d,BLACK
    call rect
    call shrink
    mov r8d,WELL
    jmp rect
# Machined 124 x 31 keys. Mirrored corner cuts, asymmetric facets, a thin
# reflected edge and a few chips in the paint. The noise stays on the key.
.section .rodata
edge_light: .long 0x070b14,0x100f19,0xb3a59a,0x84808b,0x696779,0x979098
edge_dark:  .long 0x060810,0x050910,0x0a111c,0x1b1b27,0x252737,0x565263
.text
keycap:
    push rbx
    imul esi,esi,640
    add edi,esi
    lea rdi,fb[rdi*4]
    xor r9d,r9d
1:  xor r10d,r10d
2:  mov eax,123
    sub eax,r10d
    cmp eax,r10d
    cmova eax,r10d
    mov ecx,30
    sub ecx,r9d
    cmp ecx,r9d
    cmova ecx,r9d
    lea edx,[rcx+rax-5]
    mov esi,0x222937
    test edx,edx
    js 6f
    shr edx,1
    cmp edx,ecx
    cmova edx,ecx
    cmp edx,eax
    cmova edx,eax
    cmp edx,5
    ja 4f
    mov esi,edge_dark[rdx*4]
    cmp r9d,24
    jae 5f
    cmp r10d,118
    jae 5f
    mov esi,edge_light[rdx*4]
    cmp r10d,5
    ja 5f
    cmp edx,2
    jb 5f
    sub esi,0x121214
    jmp 5f
4:  mov esi,0x3b3b4b
    cmp r9d,17
    jbe 5f
    sub esi,0x050507
5:  # The grain follows the pixel, independent of the linker's layout.
    mov ebx,edi
    sub ebx,offset fb
    imul ebx,ebx,0x312573
    shr ebx,28
    imul ebx,ebx,0x010101
    add esi,ebx
    cmp edx,2
    jne 6f
    cmp r10d,15
    ja 6f
    cmp r9d,3
    ja 6f
    mov esi,0xffebc6
6:  mov [rdi],esi
    add rdi,4
    inc r10d
    cmp r10d,124
    jb 2b
    add rdi,2064
    inc r9d
    cmp r9d,31
    jb 1b
    pop rbx
    ret
screw:
    imul esi,esi,640
    add edi,esi
    lea rdi,fb[rdi*4]
    mov edx,9
1:  mov ecx,9
2:  lea eax,[rdx-5]
    imul eax,eax
    lea esi,[rcx-5]
    imul esi,esi
    add eax,esi
    cmp eax,20
    ja 6f
    mov esi,BLACK
    cmp eax,12
    ja 5f
    lea eax,[rdx+rcx]
    cmp eax,10
    mov esi,0x303342
    jb 3f
    mov esi,0x83869a
    cmp eax,13
    jb 3f
    mov esi,0xe0cbb6
3:  cmp ecx,edx
    jne 5f
    mov esi,INK
5:  mov [rdi],esi
6:  add rdi,4
    loop 2b
    add rdi,2524
    dec edx
    jnz 1b
    ret
lamp:
    push rdx
    mov edx,10
    mov ecx,10
    mov r8d,INK
    call rect
    call shrink
    mov r8d,0x363642
    call rect
    call shrink
    pop r8
    call rect
    call shrink
    cmp r8d,0x405060
    jb 1f
    mov r8d,WHITE
    dec ecx
    dec edx
    call rect
1:  ret

# Build once. Granulated blue enamel, a few chipped spots and horizontal seams.
housing:
    mov edi,offset metal
    mov ecx,640*360
    mov edx,713
1:  imul edx,edx,1664525
    add edx,1013904223
    mov eax,edx
    shr eax,28
    imul eax,eax,0x010101
    add eax,0x222e42
    test edx,0x3ff
    jnz 2f
    mov eax,0x805f4b
2:  stosd
    loop 1b
    ret

# Sharp lathed highlights around a circular seat, inner radius edx.
bezel:
    push rbx
    push rbp
    push r12
    push r13
    push r14
    mov r14d,edx
    imul esi,esi,640
    add edi,esi
    lea rdi,fb[rdi*4]
    lea ebp,[rdx+18]
    imul eax,ebp,2560
    sub rdi,rax
    mov r12d,ebp
    neg r12d
1:  mov r13d,ebp
    neg r13d
    mov r8d,r12d
    imul r8d,r8d
2:  mov eax,r13d
    imul eax,eax
    add eax,r8d
    cvtsi2ss xmm0,eax
    sqrtss xmm0,xmm0
    cvttss2si eax,xmm0
    sub eax,r14d
    cmp eax,18
    ja 7f
    mov ebx,eax
    lea eax,[r13+r12]
    neg eax
    cmp eax,24
    jg 3f
    add ebx,19
3:  mov eax,rim[rbx*4]
    mov edx,r12d
    sub edx,r13d
    add edx,14
    cmp edx,28
    ja 4f
    cmp ebx,16
    ja 4f
    add eax,0x201c16
4:  imul edx,r12d,21
    add edx,r13d
    and edx,15
    cmp edx,3
    ja 6f
    cmp ebx,12
    ja 6f
    sub eax,0x090806
6:  movsxd rdx,r13d
    mov [rdi+rdx*4],eax
7:  inc r13d
    cmp r13d,ebp
    jle 2b
    add rdi,2560
    inc r12d
    cmp r12d,ebp
    jle 1b
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret

# Diagonal crash tape, worn through to the panel beneath.
tape:
    push rbx
    imul esi,esi,640
    add edi,esi
    lea rdi,fb[rdi*4]
    xor ecx,ecx
1:  xor edx,edx
2:  mov eax,ecx
    shr eax,2
    add eax,edx
    and eax,15
    mov ebx,0x1e1e27
    cmp eax,7
    ja 3f
    mov ebx,0xe69e38
3:  lea eax,[rdx+rcx*2]
    and eax,15
    jnz 4f
    sub ebx,0x191916
4:  imul eax,edx,640
    add eax,ecx
    imul esi,ecx,640
    shr esi,11
    imul esi,esi,640
    sub eax,esi
    cdqe
    mov [rdi+rax*4],ebx
    inc edx
    cmp edx,14
    jb 2b
    inc ecx
    cmp ecx,62
    jb 1b
    pop rbx
    ret

# Cast light along the edges of a housing channel.
.macro seam x,y,w
    bar \x,\y,\w,2,INK
    bar \x,\y+2,\w,1,0x536073
.endm
.macro scratch x,y
    mov edi,\x
    mov esi,\y
    call fracture
.endm
.section .rodata
fault: .byte 1,1,2,1,1,0,1,0,0,-1,0,-1,0,1,1,1,1,1,2,2,1,-1,-1,0,0,0,-1,-1,0,1,2,2,3,0,1,0,1,0,0,1,1,0,0,1
.text
fracture:
    imul esi,esi,640
    add edi,esi
    lea rdi,fb[rdi*4]
    xor ecx,ecx
1:  mov dword ptr [rdi],INK
    mov dword ptr [rdi+4],0x181e2c
    mov dword ptr [rdi+8],0x616374
    movsx rax,byte ptr fault[rcx]
    lea rdi,[rdi+rax*4+2560]
    inc ecx
    cmp ecx,44
    jb 1b
    ret

# Clamped glass label with folded metal tabs and two screw heads.
.macro plaque x,y,w,h
    bar \x-5,\y-2,\w+10,\h+5,INK
    bar \x-7,\y+3,\w+14,\h-6,INK
    bar \x-4,\y-1,\w+8,\h+2,0x7e7e8c
    bar \x-6,\y+4,\w+12,\h-8,STEEL
    bar \x-3,\y-1,\w+6,1,0xc8b59e
    panel \x,\y,\w,\h
    bolt \x-5,\y+(\h/2)-4
    bolt \x+\w-4,\y+(\h/2)-4
.endm
.macro lever x,y
    panel \x,\y,19,38
    bar \x+6,\y+7,7,25,0x6b6460
    bar \x+7,\y+7,5,24,BLACK
    bar \x+8,\y+11,3,13,0xb6a490
    bar \x+8,\y+14,1,10,0x485261
    bar \x+2,\y+5,15,10,INK
    bar \x+3,\y+6,13,8,0x752e2a
    bar \x+3,\y+6,13,5,0xd64829
    bar \x+4,\y+6,11,1,0xffd38e
.endm
