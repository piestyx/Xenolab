.include "src/calendar.inc"

daily_match:
    cmp dword ptr [days],0
    jne 1f
    call daily_calendar
1:  mov eax,offset days
2:  mov ecx,[rax]
    cmp rcx,[seed]
    je 3f
    add eax,16
    cmp eax,offset days+112
    jb 2b
    xor eax,eax
3:  ret

# edi = day record. ZF set only if the featured slide was published.
focus_filed:
    mov ecx,[nslides]
    mov edx,offset slides
    jmp 2f
1:  mov eax,[rdx+A_TAG]
    shr eax,3
    dec eax
    cmp eax,[rdi+12]
    jne 3f
    cmp dword ptr [rdx+A_PUB],1
    je 4f
3:  add edx,512
    dec ecx
2:  test ecx,ecx
    jnz 1b
    or eax,1
4:  ret

daily_note:
    call daily_match
    test eax,eax
    jz 4f
    mov edi,eax
    mov ecx,[used]
    cmp dword ptr [rdi+4],0
    je 1f
    cmp ecx,[rdi+4]
    jae 2f
1:  mov [rdi+4],ecx
2:  cmp ecx,20
    ja 4f
    call focus_filed
    jne 4f
    mov dword ptr [rdi+8],1
4:  ret

daily_click:
    sub edx,289
    cmp edx,29
    jae handled
    lea eax,[rsi-14]
    xor edx,edx
    mov ecx,42
    div ecx
    cmp eax,6
    ja handled
    neg eax
    add eax,6
    jmp select_day
daily_key:
    cmp edi,13
    je fly_day
    cmp edi,'d'
    je open_daily
    mov eax,[selected_day]
    cmp edi,'h'
    je 1f
    cmp edi,128
    je 1f
    cmp edi,'l'
    je 2f
    cmp edi,129
    jne handled
2:  dec eax
    js handled
    jmp select_day
1:  inc eax
    cmp eax,7
    jae handled
    jmp select_day
open_daily:
    xor eax,eax
select_day:
    mov [selected_day],eax
    shl eax,4
    add eax,offset days
    mov [daily_active],eax
    mov edi,[rax]
    call new_game
    mov dword ptr [page],DAILY
    jmp handled
fly_day:
    mov rdi,[seed]
    jmp ui_new

daily_view:
    push rbx
    push r12
    push r13
    call live_port
    panel 326,35,305,283
    mov ebx,[daily_active]
    mov eax,[rbx]
    num 342,53,WHITE,eax,2
    cmp ebx,offset days
    jne 1f
    txt 464,60,MINT,"TODAY  /  UTC"
    jmp 2f
1:  txt 464,60,COOL,"FLIGHT ARCHIVE  /  UTC"
2:  bar 340,80,276,1,RAIL
    txt 342,94,FOG,"LIGHT THREE HOLD LAMPS"
    mov eax,[goal]
    small_label 342,109,LIME,[goals+rax*4]
    txt 342,138,GOLD,"OPTIONAL   /   RESEARCH STAR"
    txt 342,157,FOG,"PUBLISH"
    mov eax,[rbx+12]
    small_label 400,157,WHITE,[ops+rax*4]
    txt 342,173,FOG,"AND WIN IN 20 ACTIONS OR FEWER."
    txt 342,195,MINT,"A WRONG PREDICTION STILL COUNTS."
    call research_star
    bar 340,218,276,1,RAIL
    txt 342,236,COOL,"LOCAL BEST"
    cmp dword ptr [rbx+4],0
    je 3f
    num 418,236,WHITE,[rbx+4]
    txt 437,236,FOG,"ACTIONS"
    cmp dword ptr [rbx+8],0
    je 4f
    txt 531,236,GOLD,"STAR EARNED"
    jmp 4f
3:  txt 418,236,FOG,"NO LANDING YET"
4:  txt 342,269,WHITE,"THE DATE IS YOUR SEED. SHARE IT TO PLAY"
    txt 342,285,WHITE,"THE SAME CRASH. RETRY AS OFTEN AS YOU LIKE."
    panel 10,289,302,29
    mov r13d,offset days+96
    mov ebx,15
5:  mov r12d,FOG
    cmp dword ptr [r13+4],0
    je 6f
    mov r12d,LIME
    cmp dword ptr [r13+8],0
    je 6f
    mov r12d,GOLD
6:  cmp r13d,[daily_active]
    jne 7f
    bar ebx,294,38,18,RAIL
    bar ebx,311,38,1,MINT
7:  mov eax,[r13]
    xor edx,edx
    mov ecx,100
    div ecx
    mov eax,edx
    lea edi,[rbx+13]
    num edi,300,r12d,eax
    add ebx,42
    sub r13d,16
    cmp r13d,offset days
    jae 5b
    pop r13
    pop r12
    pop rbx
    ret

# Small enamel badge. A win with the paper fills the hollow star.
.section .rodata
star_shape:
    .short 0x0080,0x0080,0x01c0,0x01c0,0x03e0,0x7fff,0x3ffe,0x1ffc
    .short 0x0ff8,0x07f0,0x0ff8,0x0ff8,0x0f78,0x1c1c,0x1004
star_edge:
    .short 0x0080,0x0080,0x0140,0x0140,0x0220,0x7c1f,0x2002,0x1004
    .short 0x0808,0x0410,0x0808,0x0888,0x0b68,0x1c1c,0x1004
.text
research_star:
    mov r8d,COOL
    mov r9d,offset star_edge
    cmp dword ptr [rbx+8],0
    je 1f
    mov r8d,GOLD
    mov r9d,offset star_shape
1:  mov esi,138
2:  movzx r10d,word ptr [r9]
    mov edi,551
3:  test r10d,1
    jz 4f
    push r10
    mov edx,3
    mov ecx,3
    call rect
    pop r10
4:  add edi,3
    shr r10d,1
    jnz 3b
    add r9d,2
    add esi,3
    cmp esi,183
    jb 2b
    ret

daily_badge:
    bar 79,265,164,16,WELL
    cmp dword ptr [used],20
    jae 1f
    mov edi,[daily_active]
    call focus_filed
    je 2f
    mov ecx,[rdi+12]
    small_label 149,270,WHITE,[ops+rcx*4]
    jmp 3f
2:  txt 149,270,LIME,"PUBLISHED"
3:  txt 86,270,GOLD,"STAR"
    mov eax,20
    sub eax,[used]
    num 118,270,GOLD,eax
    txt 136,270,COOL,"/"
    ret
1:  txt 89,270,FOG,"STAR CLOSED   /   FLY ON"
    ret

daily_result:
    cmp dword ptr [outcome],1
    jne 1f
    cmp dword ptr [used],20
    ja 2f
    mov edi,[daily_active]
    call focus_filed
    jne 3f
    txt 30,299,GOLD,"RESEARCH STAR   /   HABITAT AND PAPER SAFE"
    ret
1:  txt 30,299,MINT,"DAILY FLIGHT  /  R TO TRY FOR THE STAR"
    ret
2:  txt 30,299,MINT,"DAILY FLIGHT  /  SAVED AFTER ACTION 20"
    ret
3:  txt 30,299,MINT,"DAILY FLIGHT  /  FEATURED PAPER NOT FILED"
    ret
