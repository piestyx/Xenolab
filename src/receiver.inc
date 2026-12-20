# A second receiver, driven by the number of ecologies the pilot has
# identified across flights. The original VHF channel stays flight-local.
.section .bss
echo_page: .skip 4
ice_reset:
motif_frame: .skip 4
matched:     .skip 4
tapped:      .skip 4
answer:      .skip 4
ringing:     .skip 4
coda:        .skip 4
repeated:    .skip 4
ice_end:
.section .rodata
motif: .byte 1,4,3,2,5,4,1

echo_letters:
    .long 1f,2f,3f,4f
1:  .asciz "01   /   THE WINDOW", "I COULD SEE MY SHIP UNDER THE ICE.", "I BRUSHED THE SNOW OFF THE GLASS", "TO GET A BETTER LOOK.", "", "SOMEONE BRUSHED BACK.", "", "I HAD A GLOVE ON.", "THEY HAD MY WEDDING RING."
2:  .asciz "02   /   ROOT CONTACT", "WE TAPPED THE SAME SIX NOTES", "AGAINST THE GLASS FOR HOURS.", "", "THEN A RED THREAD FOUND THE HULL.", "", "FOR THE FIRST TIME I COULD HEAR", "THE TUNE FROM THE OTHER SIDE.", "THEY WERE ONE NOTE AHEAD."
3:  .asciz "03   /   THE CONTROL", "SIX LIGHTS CAME ON BELOW ME.", "THEY WERE WAITING FOR MY NOTE.", "", "I TOOK OFF MY GLOVE.", "I PLAYED SOMETHING DIFFERENT.", "", "FOR A MOMENT THE WHOLE ICE SHEET", "RANG LIKE A BELL."
4:  .asciz "04   /   SIX MINUTES EARLY", "KESTREL NINE TO THE LIGHT BELOW.", "I HEARD YOU CHANGE THE LAST NOTE.", "", "I PULLED UP.", "", "I CAN SEE MY WRECK FROM HERE.", "", "I CAN SEE YOU WAVING."
.text
open_echo:
    mov eax,[unlocked]
    sub eax,1
    jns 1f
    xor eax,eax
1:  mov [echo_page],eax
    mov dword ptr [page],ECHO
ice_start:
    mov edi,offset ice_reset
    xor eax,eax
    mov ecx,(ice_end-ice_reset)/4
    rep stosd
    jmp handled
echo_click:
    sub edx,270
    cmp edx,31
    jae handled
    lea eax,[rsi-370]
    cmp eax,246
    jae handled
    xor edx,edx
    mov ecx,41
    div ecx
    lea edi,[rax+'1']
echo_key:
    lea eax,[rdi-'1']
    cmp eax,6
    jb ice_tap
    cmp edi,27
    je 1f
    cmp edi,'j'
    je 1f
    cmp edi,13
    je 2f
    cmp edi,'l'
    je 2f
    cmp edi,'h'
    jne 3f
    mov edi,128
    jmp 3f
2:  mov edi,129
3:  cmp edi,128
    jb handled
    cmp edi,131
    ja handled
    mov esi,offset echo_page
    mov ecx,3
    call cycle
    jmp ice_start
1:  mov dword ptr [page],JOURNAL
    jmp handled

echo_view:
    push rbx
    push r12
    push r13
    plaque 18,45,328,260
    panel 358,38,273,274
    txt 371,54,MINT,"UNDER THE ICE    /    SHORTWAVE"
    bar 371,72,245,1,RAIL
    mov ebx,[echo_page]
    cmp ebx,[unlocked]
    jae .Lquiet
    lea edi,[rbx+1]
    mov esi,[frame]
    xor eax,eax
    cmp dword ptr [ringing],0
    je 4f
    cmp dword ptr [ringing],7
    mov eax,[answer]
    cmova eax,[tapped]
4:  mov [lit_point],eax
    call echo_art
    cmp dword ptr [coda],0
    je 3f
    mov ebx,3
3:  mov ebx,echo_letters[rbx*4]
    mov r12d,90
    mov r13d,GOLD
1:  label 371,r12d,r13d,rbx
2:  inc ebx
    cmp byte ptr [rbx-1],0
    jne 2b
    add r12d,18
    mov r13d,WHITE
    cmp r12d,252
    jb 1b
    call ice_console
    jmp .Lreceiver_done
.Lquiet:
    xor edi,edi
    mov esi,[frame]
    call signal_art
    txt 372,97,GOLD,"CARRIER LOST"
    txt 372,137,FOG,"IDENTIFY MORE ECOLOGIES TO HEAR"
    txt 372,152,FOG,"THIS PART OF THE TRANSMISSION."
    txt 372,189,WHITE,"ECOLOGIES NEEDED"
    lea eax,[rbx*2+1]
    num 487,189,GOLD,eax
    txt 372,218,MINT,"A LOSS COUNTS TOO."
.Lstation:
    bar 371,265,245,1,RAIL
    txt 372,283,COOL,"TAPE"
    mov eax,[echo_page]
    inc eax
    num 408,283,WHITE,eax
    txt 416,283,FOG,"/3    RECOVERED"
    num 520,283,MINT,[unlocked]
    txt 528,283,FOG,"/3"
.Lreceiver_done:
    pop r13
    pop r12
    pop rbx
    ret

# The other pilot plays the call once. No time limit or audio required
# to answer. Matches belong to this tape, never to a flight recording.
ice_tap:
    mov ecx,[echo_page]
    cmp ecx,[unlocked]
    jae handled
    inc eax
    mov dword ptr [motif_frame],100
    mov edx,[matched]
    cmp al,motif[rdx]
    je 1f
    cmp ecx,2
    jne 2f
    cmp edx,5
    jne 2f
    cmp dword ptr [coda],0
    jne 2f
    mov dword ptr [coda],1
    cmp dword ptr [sound_mode],2
    jne 2f
    push rax
    strike 147,4200,15,1400,72
    strike 440,2750,14,4100,195
    strike 587,2800,15,8500
    pop rax
    jmp 2f
1:  inc edx
    cmp edx,6
    jb 3f
    mov dword ptr [repeated],1
2:  xor edx,edx
    cmp eax,1
    sete dl
3:  mov [matched],edx
    mov [tapped],eax
    cmp dword ptr [echo_page],1
    jne 4f
    movzx eax,byte ptr motif[rdx]
4:  mov [answer],eax
    mov dword ptr [ringing],14
    cmp dword ptr [sound_mode],2
    jne handled
    mov eax,[tapped]
    movzx eax,word ptr glass_notes[rax*2-2]
    mov edx,3200
    mov edi,48
    xor esi,esi
    call glass_note
    mov eax,[answer]
    movzx eax,word ptr glass_notes[rax*2-2]
    shr eax,1
    mov edx,2400
    mov edi,208
    mov esi,5500
    call glass_note
    jmp handled

ice_console:
    mov eax,[motif_frame]
    cmp eax,90
    jae .Lkeyboard
    inc dword ptr [motif_frame]
    xor edx,edx
    mov ecx,15
    div ecx
    cmp edx,4
    jne .Lkeyboard
    movzx eax,byte ptr motif[rax]
    mov [tapped],eax
    mov [answer],eax
    mov dword ptr [ringing],10
    cmp dword ptr [sound_mode],2
    jne .Lkeyboard
    movzx eax,word ptr glass_notes[rax*2-2]
    mov edx,2850
    mov edi,170
    xor esi,esi
    call glass_note
.Lkeyboard:
    txt 371,254,COOL,"SIGNAL"
    cmp dword ptr [coda],0
    jne .Lreceived
    cmp dword ptr [repeated],0
    je .Ltap
    cmp dword ptr [echo_page],2
    jne .Lreceived
    txt 550,254,GOLD,"LAST NOTE?"
    jmp .Lkeys
.Lreceived:
    txt 554,254,MINT,"RECEIVED"
    jmp .Lkeys
.Ltap:
    txt 554,254,MINT,"TAP BACK"
.Lkeys:
    xor ebx,ebx
    mov r12d,371
.Lsix:
    mov r13d,GOLD
    cmp ebx,[matched]
    jae 1f
    mov r13d,MINT
1:  movzx eax,byte ptr motif[rbx]
    imul edi,ebx,18
    add edi,430
    num edi,254,r13d,eax
    inc ebx
    mov r13d,RAIL
    cmp dword ptr [ringing],0
    je 2f
    cmp dword ptr [ringing],7
    jbe 3f
    cmp ebx,[tapped]
    jne 2f
    mov r13d,0xa26828
    jmp 2f
3:  cmp ebx,[answer]
    jne 2f
    mov r13d,0x237874
2:  bar r12d,270,38,31,r13d
    lea edi,[r12+14]
    num edi,279,WHITE,ebx,2
    add r12d,41
    cmp ebx,6
    jb .Lsix
    cmp dword ptr [ringing],0
    je 4f
    dec dword ptr [ringing]
4:  ret
