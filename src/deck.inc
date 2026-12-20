# Deck, distress receiver and recording shelf. No new flight is opened
# until the player commits to a selection.
.section .bss
menu_row: .skip 4
shelf_top: .skip 4
show_hint: .skip 4
rescued: .skip 4
.section .rodata
deck_keys: .ascii "cfnrldj"
deck_labels:
    .long 1f,2f,3f,4f,5f,6f,7f
1:  .asciz "C   CONTINUE"
2:  .asciz "F   FIRST FLIGHT"
3:  .asciz "N   NEW EXPEDITION"
4:  .asciz "R   RESCUE CALLS"
5:  .asciz "L   FLIGHT RECORDS"
6:  .asciz "D   DAILY FLIGHT"
7:  .asciz "J   FIELD JOURNAL"
deck_sub:
    .long 0,2f,3f,4f,5f,6f,7f
2:  .asciz "GUIDED LANDING  /  SEED 42"
3:  .asciz "ENTER A SEED OR ROLL ONE"
4:  .asciz "CREWS SAVED"
5:  .asciz "REVIEW OR RESUME A RECORDING"
6:  .asciz "TODAY"
7:  .asciz "ECOLOGIES        SIGNALS"
file_words:
    .long 1f,2f,3f,4f
1:  .asciz "LIVE"
2:  .asciz "SAVED"
3:  .asciz "NO POWER"
4:  .asciz "BREACH"
.text
enter_deck:
    call clear_ui
    call journal_clear
    call daily_calendar
    mov dword ptr [reopen],2
    call catalog_refresh
    mov edi,42
    call new_game
    xor eax,eax
    cmp dword ptr [catalog_active],-1
    sete al
    mov [menu_row],eax
    mov dword ptr [page],DECK
    jmp handled

# Click dispatch uses the same actions as the physical keys.
route_click:
    cmp edx,31
    jae .Lbody_click
    cmp esi,78
    jae .Lheader_end
    mov edi,'x'
    jmp ui_key
.Lheader_end:
    mov eax,[page]
    bt dword ptr [audio_headers],eax
    jnc 3f
    lea eax,[rsi-475]
    cmp eax,92
    jb 4f
    jmp 2f
3:  cmp dword ptr [audio_notice],0
    je 2f
    call sound_position
    mov ecx,esi
    sub ecx,eax
    cmp ecx,66
    jae 2f
4:  mov edi,'u'
    jmp ui_key
2:
    cmp dword ptr [lesson],0
    je handled
    cmp dword ptr [lesson],3
    jne 1f
    sub esi,380
    cmp esi,50
    jae handled
    mov edi,'i'
    jmp ui_key
1:
    cmp esi,549
    jb handled
    mov edi,'i'
    jmp ui_key
.Lbody_click:
    cmp dword ptr [lesson],2
    jne 1f
    cmp dword ptr [page],ENDING
    jne 1f
    cmp esi,312
    jae 1f
    lea eax,[rdx-289]
    cmp eax,29
    jae 1f
    mov edi,'f'
    jmp ui_key
1:
    cmp dword ptr [page],DECK
    jb click
    cmp edx,323
    jae click
.Lmenu_row:
    cmp dword ptr [page],ECHO
    je echo_click
    cmp dword ptr [page],DEBRIEF
    je debrief_click
    cmp dword ptr [page],JOURNAL
    je journal_click
    cmp dword ptr [page],DAILY
    je daily_click
    cmp dword ptr [page],FILES
    ja handled
    je .Lfile_click
    cmp esi,335
    jb handled
    cmp dword ptr [page],CALLS
    je .Lcall_click
    lea eax,[rdx-69]
    xor edx,edx
    mov ecx,34
    div ecx
    cmp eax,7
    jae handled
    movzx edi,byte ptr deck_keys[rax]
    jmp ui_key
.Lcall_click:
    lea eax,[rdx-62]
    xor edx,edx
    mov ecx,26
    div ecx
    cmp eax,6
    jae handled
    jmp select_call
.Lfile_click:
    lea eax,[rdx-76]
    xor edx,edx
    mov ecx,25
    div ecx
    cmp eax,8
    jae handled
    add eax,[shelf_top]
    cmp eax,[catalog_count]
    jae handled
    mov [menu_row],eax
    jmp handled

menu_key:
    cmp edi,'x'
    je enter_deck
    cmp eax,ECHO
    je echo_key
    cmp edi,27
    je enter_deck
    cmp eax,DAILY
    je daily_key
    cmp eax,JOURNAL
    je journal_key
    cmp eax,DECK
    je 2f
    cmp edi,'j'
    jne 1f
    mov edi,131
1:  cmp edi,'k'
    jne 2f
    mov edi,130
2:  cmp eax,CALLS
    je .Lcall_key
    cmp eax,FILES
    je .Lfile_key
    cmp edi,'?'
    je open_help
    cmp edi,13
    jne 3f
    mov eax,[menu_row]
    movzx edi,byte ptr deck_keys[rax]
3:  cmp edi,'f'
    je first_flight
    cmp edi,'j'
    je open_journal
    cmp edi,'d'
    je open_daily
    cmp edi,'n'
    jne 4f
    mov eax,DECK
    jmp new_seed
4:  cmp edi,'r'
    je rescue_calls
    cmp edi,'l'
    je .Lshelf
    cmp edi,'c'
    jne 5f
    mov eax,[catalog_active]
    cmp eax,-1
    jne open_record
    mov eax,14
    jmp alert
5:  mov ecx,7
    call menu_cycle
    jmp handled
.Lshelf:
    mov dword ptr [shelf_top],0
    mov dword ptr [menu_row],0
    mov dword ptr [page],FILES
    jmp handled
.Lfile_key:
    mov ecx,[catalog_count]
    test ecx,ecx
    jz handled
    mov eax,[menu_row]
    cmp edi,13
    je open_record
    cmp edi,129
    je .Lnext_eight
    cmp edi,128
    jne 1f
    sub eax,8
    jns 3f
    xor eax,eax
    jmp 3f
.Lnext_eight:
    add eax,8
    cmp eax,ecx
    jb 3f
    xor eax,eax
    jmp 3f
1:  call menu_cycle
3:  mov [menu_row],eax
    and eax,-8
    mov [shelf_top],eax
    jmp handled
open_record:
    shl eax,6
    lea rdi,catalog[rax]
    call verify_file
    test eax,eax
    jz restore_game
    call enter_deck
    mov eax,15
    jmp alert

.Lcall_key:
    cmp edi,13
    je take_over
    cmp edi,'h'
    je .Ltoggle
    cmp edi,'?'
    jne 1f
.Ltoggle:
    xor dword ptr [show_hint],1
    jmp handled
1:  lea eax,[rdi-'1']
    cmp eax,5
    jbe select_call
    mov ecx,6
    call menu_cycle
    jmp select_call
menu_cycle:
    mov eax,[menu_row]
    cmp edi,128
    jb 1f
    cmp edi,131
    ja 1f
    mov esi,offset menu_row
    jmp cycle
1:  ret
rescue_calls:
    xor eax,eax
select_call:
    mov [menu_row],eax
    mov dword ptr [show_hint],0
    mov dword ptr [page],CALLS
    lea edi,[rax+1]
    call case_build
    jmp handled
take_over:
    mov edi,[incident]
    jmp case_launch
retry_prompt:
    mov eax,13
    jmp alert

# Number of the current case -> offset into transcripts in eax.
transcript:
    imul eax,[incident],28
    add eax,offset transcripts-28
    ret

deck_header:
    txt 277,11,FOG,"KESTREL 09"
    txt 378,11,COOL,"17 JUL 1997"
    call sound_label
    txt 585,11,GOLD,"V2.0"
    ret

deck_view:
    push rbx
    push r12
    push r13
    plaque 18,45,328,260
    mov edi,1
    mov eax,[rescued]
    and eax,126
    jz 1f
    inc edi
    cmp eax,126
    jne 1f
    inc edi
1:
    mov esi,[frame]
    call signal_art
    panel 356,38,274,274
    mov eax,[rescued]
    and eax,126
    cmp eax,126
    jne 1f
    txt 480,52,LIME,"ALL CREWS SAFE"
    panel 33,247,298,44
    txt 45,255,MINT,"03.29 GMT    /    INCOMING"
    txt 45,269,WHITE,"ALL SIX CALLS CAME FROM B. WE'RE STILL IN A."
    jmp 2f
1:  txt 480,52,MINT,"ICE STATION   09"
2:
    txt 371,46,WHITE,"XENOLAB",2
    bar 370,65,243,1,RAIL
    xor ebx,ebx
    mov r12d,69
.Ldeck_row:
    mov r13d,WHITE
    cmp ebx,[menu_row]
    jne 2f
    bar 367,r12d,250,31,RAIL
    bar 367,r12d,3,31,GOLD
    mov r13d,GOLD
2:  test ebx,ebx
    jnz 3f
    cmp dword ptr [catalog_active],-1
    jne 3f
    mov r13d,STEEL
3:  add r12d,5
    small_label 379,r12d,r13d,deck_labels[rbx*4]
    add r12d,13
    test ebx,ebx
    jnz 4f
    mov eax,[catalog_active]
    test eax,eax
    jns 5f
    txt 403,r12d,COOL,"NO OPEN FLIGHT"
    jmp 6f
5:  shl eax,6
    movzx ecx,byte ptr catalog[rax+C_CASE]
    test ecx,ecx
    jz 7f
    imul ecx,ecx,28
    small_label 403,r12d,FOG,transcripts[rcx-28]
    jmp 6f
7:
    mov rax,catalog[rax+C_SEED]
    push rax
    txt 403,r12d,FOG,"SEED"
    pop rax
    mov edi,436
    mov esi,r12d
    mov edx,FOG
    mov r8d,1
    call digits
    jmp 6f
4:  small_label 403,r12d,FOG,deck_sub[rbx*4]
    cmp ebx,5
    jne 1f
    num 445,r12d,WHITE,[days]
    cmp dword ptr [days+8],0
    je 6f
    txt 512,r12d,GOLD,"STAR EARNED"
    jmp 6f
1:  cmp ebx,6
    jne 1f
    num 469,r12d,MINT,[known]
    txt 476,r12d,FOG,"/5"
    num 556,r12d,MINT,[unlocked]
    txt 563,r12d,FOG,"/3"
    jmp 6f
1:
    cmp ebx,3
    jne 6f
    mov edi,485
    mov r9d,1
7:  mov r8d,STEEL
    bt [rescued],r9d
    jnc 8f
    mov r8d,LIME
8:  mov esi,r12d
    mov edx,12
    mov ecx,7
    call rect
    add edi,17
    inc r9d
    cmp r9d,6
    jbe 7b
6:  add r12d,16
    inc ebx
    cmp ebx,7
    jb .Ldeck_row
    pop r13
    pop r12
    pop rbx
    ret

calls_view:
    push rbx
    push r12
    push r13
    call live_port
    panel 326,35,307,282
    txt 338,46,MINT,"DISTRESS BAND  /  SELECT A TRANSMISSION"
    xor ebx,ebx
    mov r12d,62
1:  mov r13d,FOG
    cmp ebx,[menu_row]
    jne 2f
    bar 335,r12d,288,22,RAIL
    bar 335,r12d,3,22,GOLD
    mov r13d,GOLD
2:  add r12d,7
    lea eax,[rbx+1]
    num 345,r12d,r13d,eax
    imul ecx,ebx,28
    small_label 364,r12d,r13d,transcripts[rcx]
    lea eax,[rbx+1]
    bt [rescued],eax
    jnc 4f
    txt 577,r12d,LIME,"SAVED"
    jmp 3f
4:  call carrier
3:  add r12d,19
    inc ebx
    cmp ebx,6
    jb 1b
    bar 337,219,281,1,RAIL
    call transcript
    mov ebx,eax
    cmp dword ptr [show_hint],0
    je 4f
    txt 339,231,GOLD,"RECOVERY HINT   /   H TO CLOSE"
    add ebx,8
    jmp 5f
4:  txt 339,231,RED,"OPEN CHANNEL   /   CREW TAPE"
5:  small_label 339,249,WHITE,[rbx+4]
    small_label 339,263,WHITE,[rbx+8]
    txt 339,290,COOL,"TARGET"
    mov eax,[goal]
    small_label 390,290,LIME,[goals+rax*4]
    panel 10,289,302,29
    txt 21,300,FOG,"LEAK         SLIDES         DOSES       CR"
    num 56,300,GOLD,[dirt]
    mov eax,3
    sub eax,[nslides]
    num 146,300,MINT,eax
    num 230,300,WHITE,[doses]
    num 281,300,GOLD,[credits]
    pop r13
    pop r12
    pop rbx
    ret

# Tiny oscilloscopes. Only the tuned carrier scrolls. This animation is
# independent of both the culture and its sample noise.
carrier:
    imul r9d,ebx,29
    mov r8d,0x355966
    cmp ebx,[menu_row]
    jne 1f
    mov r8d,MINT
    mov eax,[frame]
    shr eax,2
    add r9d,eax
1:  mov edi,513
2:  mov ecx,r9d
    imul ecx,ecx
    imul ecx,ecx,0x6b43a9df
    shr ecx,28
    imul ecx,ecx
    shr ecx,5
    lea esi,[r12+3]
    sub esi,ecx
    lea ecx,[rcx*2+1]
    mov edx,2
    call rect
    inc r9d
    add edi,4
    cmp edi,609
    jb 2b
    ret

files_view:
    push rbx
    push r12
    push r13
    push r14
    panel 11,38,618,276
    txt 26,51,MINT,"NEWEST FIRST       SEED                  TICK    USED    HOLD    FLIGHT               STATUS"
    bar 25,68,588,1,RAIL
    mov ebx,[shelf_top]
    mov r12d,76
.Lfile_row:
    cmp ebx,[catalog_count]
    jae .Lfile_end
    imul r13d,ebx,64
    add r13d,offset catalog
    cmp ebx,[menu_row]
    jne 1f
    bar 24,r12d,587,22,RAIL
    bar 24,r12d,3,22,GOLD
1:  add r12d,7
    lea eax,[rbx+1]
    num 33,r12d,GOLD,eax
    # The first eight hex digits distinguish branches of the same seed.
    mov ecx,8
2:  mov al,[r13+4+rcx]
    cmp al,'a'
    jb 3f
    sub al,32
3:  mov tube[rcx-1],al
    loop 2b
    mov byte ptr [tube+8],0
    label 59,r12d,COOL,"offset tube"
    mov rax,[r13+C_SEED]
    mov edi,140
    mov esi,r12d
    mov edx,WHITE
    mov r8d,1
    call digits
    num 272,r12d,FOG,[r13+C_TICK]
    num 320,r12d,FOG,[r13+C_USED]
    num 368,r12d,MINT,[r13+C_HOLD]
    movzx eax,byte ptr [r13+C_CASE]
    test eax,eax
    jz 4f
    imul eax,eax,28
    small_label 416,r12d,WHITE,transcripts[rax-28]
    jmp 5f
4:  txt 416,r12d,COOL,"EXPEDITION"
5:  mov eax,[r13+C_OUTCOME]
    mov r14d,RED
    cmp eax,1
    ja 6f
    mov r14d,LIME
    je 6f
    mov r14d,GOLD
6:  mov eax,[r13+C_OUTCOME]
    small_label 542,r12d,r14d,file_words[rax*4]
    add r12d,18
    inc ebx
    cmp r12d,276
    jb .Lfile_row
.Lfile_end:
    cmp dword ptr [catalog_count],0
    jne 1f
    txt 157,154,WHITE,"NO RECORDINGS YET. START A FLIGHT FROM THE DECK."
    jmp 2f
1:  bar 25,280,588,1,RAIL
    txt 29,293,FOG,"LIVE FLIGHTS FORK A NEW LOG. SEALED FLIGHTS OPEN FOR REVIEW."
    txt 498,293,COOL,"RECORDS"
    num 553,293,MINT,[catalog_count]
2:  pop r14
    pop r13
    pop r12
    pop rbx
    ret
