# Kestrel's glass and radio. All pitches use visible observations or
# authored notes. No access to the culture, seed or simulation clocks.
# One mixer clock per stereo frame at 24000 Hz. A voice holds:
# delay, phase, increment, slide, target, level, decay/attack, right pan.
.global mix_reset, mix_frames
.extern sound_mode, sound_switch
.equ VOICES,32
.section .bss
audio_notice: .skip 4
.balign 8
synth:
voices:     .skip VOICES*32
bar_left:   .skip 4
bar_index:  .skip 4
hiss:       .skip 4
air_level:  .skip 4
peak_hold:  .skip 4
last_view:  .skip 4
last_step:  .skip 4
echo_pos:   .skip 4
# Crossed stereo reflections from the sides of the tank.
reflections: .skip 6144*8
synth_end:
.section .rodata
# Slow, interlocking figures. One cycle lasts 48 seconds. The high
# voice moves against a second, longer cycle.
shelf:  .short 73,110,98,87, 65,98,82,73, 58,87,110,98, 65,82,55,110
frost:  .short 220,262,294,392,330,220,196,262, 294,349,440,330,262,196,220,294
glass_notes: .short 294,349,392,440,523,587
.text
mix_reset:
    mov edi,offset synth
    mov ecx,synth_end-synth
    xor eax,eax
    rep stosb
    dec dword ptr [last_view]
    dec dword ptr [last_step]
    jmp score_view

# tone(eax Hz, edx peak, ecx log2 decay in samples, esi delay, edi pan
# from 0..256, r8d increment change per sample). Preserve arguments.
.macro strike hz,level,decay,wait=0,pan=128,bend=0
    mov eax,\hz
    mov edx,\level
    mov ecx,\decay
    mov esi,\wait
    mov edi,\pan
    mov r8d,\bend
    call tone
.endm
tone:
    push r11
    push rbx
    mov ebx,offset voices
    mov r10d,-1
1:  mov r11d,[rbx+16]
    or r11d,[rbx+20]
    cmp r11d,r10d
    cmovb r9d,ebx
    cmovb r10d,r11d
    test r11d,r11d
    jz 2f
    add ebx,32
    cmp ebx,offset voices+VOICES*32
    jb 1b
2:  pop rbx
    pop r11
    mov [r9],esi
    mov dword ptr [r9+4],0
    imul r10d,eax,178957          # 2^32 / 24000
    mov [r9+8],r10d
    mov [r9+12],r8d
    mov r10d,edx
    shl r10d,16
    mov [r9+16],r10d
    mov dword ptr [r9+20],0
    mov [r9+24],cl
    mov byte ptr [r9+25],5
    mov byte ptr [r9+26],0
    mov [r9+28],edi
    ret

# A glass strike has a short, slightly inharmonic upper partial.
glass_note:
    xor r8d,r8d
    mov ecx,13
    call tone
    lea eax,[rax+rax*2+7]
    shr edx,2
    mov ecx,11
    jmp tone

# A wash of low organ pipes. The long swell hides the onset of each
# note. Keep the scope and notebook quiet enough for comparisons.
underscoring:
    mov dword ptr [bar_left],72000
    mov r11d,[bar_index]
    inc dword ptr [bar_index]
    mov eax,r11d
    and eax,15
    movzx eax,word ptr shelf[rax*2]
    mov edx,850
    cmp dword ptr [page],DECK
    je 1f
    cmp dword ptr [page],ECHO
    je 1f
    mov edx,440
1:  mov ecx,16
    xor esi,esi
    mov edi,84
    xor r8d,r8d
    call tone
    mov byte ptr [r9+25],14
    add eax,eax
    mov edi,184
    shr edx,1
    call tone
    add dword ptr [r9+8],71000    # the second pipe beats against the first
    mov byte ptr [r9+25],13
    shr r11d,1
    and r11d,15
    movzx eax,word ptr frost[r11*2]
    mov esi,14500
    mov edi,105
    call tone
    mov byte ptr [r9+25],14
    ret

# mix_frames(rdi destination, esi stereo frames). Use 32-bit sums,
# saturating only at the final signed 16-bit conversion.
mix_frames:
    push rbx
    push r12
    push r13
    push r14
    push r15
    mov r12,rdi
    mov r13d,esi
.Lmix_sample:
    cmp dword ptr [bar_left],0
    jne 1f
    call underscoring
1:  dec dword ptr [bar_left]
    xor r14d,r14d
    xor r15d,r15d
    mov ebx,offset voices
.Lvoice:
    mov eax,[rbx+16]
    or eax,[rbx+20]
    jz .Lnext_voice
    cmp dword ptr [rbx],0
    je .Losc
    dec dword ptr [rbx]
    jmp .Lnext_voice
.Losc:
    mov eax,[rbx+8]
    add [rbx+4],eax
    add eax,[rbx+12]
    mov [rbx+8],eax
    # A parabolic approximation to a sine, x * (32768 - abs(x)).
    movsx eax,word ptr [rbx+6]
    cdq
    xor eax,edx
    sub eax,edx
    mov ecx,32768
    sub ecx,eax
    imul eax,ecx
    xor eax,edx
    sub eax,edx
    sar eax,13
    mov edx,[rbx+16]
    movzx ecx,byte ptr [rbx+24]
    mov esi,edx
    shr esi,cl
    sub [rbx+16],esi
    sub edx,[rbx+20]
    mov cl,[rbx+25]
    sar edx,cl
    add [rbx+20],edx
    movzx edx,word ptr [rbx+22]
    test edx,edx
    jnz 2f
    cmp dword ptr [rbx+16],65536
    jae .Lnext_voice
    mov qword ptr [rbx+16],0
    jmp .Lnext_voice
2:  imul eax,edx
    sar eax,15
    mov edx,eax
    imul edx,[rbx+28]
    sar edx,8
    add r15d,edx
    sub eax,edx
    add r14d,eax
.Lnext_voice:
    add ebx,32
    cmp ebx,offset voices+VOICES*32
    jb .Lvoice

    # The receiver has its own noise source. Smooth the change of gain.
    mov eax,[page]
    xor edx,edx
    cmp eax,RADIO
    je 1f
    cmp eax,CALLS
    jne 2f
1:  mov edx,225
2:  shl edx,16
    sub edx,[air_level]
    sar edx,10
    add [air_level],edx
    imul eax,[hiss],1664525
    add eax,1013904223
    mov [hiss],eax
    sar eax,16
    movzx edx,word ptr [air_level+2]
    imul eax,edx
    sar eax,15
    add r14d,eax
    add r15d,eax

    mov ecx,[echo_pos]
    mov eax,reflections[rcx+4]
    mov edx,reflections[rcx]
    mov esi,2
    cmp dword ptr [page],TWIN
    jne 1f
    # The glass should not give a third reading in the opposite ear.
    mov esi,5
1:  mov edi,ecx
    mov ecx,esi
    sar eax,cl
    sar edx,cl
    mov ecx,edi
    add r14d,eax
    add r15d,edx
    mov reflections[rcx],r14d
    mov reflections[rcx+4],r15d
    add ecx,8
    cmp ecx,6144*8
    jb 1f
    xor ecx,ecx
1:  mov [echo_pos],ecx
    # Keep a burst of repeated strikes from clipping. Link the gain
    # across both channels to preserve the position of each well.
    mov ecx,[peak_hold]
    mov eax,ecx
    shr eax,12                    # release over about 170 ms
    sub ecx,eax
    .irp side,r14d,r15d
        mov eax,\side
        cdq
        xor eax,edx
        sub eax,edx
        cmp ecx,eax
        cmovb ecx,eax
    .endr
    mov [peak_hold],ecx
    cmp ecx,11264
    jbe 1f
    mov eax,11264<<16
    xor edx,edx
    div ecx
    movsxd r14,r14d
    movsxd r15,r15d
    imul r14,rax
    imul r15,rax
    sar r14,16
    sar r15,16
1:  movd xmm0,r14d
    movd xmm1,r15d
    punpckldq xmm0,xmm1
    paddd xmm0,xmm0
    packssdw xmm0,xmm0
    movd [r12],xmm0
    add r12,4
    dec r13d
    jnz .Lmix_sample
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbx
    ret

# Score only successful operations in the graphical game. Hold and
# loss take precedence over the tool used to get there.
score_action:
    cmp dword ptr [sound_mode],2
    jne .Lquiet_action
    mov eax,[outcome]
    test eax,eax
    jnz .Lending
    mov eax,[event_no]
    shl eax,6
    mov edx,history[rax-64+H_HOLD]
    mov eax,[hold]
    cmp eax,edx
    ja .Lrise
    jb .Ldrop
    movzx eax,byte ptr [last_op]  # ignore the archive tick
    cmp eax,8
    jbe .Ltool
    cmp eax,10
    jbe .Lscan
    cmp eax,PUBLISH
    jb .Lquiet_action
    cmp eax,GRAFT
    jb .Lpaper
    cmp eax,CAL
    jb .Ltransplant
    strike 880,2500,10
    strike 1318,1400,10,1380
.Lquiet_action:
    ret
.Ltool:
    test eax,eax
    jz .Ltick
    imul eax,eax,27
    add eax,301
    strike eax,2500,10,0,116,-9700
.Ltick:
    strike 154,3000,10,0,140,-2600
    ret
.Lscan:
    strike 440,2100,11,0,80,19000
    strike 880,1900,10,1780,175,-7800
    ret
.Lpaper:
    strike 587,2900,11,0,66
    strike 880,2750,11,2160,175
    ret
.Ltransplant:
    strike 196,2900,12,0,48,6000
    strike 392,2850,12,2580,208,-3000
    ret
.Ldrop:
    strike 392,3300,11
    strike 196,3100,12,2304
    ret
.Lrise:
    cmp eax,2
    je 1f
    strike 294,4000,12
    ret
1:  strike 440,4000,12
    ret
.Lending:
    cmp eax,1
    jne .Llost
    strike 147,4100,14
    strike 587,3800,13,0,60
    strike 880,3100,13,4608,190
    strike 1175,2400,14,9600
    ret
.Llost:
    strike 220,3900,13,0,140,-1000
    strike 147,3500,14,4608,88,-420
    strike 73,3100,14,9500,155
    ret
score_warning:
    cmp dword ptr [sound_mode],2
    jne 1f
    strike 165,3400,11,0,128,-2800
1:  ret

# The audible cursor follows the SAME step and channel as twin_scope.
# Each point on the dial is worth 5 Hz. A sounds first, then B.
score_view:
    cmp dword ptr [sound_mode],2
    jne .Lscore_done
    mov eax,[page]
    mov ecx,[last_view]
    mov [last_view],eax
    cmp eax,TWIN
    je .Lsonar
    cmp ecx,eax
    je .Lscore_done
    call silence_scope
    mov dword ptr [last_step],-1
    cmp eax,DECK
    je .Lopening
    cmp eax,RADIO
    je .Lband
    cmp eax,CALLS
    je .Lband
    cmp eax,PIN
    jne .Lscore_done
    strike 784,2100,10,0,42
    strike 784,2100,10,1250,210
.Lscore_done:
    ret
.Lband:
    strike 988,1550,10,0,112,-10500
    strike 659,1600,10,2640,158
    ret
.Lopening:
    strike 147,2950,14,0,146
    strike 440,2280,13,2160,70
    strike 587,1880,14,12000,182
    ret
.Lsonar:
    mov eax,[clock]
    xor edx,edx
    mov ecx,14
    div ecx
    imul eax,eax,24
    mov edx,[leaf]
    shl edx,9
    add eax,edx
    mov edx,[metric]
    lea r11d,[rax+rdx*4]
    cmp [last_step],r11d
    je .Lscore_done
    mov [last_step],r11d
    call silence_scope
    imul eax,slides[r11+A_LEFT],5
    add eax,220
    strike eax,3000,11,0,54
    inc byte ptr [r9+26]
    imul eax,slides[r11+A_RIGHT],5
    add eax,220
    strike eax,3000,11,3200,202
    inc byte ptr [r9+26]
    ret

# Drop unsounded notes on a cursor change. Notes already in progress
# release on their usual 32-sample smoothing filter.
silence_scope:
    mov edx,offset voices
1:  cmp byte ptr [rdx+26],0
    je 2f
    mov dword ptr [rdx+16],0
    mov dword ptr [rdx],0
2:  add edx,32
    cmp edx,offset voices+VOICES*32
    jb 1b
    ret

.section .rodata
audio_headers: .long (1<<DECK)|(1<<FILES)|(1<<JOURNAL)|(1<<ECHO)
.text
sound_label:
    mov eax,[sound_mode]
    cmp eax,2
    je 1f
    test eax,eax
    je 2f
    cmp eax,3
    je 2f
    cmp eax,1
    je 3f
    txt 485,11,GOLD,"U RETRY SOUND"
    ret
1:  txt 485,11,LIME,"U SOUND ON"
    ret
2:  txt 485,11,FOG,"U MUTED"
    ret
3:  txt 485,11,FOG,"U TUNING"
    ret

# Flash the mode over the nameplate, or over TICK while the practice
# coach is using it. Never cover a lesson control or a recording warning.
.section .rodata
modes: .long 1f,2f,3f,1f,4f
1:  .asciz "U MUTED"
2:  .asciz "U TUNING"
3:  .asciz "U SOUND ON"
4:  .asciz "U RETRY"
.text
sound_position:
    mov eax,78
    cmp dword ptr [lesson],3
    jne 1f
    mov eax,441
1:  ret
flash_sound:
    mov eax,[page]
    bt dword ptr [audio_headers],eax
    jc 1f
    call sound_position
    bar eax,5,66,20,RAIL
    add edi,3
    mov eax,[sound_mode]
    small_label edi,11,MINT,modes[rax*4]
1:  ret
