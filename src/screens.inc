# Read-only presentation data.
.macro item s
    .long .Lit\@
    .pushsection .rodata.str1.1,"aMS",@progbits,1
.Lit\@: .asciz "\s"
    .popsection
.endm
.section .rodata
.balign 8
views: .quad lab_view,pin_view,twin_view,book_view,graft_view,trace_view,guide_view,entry_view,end_view,radio_view,deck_view,calls_view,files_view
    .quad journal_view,daily_view,debrief_view,echo_view
alerts:
    item ""
    item "RUN SEALED. R RETRY OR N NEW SEED."
    item "NO DOSES. PUBLISH IN [B] BOOK, THEN [D] BUY."
    item "ALL THREE SLIDES USED. REVIEW THEM IN [B] BOOK."
    item "ALREADY TESTED. FIND THE PAIR IN [B] BOOK."
    item "ALREADY PUBLISHED. CHOOSE ANOTHER SLIDE."
    item "NEED MORE CREDITS. PUBLISH A NEW ASSAY."
    item "REPAIR ALREADY AT MAXIMUM."
    item "GRAFT SYRINGE EMPTY. ONE USE PER FLIGHT."
    item "PREDICT A SIDE EFFECT. CHANGE TARGET WITH UP/DOWN."
    item "ENTER A DECIMAL SEED FROM 0 TO 18446744073709551615."
    item "CHOOSE A TREATMENT 1-8 BEFORE YOU LOAD A SLIDE."
    item "NO RECORD. SELECT A TREATMENT AND PRESS S IN LAB."
    item "PRESS R AGAIN TO RETRY FROM THE CREW HANDOVER."
    item "NO LIVE FLIGHT. TRY F FOR A GUIDED LANDING."
    item "RECORD CHANGED OR UNAVAILABLE. LIST REFRESHED."
    item "LOG FAILED. PRESS X AGAIN TO LEAVE WITHOUT SAVING."
    item "FINISH A FLIGHT IN THIS ECOLOGY TO PRACTISE IT."
titles:
    item "LIVE HABITAT"
    item "PIN PREDICTION"
    item "TWIN-WELL ASSAY"
    item "FIELD NOTEBOOK"
    item "GRAFT TRANSFER"
    item "BLACK BOX"
    item "FLIGHT MANUAL"
    item "NEW FLIGHT"
    item "FLIGHT REPORT"
    item "DOWNLINK"
    item "FLIGHT DECK"
    item "RESCUE CALLS"
    item "FLIGHT RECORDS"
    item "FIELD JOURNAL"
    item "DAILY FLIGHT"
    item "FLIGHT DEBRIEF"
    item "UNDER THE ICE"
names:
    item "PLANT"
    item "BACTERIA"
    item "FUNGUS"
    item "NUTRIENT"
    item "TOXIN"
    item "UV LAMP"
colors: .long LIME,BLUE,0xff946d,0xfad075,0xf286bd,0xb8acff
goals:
    item "PLANT >= 60"
    item "TOXIN <= 15"
    item "PLANT + BACTERIA BOTH >= 25"
strains:
    item "UV SENSITIVE"
    item "NUTRIENT LIMITED"
    item "TOXIN DRIVEN"
    item "FRAGILE SYMBIOSIS"
    item "DETOX ECOSYSTEM"
ops:
    item "WAIT"
    item "HIGH UV"
    item "LOW UV"
    item "ADD NUTRIENT"
    item "ADD TOXIN"
    item "ANTIDOTE"
    item "CUT FUNGUS"
    item "CLEAR BACTERIA"
    item "STERILISE"
    item "BIO SCAN"
    item "CHEM SCAN"
    item "TEST ON SLIDE"
    item "PUBLISH"
    item "GRAFT"
    item "CALIBRATE"
    item "PATCH SEAL"
    item "BUY ANTIDOTE"
    item "IMPACT"
descriptions:
    item "LET THE CULTURE DEVELOP. SPACE ALSO WAITS."
    item "SET UV TO 100. MAY BURN OR CREATE TOXIN."
    item "SWITCH OFF UV. WATCH FOR DELAYED EFFECTS."
    item "FEED +20. ONLY SOME PLANTS CAN USE IT."
    item "TOXIN +20. SUPPRESSES BACTERIA."
    item "TOXIN -20. USES A DOSE. BUY MORE IN [B]."
    item "REMOVE ALL CORAL THREADS. EFFECT MAY LAG."
    item "REMOVE SCRUBBERS. SPORES MAY RESEED THEM."
    item "STRIP UP TO 50 FUNGUS. MAY WIPE IT OUT."
    item "SHARPEN THE FIRST 3 READINGS THIS TICK."
    item "SHARPEN NUTRIENT AND TOXIN THIS TICK."
# Each cap carries a gold key and an ivory function.
.macro button key,what
    .long .Lkey\@,.Lwhat\@
    .pushsection .rodata.str1.1,"aMS",@progbits,1
.Lkey\@: .asciz "\key"
.Lwhat\@: .asciz "\what"
    .popsection
.endm
buttons:
    button "ENTER","APPLY"
    button "S","TEST SLIDE"
    button "B","NOTEBOOK"
    button "T","TRACE"
    button "?","GUIDE"
    button "ENTER","RUN"
    button "UP DN","TARGET"
    button "< >","UP / DOWN"
    button "ESC","BACK"
    button "?","GUIDE"
    button "R","REPLAY"
    button "P","PUBLISH"
    button "G","GRAFT"
    button "B","NOTEBOOK"
    button "ESC","LAB"
    button "ENTER","VIEW PAIR"
    button "P","PUBLISH"
    button "D","BUY DOSE"
    button "M","MEND"
    button "A","CALIBRATE"
    button "ENTER","INJECT"
    button "UP DN","CHANNEL"
    button "< >","WELL"
    button "ESC","CANCEL"
    button "?","GUIDE"
    button "<","EARLIER"
    button ">","LATER"
    button "UP DN","CHANNEL"
    button "S","TEST DROP"
    button "ESC","RETURN"
    button "<","PREVIOUS"
    button ">","NEXT"
    button "ENTER","CONTINUE"
    button "ESC","RETURN"
    button "?","RETURN"
    button "ENTER","LAUNCH"
    button "BACK","DELETE"
    button "C","CLEAR"
    button "R","RANDOM"
    button "ESC","CANCEL"
    button "R","RETRY"
    button "N","NEW SEED"
    button "B","NOTEBOOK"
    button "T","TRACE"
    button "Y","DEBRIEF"
    button "<","PREVIOUS"
    button ">","NEXT"
    button "B","NOTEBOOK"
    button "T","TRACE"
    button "ESC","RETURN"

    button "UP","PREVIOUS"
    button "DN","NEXT"
    button "ENTER","SELECT"
    button "?","MANUAL"
    button "Q","QUIT"
    button "UP","PREVIOUS"
    button "DN","NEXT"
    button "ENTER","TAKE OVER"
    button "H","HINT"
    button "ESC","DECK"
    button "UP","PREVIOUS"
    button "DN","NEXT"
    button "ENTER","OPEN"
    button ">","NEXT PAGE"
    button "ESC","DECK"
    button "UP","PREVIOUS"
    button "DN","NEXT"
    button "ENTER","PRACTISE"
    button "V","SIGNALS"
    button "ESC","DECK"
    button "<","OLDER"
    button ">","NEWER"
    button "ENTER","LAUNCH"
    button "D","TODAY"
    button "ESC","DECK"
    button "T","EVENT"
    button "B","SLIDE"
    button "R","RETRY"
    button "V","RADIO"
    button "ESC","REPORT"
    button "<","PREVIOUS"
    button ">","NEXT"
    button "ENTER","NEXT"
    button "J","JOURNAL"
    button "ESC","RETURN"
    # Sealed twin wells, notebook and trace, in review_rows order.
    button "R","REPLAY"
    button "T","TRACE"
    button "V","RADIO"
    button "B","NOTEBOOK"
    button "ESC","BACK"
    button "ENTER","VIEW PAIR"
    button "<","PREVIOUS"
    button ">","NEXT"
    button "T","TRACE"
    button "ESC","BACK"
    button "<","EARLIER"
    button ">","LATER"
    button "UP DN","CHANNEL"
    button "B","NOTEBOOK"
    button "ESC","BACK"

.text
console:
    bar 0,0,640,31,INK
    bar 1,1,638,1,HIGH
    bar 2,2,636,26,0x424d61
    panel 14,2,612,26
    bolt 3,10
    bolt 628,10
    cmp dword ptr [page],DECK
    je .Lmark
    bar 20,6,55,17,RAIL
    txt 28,11,GOLD,"X MENU"
    txt 89,11,WHITE,"XENOLAB"
    jmp .Lheading
.Lmark:
    # Flight mark
    mov ecx,14
1:  mov eax,ecx
    imul edx,eax,2556
    lea rdi,fb[rdx+7*2560+36*4]
    mov eax,WHITE
    mov [rdi],eax
    mov [rdi+4],eax
    mov [rdi+8],eax
    mov [rdi+12],eax
    mov eax,GOLD
    mov [rdi+24],eax
    mov [rdi+28],eax
    mov [rdi+32],eax
    loop 1b
    txt 50,9,0x554b42,"XENOLAB",2
    txt 50,8,WHITE,"XENOLAB",2
    txt 51,8,WHITE,"XENOLAB",2
.Lheading:
    bar 145,7,1,15,STEEL
    mov eax,[page]
    cmp eax,LAB
    jne 1f
    cmp dword ptr [daily_active],0
    je 3f
    txt 156,11,GOLD,"DAILY FLIGHT"
    jmp 2f
3:
    cmp dword ptr [incident],0
    je 1f
    call transcript
    small_label 152,11,MINT,[rax]
    jmp 2f
1:  small_label 158,11,MINT,[titles+rax*4]
2:
    bar 260,7,1,15,STEEL
    mov eax,[page]
    cmp eax,DECK
    jb 1f
    cmp eax,CALLS
    je 1f
    cmp eax,DAILY
    je 1f
    cmp eax,DEBRIEF
    jne deck_header
1:
    txt 273,11,COOL,"SEED"
    mov rax,[seed]
    mov edi,306
    mov esi,11
    mov edx,FOG
    mov r8d,1
    call digits
    bar 434,7,1,15,STEEL
    txt 447,11,FOG,"TICK"
    num 480,8,WHITE,[tick],2
    bar 516,7,1,15,STEEL
    txt 528,11,FOG,"ACTIONS"
    mov eax,30
    sub eax,[used]
    mov edi,582
    mov esi,8
    mov edx,GOLD
    mov r8d,2
    call digits
    cmp dword ptr [saved_error],0
    je 1f
    bar 265,6,167,17,DARK
    txt 277,11,RED,"LOG WRITE FAILED"
1:  ret
footer:
    push r12
    push r13
    push r14
    bar 0,321,640,39,0x111827
    bar 0,322,640,1,0x7d8191
    bar 1,323,638,34,0x242a3a
    call key_row
    imul r12d,ecx,40             # five pairs of 32-bit label addresses
    add r12d,offset buttons
    mov r13d,6
1:  coords r13d,325,124,31
    call keycap
    # Center the two legends as a group.
    mov esi,[r12]
    mov edi,[r12+4]
    xor ecx,ecx
2:  cmp byte ptr [rsi+rcx],0
    je 3f
    inc ecx
    jmp 2b
3:  cmp byte ptr [rdi],0
    je 4f
    inc edi
    inc ecx
    jmp 3b
4:  imul ecx,ecx,3
    lea r14d,[r13+56]
    sub r14d,ecx
    small_label r14d,336,GOLD,[r12]
    lea r14d,[rax+12]
    small_label r14d,336,WHITE,[r12+4]
    add r12,8
    add r13d,126
    cmp r13d,636
    jb 1b
    pop r14
    pop r13
    pop r12
    ret

# Draw a single port. rcx points at observed readings.
port:
    push rdi
    push rsi
    push rdx
    push rcx
    call bezel
    pop rcx
    pop rdx
    pop rsi
    pop rdi
    mov r8d,[frame]
    mov r9d,[seed]
    xor r9d,[seed+4]
    jmp specimen

# Vented housing in the corners of the lab.
vent:
    mov edx,30
    mov ecx,5
    mov r9d,4
1:  mov r8d,0x596577
    call rect
    dec ecx
    mov r8d,INK
    call rect
    inc ecx
    add esi,8
    dec r9d
    jnz 1b
    ret
.section .bss
smooth: .skip 24
.text
live_port:
    seam 0,101,313
    seam 0,244,319
    scratch 15,31
    mov eax,[event_no]
    shl eax,6
    lea rcx,history[rax]
    cmp dword ptr [age],12
    jae 3f
    test eax,eax
    jz 3f
    mov edx,20
1:  mov edi,[rcx+rdx-64]
    mov esi,[rcx+rdx]
    sub esi,edi
    imul esi,[age]
    imul esi,5462
    sar esi,16
    add edi,esi
    mov smooth[rdx],edi
    sub edx,4
    jns 1b
    mov ecx,offset smooth
3:  mov edi,161
    mov esi,163
    mov edx,128
    call port
    mov edi,2
    mov esi,57
    call tape
    lever 291,199
    bolt 10,36
    bolt 301,39
    mov edi,271
    mov esi,44
    call vent
    bolt 8,88
    bolt 298,92
    bolt 9,264
    bolt 302,264
    bar 4,120,14,21,INK
    bar 6,122,10,17,STEEL
    bar 7,123,8,15,0x1b2332
    led 6,126,GOLD
    # Instrument activity
    panel 6,159,17,62
    led 10,165,MINT
    led 10,178,0x283548
    led 10,191,GOLD
    mov edx,0x352832
    test dword ptr [frame],16
    jz 4f
    mov edx,RED
4:  mov edi,10
    mov esi,204
    jmp lamp

lab_view:
    push rbx
    push r12
    push r13
    push r14
    push r15
    call live_port
    bar 319,31,3,290,INK
    bar 322,31,1,290,STEEL
    panel 328,35,305,29
    txt 338,46,GOLD,"3X"
    mov eax,[goal]
    small_label 362,46,WHITE,[goals+rax*4]
    txt 545,46,GOLD,"HOLD"
    xor ebx,ebx
1:  imul edi,ebx,16
    add edi,580
    mov esi,44
    mov edx,0x2d3947
    cmp ebx,[hold]
    jae 2f
    mov edx,LIME
2:  call lamp
    inc ebx
    cmp ebx,3
    jb 1b
    panel 328,67,305,101
    mov r14d,[event_no]
    shl r14d,6
    add r14d,offset history
    xor ebx,ebx
    mov r12d,77
3:  mov r13d,colors[rbx*4]
    bar 338,r12d,3,7,r13d
    small_label 348,r12d,FOG,[names+rbx*4]
    num 412,r12d,r13d,[reading+rbx*4]
    cmp dword ptr [event_no],0
    je 4f
    mov eax,[r14+rbx*4]
    sub eax,[r14+rbx*4-64]
    mov edi,442
    mov esi,r12d
    mov edx,COOL
    test eax,eax
    jz 4f
    mov edx,FOG
    call signed_digits
4:  inc r12d
    bar 475,r12d,101,5,RAIL
    mov edx,[reading+rbx*4]
    # The counter latches immediately. The mechanical bar takes twelve
    # frames to settle to it, driven by the same observation as the lens.
    cmp dword ptr [event_no],0
    je .Lsettled
    cmp dword ptr [age],12
    jae .Lsettled
    mov edx,[smooth+rbx*4]
.Lsettled:
    mov r8d,r13d
    call rect
    # Hierarchical ten-unit ticks
    mov r15d,484
5:  bar r15d,r12d,1,5,0x0d2a2e
    add r15d,10
    cmp r15d,575
    jb 5b
    cmp dword ptr [goal],0
    jne .Lother
    test ebx,ebx
    jnz .Lno_tick
    mov edi,535
    jmp .Lnotch
.Lother:
    cmp dword ptr [goal],1
    jne .Lboth
    cmp ebx,4
    jne .Lno_tick
    mov edi,490
    jmp .Lnotch
.Lboth:
    cmp ebx,1
    ja .Lno_tick
    mov edi,500
.Lnotch:
    lea esi,[r12-2]
    bar edi,esi,1,9,WHITE
.Lno_tick:
    dec r12d
    cmp ebx,5
    je 7f
    txt 589,r12d,COOL,"+/-"
    mov eax,[bio_err]
    cmp ebx,3
    jb 6f
    mov eax,[chem_err]
6:  mov edi,608
    mov esi,r12d
    mov edx,FOG
    cmp eax,5
    jbe 8f
    mov edx,RED
8:  call signedless
    jmp 9f
7:  txt 589,r12d,COOL,"FIXED"
9:  inc ebx
    add r12d,15
    cmp ebx,6
    jb 3b
    panel 328,169,305,19
    txt 337,175,FOG,"LEAK"
    mov edx,GOLD
    cmp dword ptr [dirt],20
    jb 1f
    mov edx,RED
1:  num 368,175,edx,[dirt]
    txt 382,175,COOL,"/40"
    txt 430,175,FOG,"SLIDES"
    mov eax,3
    sub eax,[nslides]
    num 477,175,MINT,eax
    txt 516,175,FOG,"DOSES"
    num 552,175,MINT,[doses]
    txt 584,175,FOG,"CR"
    num 605,175,GOLD,[credits]
    panel 328,189,305,88
    bar 478,194,1,77,RAIL
    xor ebx,ebx
    mov r12d,194
    mov r13d,335
.Lmenu:
    mov r14d,FOG
    mov r15d,COOL
    cmp ebx,11
    je .Lshortcut
    cmp ebx,[pick]
    jne .Lop
    lea esi,[r12-1]
    mov edi,r13d
    mov edx,138
    mov ecx,12
    mov r8d,GOLD
    call rect
    mov r14d,INK
    mov r15d,0x603323
.Lop:
    add r13d,4
    add r12d,2
    cmp ebx,10
    je .Lchem
    num r13d,r12d,r15d,ebx
    jmp 1f
.Lchem:
    txt r13d,r12d,r15d,"C"
1:  add r13d,18
    small_label r13d,r12d,r14d,[ops+rbx*4]
    sub r13d,22
    sub r12d,2
    inc ebx
    add r12d,13
    cmp ebx,6
    jne .Lmenu
    mov r12d,194
    mov r13d,485
    jmp .Lmenu
.Lshortcut:
    txt 489,261,MINT,"S  TEST ON SLIDE"
    panel 328,279,305,40
    mov ebx,[pick]
    cmp dword ptr [event_no],0
    jne 1f
    cmp ebx,6
    jne 1f
    txt 338,287,GOLD,"1997 / CRASH   AUTO > CUT FUNGUS TO SAVE AIR."
    txt 338,301,RED,"IN RED INK > IT LIED BEFORE. [S] TEST FIRST."
    jmp 5f
1:  cmp ebx,9
    jae 3f
    txt 338,287,GOLD,"1 ACTION   +1 TICK    LEAK +"
    movzx eax,byte ptr risk[rbx]
    sub eax,[seal]
    jns 2f
    xor eax,eax
2:  num 508,287,GOLD,eax
    jmp 4f
3:  txt 338,287,GOLD,"1 ACTION   NO TICK    BIAS LOCKED PER TICK"
4:  small_label 338,301,WHITE,[descriptions+rbx*4]
5:  panel 10,289,302,29
    mov eax,[event_no]
    test eax,eax
    jnz 6f
    txt 24,300,MINT,"ARROWS SELECT   ENTER APPLIES TO LIVE HABITAT"
    jmp 8f
6:  txt 22,300,COOL,"LAST"
    mov eax,[last_op]
    call op_label
    small_label 58,300,WHITE,[ops+rax*4]
    cmp dword ptr [dirt],20
    jb 7f
    cmp dword ptr [dirt],30
    jae .Lcritical
    txt 201,300,RED,"SENSOR DRIFT !"
    jmp 8f
.Lcritical:
    txt 188,300,RED,"CRITICAL / 40 LOSES"
    jmp 8f
7:  cmp dword ptr [hold],0
    je 9f
    txt 207,300,LIME,"HOLDING"
    num 258,300,LIME,[hold]
    txt 266,300,LIME,"/3"
    jmp 8f
9:  txt 213,300,COOL,"HOLD 0/3"
8:  cmp dword ptr [crew_tape],0
    je 9f
    panel 9,201,304,58
    call transcript
    mov ebx,eax
    cmp dword ptr [crew_tape],1
    jne 1f
    txt 22,211,GOLD,"CREW TAPE   /   Z AGAIN FOR A HINT"
    jmp 2f
1:  add ebx,8
    txt 22,211,MINT,"RECOVERY HINT   /   Z TO CLOSE"
2:  small_label 22,227,WHITE,[rbx+4]
    small_label 22,240,FOG,[rbx+8]
9:  cmp dword ptr [daily_active],0
    je 1f
    call daily_badge
1:  pop r15
    pop r14
    pop r13
    pop r12
    pop rbx
    ret
signedless:
    mov r8d,1
    jmp digits
op_label:
    cmp eax,-1
    jne 1f
    mov eax,17
    ret
1:  and eax,255
    cmp eax,10
    jbe 4f
    cmp eax,PUBLISH
    jae 2f
    mov eax,11
    ret
2:  cmp eax,GRAFT
    jae 3f
    mov eax,12
    ret
3:  cmp eax,CAL
    jae 5f
    mov eax,13
    ret
5:  sub eax,CAL-14
4:  ret

# Three candidate dependent variables. Direct self-predictions are refused.
pin_view:
    push rbx
    push r12
    push r13
    mov eax,[origin]
    cmp eax,[tick]
    je .Lfresh
    mov ecx,[cursor]
    shl ecx,6
    add ecx,offset history
    mov edi,161
    mov esi,163
    mov edx,128
    call port
    jmp .Lpair
.Lfresh:
    call live_port
.Lpair:
    panel 325,36,308,281
    txt 339,49,GOLD,"SLIDE / 06 TICKS    HABITAT PAUSED"
    txt 339,69,FOG,"A   CONTROL    LEAVE UNTOUCHED"
    txt 339,83,MINT,"B   TREATED"
    mov eax,[pick]
    small_label 429,83,WHITE,[ops+rax*4]
    bar 339,102,279,1,RAIL
    txt 339,116,WHITE,"AFTER SIX TICKS, WILL B BE HIGHER OR LOWER?"
    mov ebx,[pin]
    shr ebx,1
    cmp ebx,2
    jne 1f
    mov ebx,4
1:  bar 339,136,279,35,RAIL
    txt 348,143,FOG,"^"
    txt 348,157,FOG,"V"
    mov r12d,colors[rbx*4]
    small_label 365,146,r12d,[names+rbx*4],2
    txt 477,146,GOLD,"<",2
    txt 600,146,GOLD,">",2
    test dword ptr [pin],1
    je 2f
    txt 504,146,WHITE,"HIGHER",2
    jmp 3f
2:  txt 504,146,WHITE,"LOWER",2
3:  txt 339,184,FOG,"UP/DOWN CHOOSE READING. LEFT/RIGHT FLIP SIGN."
    txt 339,203,WHITE,"PIN IS FINAL. EACH TREATMENT GETS ONE TEST."
    txt 339,217,WHITE,"PUBLISH THE RESULT TO FUND REPAIRS OR DOSES."
    txt 339,231,MINT,"1 CR DATA   +1 IF GAP >= 2   +1 IF ALSO RIGHT"
    bar 339,250,279,1,RAIL
    txt 339,263,GOLD,"COST    1 SLIDE   1 ACTION   LEAK +"
    mov eax,3
    sub eax,[seal]
    num 552,263,GOLD,eax
    cmp dword ptr [dirt],37
    jae 4f
    txt 339,283,FOG,"USES A DROP ONLY. NO LIVE DOSE OR TICK."
    jmp 5f
4:  txt 339,283,RED,"DANGER / BREACH AT 40. CHECK YOUR SEAL."
5:  panel 13,288,295,29
    txt 27,299,MINT,"SAMPLE TICK"
    num 101,299,WHITE,[origin]
    txt 138,299,FOG,"1-8 CHANGE TREATMENT"
    pop r13
    pop r12
    pop rbx
    ret

# rbx holds the selected notebook leaf. Display both endpoints on one scale.
twin_view:
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15
    seam 0,102,640
    seam 0,219,640
    scratch 21,31
    scratch 582,241
    mov ebx,[leaf]
    shl ebx,9
    add ebx,offset slides
    mov eax,[clock]
    xor edx,edx
    mov ecx,14
    div ecx
    mov r15d,eax
    imul ebp,eax,24
    lea rcx,[rbx+rbp+A_LEFT]
    mov edi,169
    mov esi,163
    mov edx,125
    call port
    lea rcx,[rbx+rbp+A_RIGHT]
    mov edi,471
    mov esi,163
    mov edx,125
    call port
    mov edi,1
    mov esi,55
    call tape
    lever 610,226
    mov edi,9
    mov esi,235
    call vent
    mov edi,594
    mov esi,40
    call vent
    bolt 7,35
    bolt 626,36
    bolt 9,279
    bolt 622,279
    bolt 13,94
    bolt 616,94
    bolt 315,70
    bolt 315,231
    panel 6,125,16,65
    panel 618,125,16,65
    xor r12d,r12d
1:  mov edx,0x293344
    cmp r12d,r15d
    jae 2f
    mov edx,GOLD
2:  imul esi,r12d,9
    add esi,130
    mov edi,9
    call lamp
    mov edx,0x293344
    cmp r12d,r15d
    jae 3f
    mov edx,MINT
3:  imul esi,r12d,9
    add esi,130
    mov edi,621
    call lamp
    inc r12d
    cmp r12d,6
    jb 1b
    plaque 75,33,189,20
    txt 96,39,MINT,"A"
    txt 137,39,WHITE,"CONTROL"
    plaque 376,33,189,20
    txt 394,39,GOLD,"B"
    mov eax,[rbx+A_TAG]
    shr eax,3
    dec eax
    small_label 430,39,WHITE,[ops+rax*4]
    panel 287,33,66,17
    txt 296,38,FOG,"STEP"
    num 327,38,WHITE,r15d
    txt 334,38,FOG,"/6"
    panel 294,52,51,16
    txt 301,56,FOG,"+/-"
    mov eax,[rbx+A_NOISE]
    mov edx,MINT
    cmp eax,2
    jbe .Lpaired
    mov edx,RED
.Lpaired:
    num 323,56,edx,eax
    mov r12d,45
    mov r13d,MINT
    lea r14,[rbx+A_LEFT]
    call twin_scope
    mov r12d,347
    mov r13d,GOLD
    lea r14,[rbx+A_RIGHT]
    call twin_scope
    panel 10,298,620,21
    txt 21,305,FOG,"UP/DN CHANNEL"
    cmp r15d,6
    jae 4f
    txt 164,305,MINT,"< > SCRUB     R REPLAY"
    txt 445,305,FOG,"SPACE  SKIP TO END"
    jmp 8f
4:  mov eax,[metric]
    mov r13d,[rbx+rax*4+A_RIGHT+144]
    sub r13d,[rbx+rax*4+A_LEFT+144]
    txt 125,305,WHITE,"B - A"
    delta 165,305,GOLD,r13d
    txt 215,305,FOG,"PIN"
    mov eax,[rbx+A_TAG]
    shr eax,1
    and eax,3
    cmp eax,2
    jne 5f
    mov eax,4
5:  small_label 243,305,WHITE,[names+rax*4]
    test dword ptr [rbx+A_TAG],1
    jz 6f
    txt 298,305,WHITE,"UP"
    jmp 7f
6:  txt 298,305,WHITE,"DOWN"
7:  mov eax,[rbx+A_EARN]
    cmp eax,3
    je .Lyes
    cmp eax,1
    je .Lflat
    txt 341,305,RED,"REVERSED"
    jmp .Lcr
.Lyes:
    txt 341,305,LIME,"CONFIRMED"
    jmp .Lcr
.Lflat:
    txt 341,305,GOLD,"WEAK SIGNAL"
.Lcr:
    cmp dword ptr [rbx+A_PUB],0
    jne .Lprinted
    txt 462,305,GOLD,"PUBLISH FOR"
    num 538,305,GOLD,[rbx+A_EARN]
    txt 549,305,GOLD,"CR"
    jmp 8f
.Lprinted:
    txt 462,305,MINT,"PUBLISHED"
8:  pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret
twin_scope:
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15
    cmp r12d,45
    jne .Lrightscope
    plaque 45,268,248,28
    jmp .Lscopebody
.Lrightscope:
    plaque 347,268,248,28
.Lscopebody:
    lea eax,[r12+10]
    mov ebx,[metric]
    small_label eax,280,r13d,[names+rbx*4]
    lea edi,[r12+66]
    add r14,rbp
    mov eax,[r14+rbx*4]
    sub r14,rbp
    mov edx,WHITE
    mov esi,276
    mov r8d,2
    call digits
    add r12d,108
    mov ebp,6
1:  bar r12d,273,1,20,RAIL
    add r12d,21
    dec ebp
    jns 1b
    sub r12d,147
    bar r12d,282,127,1,RAIL
    xor ebp,ebp
2:  mov eax,[r14+rbx*4]
    imul eax,eax,13
    shr eax,6
    mov esi,292
    sub esi,eax
    mov edi,r12d
    mov edx,2
    mov ecx,2
    mov r8d,r13d
    call rect
    cmp ebp,r15d
    je 3f
    mov eax,[r14+rbx*4+24]
    imul eax,eax,13
    shr eax,6
    mov edx,292
    sub edx,eax
    mov ecx,21
    call segment
    inc ebp
    add r12d,21
    add r14,24
    jmp 2b
3:  pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret
# Plot a line x=edi, y=esi to x+ecx, y=edx, with color r8d.
# Oversample on the longer axis to avoid holes on very steep changes.
segment:
    push rbx
    push r12
    sub edx,esi
    mov r9d,edx
    mov eax,edx
    neg eax
    cmovs eax,edx
    cmp eax,ecx
    cmovb eax,ecx
    mov r10d,eax
    xor r11d,r11d
    mov ebx,edi
1:  mov eax,r11d
    imul eax,r9d
    cdq
    idiv r10d
    add eax,esi
    imul r12d,eax,640
    mov eax,r11d
    imul eax,ecx
    xor edx,edx
    div r10d
    add eax,r12d
    add eax,ebx
    mov fb[rax*4],r8d
    inc r11d
    cmp r11d,r10d
    jbe 1b
    pop r12
    pop rbx
    ret

graft_view:
    push rbx
    push r12
    push r13
    call live_port
    panel 325,36,308,281
    txt 339,49,GOLD,"ONE USE / REPLACE ONE CHANNEL, THEN TICK"
    txt 339,72,WHITE,"THEY USED THE SLIDE AS A TIME MACHINE."
    txt 339,85,FOG,"TAKE A LIVING SAMPLE FROM EITHER FUTURE."
    txt 339,98,FOG,"EVERYTHING ELSE STAYS IN THE PRESENT."
    bar 339,117,279,1,RAIL
    txt 339,136,COOL,"CHANNEL"
    txt 433,136,COOL,"LIVE"
    txt 488,136,MINT,"A"
    txt 557,136,GOLD,"B"
    mov ebx,[leaf]
    shl ebx,9
    add ebx,offset slides
    xor r12d,r12d
    mov r13d,152
1:  mov eax,[source]
    imul edi,eax,69
    add edi,481
    cmp r12d,[metric]
    jne 2f
    lea esi,[r13-3]
    mov ecx,13
    mov edx,38
    mov r8d,0x42636a
    call rect
2:  small_label 339,r13d,FOG,[names+r12*4]
    num 433,r13d,WHITE,[reading+r12*4]
    num 488,r13d,MINT,[rbx+r12*4+A_LEFT+144]
    num 557,r13d,GOLD,[rbx+r12*4+A_RIGHT+144]
    add r13d,16
    inc r12d
    cmp r12d,5
    jb 1b
    txt 339,243,FOG,"UP/DOWN CHANNEL     LEFT/RIGHT WELL"
    txt 339,266,GOLD,"1 ACTION   +1 TICK    LEAK"
    num 502,266,GOLD,[dirt]
    txt 524,266,GOLD,">"
    mov eax,[dirt]
    add eax,8
    sub eax,[seal]
    num 542,266,RED,eax
    txt 558,266,RED,"/40"
    txt 339,290,RED,"ENTER INJECTS INTO THE LIVE HABITAT."
    panel 13,288,295,29
    txt 50,299,MINT,"LIVE    /    BEFORE TRANSFER"
    pop r13
    pop r12
    pop rbx
    ret

# Research records are immutable; replay animates the stored samples.
book_view:
    push rbx
    push rbp
    push r12
    push r13
    push r14
    panel 10,36,620,163
    txt 24,47,WHITE,"ASSAYS"
    txt 103,47,FOG,"UP/DOWN SELECT   ENTER REOPEN   ESC RETURN"
    txt 490,47,GOLD,"CREDIT"
    num 542,44,GOLD,[credits],2
    bar 24,62,590,1,RAIL
    txt 26,71,COOL,"ID    TICK   TREATMENT          PIN              A      B     B-A     REWARD    STATUS"
    xor ebp,ebp
    mov r12d,89
    mov ebx,offset slides
1:  cmp ebp,[nslides]
    jae .Lempty
    cmp ebp,[leaf]
    jne 2f
    lea esi,[r12-5]
    bar 20,esi,597,17,RAIL
2:  lea eax,[rbp+1]
    num 27,r12d,GOLD,eax
    num 62,r12d,FOG,[rbx+A_STEP]
    mov eax,[rbx+A_TAG]
    shr eax,3
    dec eax
    small_label 104,r12d,WHITE,[ops+rax*4]
    mov r13d,[rbx+A_TAG]
    shr r13d,1
    and r13d,3
    cmp r13d,2
    jne 3f
    mov r13d,4
3:  mov r14d,colors[r13*4]
    small_label 218,r12d,r14d,[names+r13*4]
    test dword ptr [rbx+A_TAG],1
    jz 4f
    txt 274,r12d,FOG,"UP"
    jmp 5f
4:  txt 274,r12d,FOG,"DOWN"
5:  num 321,r12d,MINT,[rbx+r13*4+A_LEFT+144]
    num 362,r12d,GOLD,[rbx+r13*4+A_RIGHT+144]
    delta 398,r12d,WHITE,[rbx+A_DIFF]
    num 449,r12d,GOLD,[rbx+A_EARN]
    txt 465,r12d,GOLD,"CR"
    cmp dword ptr [rbx+A_PUB],0
    je 6f
    txt 506,r12d,COOL,"PUBLISHED"
    jmp 7f
6:  txt 506,r12d,MINT,"READY"
    jmp 7f
.Lempty:
    txt 26,r12d,COOL,"--           UNUSED SLIDE"
7:  inc ebp
    add ebx,512
    add r12d,21
    cmp ebp,3
    jb 1b
    bar 24,151,590,1,RAIL
    cmp dword ptr [nslides],0
    je .Lnewbook
    call evidence_hint
    jmp .Lhintdone
.Lnewbook:
    txt 25,161,FOG,"IN THE LAB, PRESS S TO TEST A TREATMENT. PUBLISH ONCE PER PAIR FOR 1 ACTION."
.Lhintdone:
    cmp dword ptr [grafted],0
    je 8f
    txt 25,178,GOLD,"GRAFT SPENT. THE TRANSPLANTED CHANNEL IS MARKED IN THE TRACE."
    jmp 9f
8:  txt 25,178,MINT,"ONE GRAFT LEFT. REOPEN A PAIR AND PRESS G TO BRING ONE CHANNEL BACK FROM STEP SIX."
9:  panel 10,203,620,113
    txt 25,215,WHITE,"SERVICE BAY    /    PURCHASES TAKE NO TIME OR ACTIONS"
    txt 25,237,GOLD,"D   ANTIDOTE"
    txt 156,237,FOG,"ONE EXTRA DOSE"
    txt 408,237,COOL,"STOCK"
    num 463,237,MINT,[doses]
    txt 534,237,GOLD,"2 CR"
    txt 25,255,GOLD,"M   MEND SEAL"
    txt 156,255,FOG,"-1 LEAK PER FUTURE PROCEDURE"
    txt 408,255,COOL,"LEVEL"
    num 463,255,MINT,[seal]
    mov eax,[seal]
    mov esi,255
    call price
    txt 25,273,GOLD,"A   CALIBRATE"
    txt 156,273,FOG,"NARROW FUTURE ERROR BANDS"
    txt 408,273,COOL,"LEVEL"
    num 463,273,MINT,[calib]
    mov eax,[calib]
    mov esi,273
    call price
    cmp dword ptr [outcome],0
    jne 1f
    txt 25,296,FOG,"PUBLISH COSTS 1 ACTION. CREDITS EXPIRE AFTER THIS FLIGHT."
    jmp 2f
1:  txt 25,296,RED,"FLIGHT SEALED. RECORDS ARE READ ONLY."
2:  call locks
    mov ebx,eax
    txt 454,296,GOLD,"[V] DOWNLINK"
    num 548,296,MINT,ebx
    txt 556,296,FOG,"/3"
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret
price:
    cmp eax,2
    je 1f
    test eax,eax
    jnz 2f
    txt 534,esi,GOLD,"2 CR"
    ret
1:  txt 534,esi,MINT,"MAX"
    ret
2:  txt 534,esi,GOLD,"4 CR"
    ret

# Left is a microscope time capsule. Right is a fixed-scale strip chart.
trace_view:
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15
    mov ebx,[cursor]
    shl ebx,6
    add ebx,offset history
    mov rcx,rbx
    mov edi,161
    mov esi,163
    mov edx,128
    call port
    panel 330,36,302,281
    txt 343,49,COOL,"EVENT"
    num 387,49,WHITE,[cursor]
    txt 409,49,COOL,"/"
    num 421,49,WHITE,[event_no]
    mov eax,[rbx+H_OP]
    call op_label
    small_label 469,49,GOLD,[ops+rax*4]
    txt 343,72,COOL,"TICK"
    num 384,72,WHITE,[rbx+H_TICK]
    txt 436,72,COOL,"LEAK"
    num 473,72,WHITE,[rbx+H_DIRT]
    txt 535,72,COOL,"HOLD"
    num 570,72,WHITE,[rbx+H_HOLD]
    txt 579,72,COOL,"/3"
    bar 343,89,275,1,RAIL
    mov r12d,[metric]
    mov r13d,colors[r12*4]
    small_label 343,102,r13d,[names+r12*4],2
    num 470,102,WHITE,[rbx+r12*4],2
    cmp r12d,5
    jae 1f
    txt 532,105,COOL,"+/-"
    mov eax,[rbx+H_BIO]
    cmp r12d,3
    jb 2f
    mov eax,[rbx+H_CHEM]
2:  num 557,105,FOG,eax
1:  bar 349,128,264,111,BLACK
    mov ebp,132
3:  bar 352,ebp,258,1,RAIL
    add ebp,25
    cmp ebp,233
    jb 3b
    mov ebp,352
4:  bar ebp,132,1,101,RAIL
    add ebp,32
    cmp ebp,609
    jb 4b
    mov r15d,256
    cmp dword ptr [event_no],0
    je 5f
    mov eax,256
    xor edx,edx
    div dword ptr [event_no]
    mov r15d,eax
5:  mov edi,[cursor]
    imul edi,r15d
    add edi,352
    bar edi,129,1,108,GOLD
    lea r14,history[r12*4]
    xor ebp,ebp
6:  mov edi,r15d
    imul edi,ebp
    add edi,352
    mov esi,232
    sub esi,[r14]
    mov edx,2
    mov ecx,2
    mov r8d,r13d
    call rect
    cmp ebp,[event_no]
    jae 7f
    mov edx,232
    sub edx,[r14+64]
    mov ecx,r15d
    call segment
    inc ebp
    add r14,64
    jmp 6b
7:  cmp dword ptr [outcome],0
    jne .Lsealed_trace
    txt 344,251,MINT,"S TEST THIS DROP   1-8"
    mov eax,[pick]
    small_label 491,251,GOLD,[ops+rax*4]
    jmp .Ltrace_note
.Lsealed_trace:
    txt 344,251,FOG,"FLIGHT SEALED. B REVIEWS YOUR TESTS."
.Ltrace_note:
    mov eax,[rbx+H_OP]
    cmp eax,GRAFT
    jb 8f
    cmp eax,CAL
    jae 8f
    sub eax,GRAFT
    xor edx,edx
    mov ecx,5
    div ecx
    small_label 344,273,GOLD,[names+rdx*4]
    txt 406,273,GOLD,"TRANSFERRED"
    jmp 9f
8:  txt 344,273,COOL,"READINGS AS SEEN IN FLIGHT. SCALE 0-100."
9:  txt 344,292,MINT,"< > SCRUB     0 START     UP/DOWN CHANNEL"
    panel 16,289,292,28
    txt 61,299,GOLD,"PLAYBACK    /    HABITAT PAUSED"
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret

entry_view:
    call live_port
    panel 323,37,307,278
    txt 339,55,MINT,"KESTREL   /   FLIGHT RECORDER"
    txt 339,85,WHITE,"NEW SEED",2
    txt 339,117,FOG,"ENTER UP TO 20 DECIMAL DIGITS."
    txt 339,132,FOG,"THE SAME SEED RECREATES THE SAME CRASH."
    bar 339,160,276,32,RAIL
    label 351,169,WHITE,"offset entry",2
    test dword ptr [frame],16
    jnz 1f
    bar eax,184,10,2,GOLD
1:  txt 339,211,GOLD,"ENTER STARTS A FRESH RUN."
    txt 339,229,FOG,"ESC CANCELS WITHOUT STARTING A FLIGHT."
    txt 339,265,MINT,"TRY 42 OR 18. WATCH THE FUNGUS."
    ret

# Hand-set lines, 47 characters wide, no external text resource.
.macro guide_line color,s
    txt 339,r12d,\color,"\s"
    add r12d,14
.endm
guide_view:
    push r12
    call live_port
    panel 325,36,308,281
    txt 339,48,COOL,"KESTREL    /    DEEP FLIGHT MANUAL"
    mov eax,[sheet]
    inc eax
    num 583,48,WHITE,eax
    txt 592,48,WHITE,"/4"
    bar 339,63,279,1,RAIL
    mov r12d,75
    cmp dword ptr [sheet],1
    je .Lmanual2
    cmp dword ptr [sheet],2
    je .Lmanual3
    cmp dword ptr [sheet],3
    je .Lmanual4
    guide_line GOLD,"17 JUL 1997   /   DISTRESS TAPE"
    guide_line WHITE,"WE HIT ICE. THE AIR SCRUBBER IS DEAD."
    guide_line WHITE,"THAT THING IN THE GLASS IS OUR LAST LUNG."
    guide_line MINT,""
    guide_line GOLD,"LIGHT ALL THREE HOLD LAMPS TO GET HOME."
    guide_line FOG,"THE TARGET MUST HOLD FOR THREE CHECKS"
    guide_line FOG,"IN A ROW. SCANS COUNT. A MISS RESETS IT."
    guide_line FOG,"THE LAMPS READ TRUE EVEN WHEN GAUGES LIE."
    guide_line MINT,""
    guide_line WHITE,"ARROWS OR 0-9/C SELECT. ENTER APPLIES."
    guide_line WHITE,"SPACE WAITS. EACH COSTS 1 ACTION AND"
    guide_line WHITE,"MOVES TIME 1 TICK. SCANS COST NO TIME."
    guide_line MINT,""
    guide_line MINT,"FIRST MOVE > SELECT CUT FUNGUS, THEN S."
    guide_line FOG,"TEST THE ADVICE BEFORE YOU TRUST IT."
    jmp .Lmanual_done
.Lmanual2:
    guide_line GOLD,"ASSAYS    /    THE CRACKED SLIDE"
    guide_line FOG,"S SPLITS A SAMPLE. PREDICT WHICH WELL"
    guide_line FOG,"WILL HAVE MORE AFTER SIX TICKS. ENTER"
    guide_line FOG,"LOCKS THE PIN AND SPENDS A SLIDE."
    guide_line WHITE,"A WAITS. B TREATS ONCE, THEN WAITS."
    guide_line WHITE,"THE SAME BIAS HITS BOTH WELLS. COMPARE"
    guide_line WHITE,"THE GAP. UP/DOWN SHOWS OTHER READINGS."
    guide_line MINT,"HEAR A THEN B. HIGHER NOTE, HIGHER VALUE."
    guide_line GOLD,"P PUBLISHES. EARN MORE FOR A CLEAR GAP"
    guide_line GOLD,"AND A GOOD CALL. B OPENS THE NOTEBOOK."
    guide_line FOG,"TESTS AND PAPERS EACH COST AN ACTION."
    guide_line FOG,"NEITHER MOVES TIME OR HOLD."
    guide_line GOLD,"T THEN S TESTS A DROP FROM AN EARLIER TICK."
    guide_line MINT,"G BRINGS ONE CHANNEL FROM A OR B TO THE"
    guide_line MINT,"LIVE TANK. ONE SHOT. HEAVY LEAK."
    jmp .Lmanual_done
.Lmanual3:
    guide_line GOLD,"FIELD NOTES    /    READ THE DELAY"
    guide_line WHITE,"BACTERIA CLEAN TOXIN. TOXIN KILLS THEM."
    guide_line WHITE,"THE CORAL THREADS MAY FEED THE FRONDS"
    guide_line WHITE,"OR POISON THEM FASTER THAN THEY GROW."
    guide_line WHITE,"TRY UV. BELOW 40 TOXIN ITS EFFECT CAN"
    guide_line WHITE,"SURGE IN EITHER DIRECTION. TRY FOOD TOO."
    guide_line MINT,""
    guide_line GOLD,"LEAK 20 DRIFT   30 CRITICAL   40 BREACH"
    guide_line FOG,"+/- SHOWS READING ERROR. SCAN TO NARROW"
    guide_line FOG,"IT THIS TICK. REPEATS STILL CHECK HOLD."
    guide_line FOG,"B THEN D BUYS ANTIDOTE. M MENDS SEALS."
    guide_line FOG,"A CALIBRATES. REPAIRS AFFECT FUTURE USE."
    guide_line MINT,""
    guide_line MINT,"T TRACE   N NEW SEED   Q QUIT   ESC BACK"
    guide_line MINT,"X DECK   Z CREW TAPE   R RETRY ON REPORT"
    jmp .Lmanual_done
.Lmanual4:
    guide_line GOLD,"AFTER A FLIGHT    /    WHAT CHANGED?"
    guide_line WHITE,"Y ON THE REPORT OPENS THE DEBRIEF."
    guide_line WHITE,"T JUMPS TO THE GOLD LINE IN THE TRACE."
    guide_line WHITE,"B REOPENS THE SLIDE IF YOU MADE ONE."
    guide_line FOG,"A LOSS STILL IDENTIFIES THE ECOLOGY."
    guide_line MINT,""
    guide_line GOLD,"X THEN J    /    FIELD JOURNAL"
    guide_line WHITE,"COMPARE THE GAPS YOU SAW AT STEP SIX."
    guide_line WHITE,"ENTER STARTS PRACTICE WITH FIELD NOTES."
    guide_line WHITE,"V TUNES TO SIGNALS UNDER THE ICE."
    guide_line MINT,""
    guide_line GOLD,"X THEN D    /    DAILY FLIGHT"
    guide_line WHITE,"ONE SEED PER UTC DAY. PICK ANY OF SEVEN."
    guide_line WHITE,"FOR A STAR, PUBLISH THE NAMED TREATMENT"
    guide_line WHITE,"AND SAVE THE TANK IN 20 ACTIONS OR FEWER."
.Lmanual_done:
    panel 15,288,292,29
    txt 38,299,GOLD,"KESTREL 09   /   V2.0   /   U  SOUND"
    pop r12
    ret

end_view:
    call live_port
    panel 325,36,308,281
    cmp dword ptr [outcome],1
    jne .Lfailed
    txt 339,50,LIME,"HABITAT SAVED",2
    cmp dword ptr [incident],0
    je 1f
    cmp dword ptr [incident],6
    jne 2f
    call locks
    cmp eax,3
    je 2f
    txt 339,79,WHITE,"THE SIXTH SHIP IS BURIED UNDER THE ICE."
    txt 339,93,FOG,"VOICE 3 IS STILL LOST IN THE STATIC."
    jmp .Lreport
2:
    call transcript
    push rax
    small_label 339,79,WHITE,[rax+20]
    pop rax
    small_label 339,93,FOG,[rax+24]
    jmp .Lreport
1:
    call locks
    cmp eax,3
    je .Lperfect
    cmp dword ptr [grafted],0
    jne .Lbridge
    txt 339,79,WHITE,"AIR RETURNS TO THE CABIN."
    txt 339,93,FOG,"THEN THE EMPTY SUIT BEGINS TO BREATHE."
    jmp .Lreport
.Lbridge:
    txt 339,79,WHITE,"THE GRAFT TAKES. TWO PULSES LOCK TOGETHER."
    txt 339,93,FOG,"THE GLASS FOGS UP ON THE OUTSIDE."
    jmp .Lreport
.Lperfect:
    txt 339,79,WHITE,"THREE FORECASTS. A PERFECT SIGNAL."
    txt 339,93,MINT,"THE PILOT IS ON THE LINE. PRESS V."
    jmp .Lreport
.Lfailed:
    cmp dword ptr [outcome],2
    je .Lpower
    txt 339,50,RED,"SEAL BREACHED",2
    txt 339,79,WHITE,"THE CABIN PRESSURE NEEDLE FALLS TO ZERO."
    txt 339,93,FOG,"MEND EARLY TO REDUCE FUTURE LEAKS."
    jmp .Lreport
.Lpower:
    txt 339,50,RED,"POWER LOST",2
    txt 339,79,WHITE,"THE LAST LAMP GOES OUT."
    cmp dword ptr [incident],0
    je 1f
    txt 339,93,FOG,"RETRY THE HANDOVER. Z OPENS THE CREW TAPE."
    jmp .Lreport
1:  txt 339,93,FOG,"TRY TESTING THE LAMP OR A DIFFERENT CUT."
.Lreport:
    bar 339,111,279,1,RAIL
    txt 339,124,COOL,"ECOLOGY"
    mov eax,[kind]
    small_label 423,124,WHITE,[strains+rax*4]
    txt 339,142,COOL,"TARGET"
    mov eax,[goal]
    small_label 423,142,WHITE,[goals+rax*4]
    txt 339,160,FOG,"HOLD"
    num 376,160,GOLD,[hold]
    txt 388,160,FOG,"/3     LEAK"
    num 465,160,GOLD,[dirt]
    txt 484,160,FOG,"/40   TESTS"
    num 567,160,MINT,[nslides]
    txt 339,184,COOL,"LAST READINGS"
    txt 339,201,FOG,"PLANT"
    num 380,201,LIME,[reading]
    txt 414,201,FOG,"BACTERIA"
    num 474,201,BLUE,[reading+4]
    txt 515,201,FOG,"TOXIN"
    num 559,201,RED,[reading+16]
    bar 339,220,279,1,RAIL
    txt 339,235,MINT,"B REVIEW SLIDES   T SCRUB DECISIONS"
    txt 339,251,FOG,"R RETRY           N NEW SEED     V DOWNLINK"
    txt 339,281,COOL,"STATE"
    mov rax,[chain]
    mov edi,offset tube
    call hex64
    mov byte ptr [rdi],0
    mov esi,offset tube
1:  cmp byte ptr [rsi],'a'
    jb 2f
    sub byte ptr [rsi],32
2:  inc esi
    cmp byte ptr [rsi],0
    jne 1b
    label 388,281,FOG,"offset tube"
    bar 336,295,283,16,RAIL
    txt 345,300,GOLD,"Y  DEBRIEF     /     WHAT CHANGED?"
    panel 15,288,292,29
    cmp dword ptr [daily_active],0
    jne daily_result
    cmp dword ptr [incident],0
    je 1f
    txt 26,299,MINT,"RESCUE   /"
    call transcript
    small_label 107,299,GOLD,[rax]
    ret
1:  txt 54,299,GOLD,"BLACK BOX    /    FLIGHT SEALED"
    ret

# Interpretations depend exclusively on the selected pair's visible readings.
# No recipe tests, scoring queries or absolute predictions from the live tank.
evidence_hint:
    mov ecx,[leaf]
    shl ecx,9
    add ecx,offset slides
    mov eax,[rcx+A_TAG]
    shr eax,3
    dec eax
    mov edx,[rcx+A_RIGHT+144]
    sub edx,[rcx+A_LEFT+144]
    mov esi,[rcx+A_RIGHT+160]
    sub esi,[rcx+A_LEFT+160]
    cmp eax,6
    je .Lcut_note
    cmp eax,1
    je .Luv_note
    cmp eax,3
    jne .Lplain
    cmp edx,2
    jl .Lplain
    txt 25,161,LIME,"FED PLANT AHEAD. CHECK NUTRIENT AS IT GROWS. UPTAKE LEVELS OFF AT 50."
    ret
.Luv_note:
    cmp esi,-2
    jle 1f
    cmp esi,2
    jl .Lplain
    txt 25,161,GOLD,"MORE TOXIN UNDER BRIGHT UV. WATCH FOR A SPIKE WHEN TOXIN DROPS BELOW 40."
    ret
1:  txt 25,161,LIME,"LESS TOXIN UNDER BRIGHT UV. TRY SWITCHING ON THE LAMP BEFORE DOSING."
    ret
.Lcut_note:
    cmp esi,-2
    jg 1f
    txt 25,161,GOLD,"LESS TOXIN AFTER THE CUT. DOES THE PLANT STILL NEED ANTIDOTE OR LIGHT?"
    ret
1:  cmp edx,-2
    jg .Lplain
    txt 25,161,GOLD,"THE CUT HURT THE PLANT. KEEP THE FUNGUS OR GRAFT IT BACK FROM A."
    ret
.Lplain:
    txt 25,161,FOG,"B-A COMPARES THE WELLS AT STEP 6. REOPEN AND USE UP/DOWN TO CHECK OTHER CHANNELS."
    ret
