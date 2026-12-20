# Post-flight recorder. Read only what the pilot could see in the trace
# and notebook. Choose both links when opening the page so navigation
# works even with no frames between keys.
.section .rodata
.macro d_note id,title,line
.Ldb_\id: .asciz "\title", "\line"
.endm
d_note limit,  "BY A BREATH",       "THE THIRD LAMP LOCKED AS THE SEAL GAVE WAY. THE HOLD COUNTS FIRST."
d_note still,  "TIME STOOD STILL", "A SCAN LIT THE LAST LAMP. THE READINGS CAN SHIFT EVEN AS THE CULTURE STANDS STILL."
d_note graft,  "SECOND PULSE",     "THE GRAFT REPLACED ONE CHANNEL. FOLLOW THE OTHERS IN THE TRACE AFTER THE TRANSFER."
d_note first,  "FIRST LIGHT",      "THE FIRST LAMP OF THE WINNING RUN. TRUST THE LAMPS WHEN A NOISY READING SAYS OTHERWISE."
d_note breach, "THE SEAL GAVE WAY","LEAK REACHED 40 OR MORE. MEND EARLY TO REDUCE THE LEAK FROM FUTURE PROCEDURES."
d_note short,  "ONE CHECK SHORT",  "POWER FAILED WITH TWO LAMPS LIT. LOOK FOR AN EARLIER ACTION YOU COULD SAVE FOR A SCAN."
d_note late,   "A LATE SIGNAL",    "ONE LAMP AT POWER LOSS. ALLOW TWO MORE ACTIONS FOR CHECKS ON THE NEXT ATTEMPT."
d_note lost,   "LIGHTS OUT",       "THIS MOVE BROKE THE HOLD. A SCAN WOULD HAVE CHECKED THE SAME TANK WITHOUT ADVANCING TIME."
d_note static, "FROZEN IN TIME",   "THE LAB SPENT ALL ITS POWER AT TICK ZERO. REPEATING A SCAN CANNOT CHANGE THE TANK."
d_note cut,    "THE MISSING THREAD","TRY A SLIDE BEFORE CUTTING. CHECK WHAT HAPPENS TO BOTH PLANT AND TOXIN AFTER SIX TICKS."
d_note blind,  "NO CONTROL",       "TRY A SLIDE FIRST. BOTH WELLS SHARE THE SAME SENSOR ERROR. LOOK FOR A GAP AT STEP SIX."
d_note send,   "UNSENT RESULTS",   "A SLIDE WENT UNPUBLISHED. EVEN A WRONG FORECAST EARNS TWO CREDITS IF THE GAP IS AT LEAST 2."
d_note retry,  "NO FIRST LIGHT",   "NO CHECK LIT A LAMP. REOPEN THE PAIR BELOW AND COMPARE ANOTHER CHANNEL BEFORE YOU RETRY."
.purgem d_note

# Trace offsets and inks for the before/after table. Plot the first three.
.macro d_row field,ink,name
    .long \field,\ink,1f
    .pushsection .rodata.str1.1,"aMS",@progbits,1
1:  .asciz "\name"
    .popsection
.endm
.Ldb_rows:
    d_row 0,LIME,"PLANT"
    d_row 1,BLUE,"BACTERIA"
    d_row 4,0xf286bd,"TOXIN"
    d_row 2,0xff946d,"FUNGUS"
    d_row 3,0xfad075,"NUTRIENT"
    d_row 5,0xb8acff,"UV LAMP"
    d_row H_DIRT/4,GOLD,"LEAK"
    d_row H_HOLD/4,MINT,"HOLD"
.purgem d_row

.text
debrief_click:
    cmp edx,266
    jb 1f
    mov edi,'b'
    jmp debrief_key
1:  sub edx,60
    cmp edx,134
    ja handled
    sub esi,50
    cmp esi,336
    ja handled
    imul esi,[event_no]
    lea eax,[rsi+168]
    xor edx,edx
    mov ecx,336
    div ecx
    mov [cursor],eax
    mov dword ptr [metric],0
    mov dword ptr [page],TRACE
    jmp handled

open_debrief:
    push rbp
    push r13
    mov r13d,[event_no]
    shl r13d,6
    add r13d,offset history
    # r13 = event of interest, rbp = observation. Only sealed flights
    # enter here, so there is always at least one event after impact.
    cmp dword ptr [outcome],1
    jne .Ldb_loss
    mov ebp,offset .Ldb_limit
    cmp dword ptr [dirt],40
    jae .Ldb_focus
    mov ebp,offset .Ldb_still
    mov eax,[last_op]
    sub eax,9
    cmp eax,1
    jbe .Ldb_focus
    mov eax,[grafted]
    test eax,eax
    jz 2f
    mov ebp,offset .Ldb_graft
1:  cmp [r13+H_OP],eax
    je .Ldb_focus
    sub r13d,64
    jmp 1b
2:  mov ebp,offset .Ldb_first
3:  cmp dword ptr [r13-64+H_HOLD],0
    je .Ldb_focus
    sub r13d,64
    jmp 3b

.Ldb_loss:
    mov ebp,offset .Ldb_breach
    cmp dword ptr [outcome],3
    je .Ldb_focus
    mov ebp,offset .Ldb_short
    cmp dword ptr [hold],2
    je .Ldb_focus
    mov ebp,offset .Ldb_late
    cmp dword ptr [hold],1
    je .Ldb_focus
    # Walk back from zero hold. The first lit row found is immediately
    # before the last reset, even if papers or purchases intervened.
    mov ebp,offset .Ldb_lost
    mov eax,r13d
    xor edx,edx
1:  cmp dword ptr [rax-64+H_HOLD],0
    jne 2f
    cmp dword ptr [rax+H_OP],6
    cmove edx,eax
    sub eax,64
    cmp eax,offset history
    ja 1b
    mov ebp,offset .Ldb_static
    cmp dword ptr [tick],0
    je .Ldb_focus
    cmp dword ptr [nslides],0
    jne 3f
    mov ebp,offset .Ldb_blind
    test edx,edx
    jz .Ldb_focus
    mov ebp,offset .Ldb_cut
    mov eax,edx
2:  mov r13d,eax
    jmp .Ldb_focus
3:  mov ebp,offset .Ldb_send
    mov ecx,[nslides]
4:  dec ecx
    imul eax,ecx,512
    cmp dword ptr slides[rax+A_PUB],0
    je .Ldb_focus
    test ecx,ecx
    jne 4b
    mov ebp,offset .Ldb_retry

.Ldb_focus:
    mov [db_row],r13d
    mov [db_why],ebp
    pop r13
    pop rbp
    mov ecx,[nslides]
    test ecx,ecx
    jz .Ldb_ready
1:  xor edx,edx
2:  dec ecx
    imul eax,ecx,512
    add eax,offset slides
    mov esi,[rax+A_DIFF]
    mov edi,esi
    neg esi
    cmovs esi,edi
    cmp esi,edx
    jb 3f
    mov edx,esi
    mov [db_pair],ecx
3:  test ecx,ecx
    jne 2b
.Ldb_ready:
    mov dword ptr [page],DEBRIEF
    jmp handled

debrief_view:
    push rbp
    push rbx
    push r12
    push r13
    push r14
    push r15
    mov r13d,[db_row]
    mov ebp,[db_why]
    mov r12d,r13d
    sub r12d,offset history
    shr r12d,6
    panel 9,35,393,168
    panel 405,35,226,168
    panel 9,206,622,111
    txt 23,47,COOL,"EVENTS  0 -"
    num 99,47,WHITE,[event_no]
    txt 195,47,LIME,"PLANT"
    txt 255,47,BLUE,"BACTERIA"
    small_label 340,47,0xf286bd,[names+4*4]
    bar 47,61,344,111,BLACK
    mov esi,66
1:  bar 50,esi,337,1,RAIL
    add esi,25
    cmp esi,167
    jb 1b
    mov edi,50
2:  bar edi,66,1,101,RAIL
    add edi,42
    cmp edi,387
    jb 2b
    txt 23,63,COOL,"100"
    txt 29,113,COOL,"50"
    txt 35,163,COOL,"0"
    txt 19,182,MINT,"HOLD"
    # Horizontal position depends on event count, not elapsed ticks.
    xor ebx,ebx
    mov r14d,50
.Ldb_sample:
    push rcx
    mov r15d,ebx
    shl r15d,6
    add r15d,offset history
    cmp ebx,r12d
    jne 1f
    bar r14d,61,1,134,GOLD
1:  lea edi,[r14-3]
    bar edi,191,7,2,RAIL
    mov eax,[r15+H_HOLD]
2:  test eax,eax
    jz 3f
    mov r9d,eax
    imul esi,eax,-5
    add esi,196
    bar edi,esi,7,3,MINT
    lea eax,[r9-1]
    jmp 2b
3:  pop rcx
    test ebx,ebx
    jz .Ldb_next
    mov edi,r14d
    sub edi,ecx
    mov r10d,offset .Ldb_rows
.Ldb_line:
    mov eax,[r10]
    mov esi,166
    sub esi,[r15+rax*4-64]
    mov edx,166
    sub edx,[r15+rax*4]
    mov r8d,[r10+4]
    push r10
    push rdx
    push rcx
    call segment
    pop rcx
    pop rsi
    dec esi
    lea edi,[r14-1]
    push rcx
    bar edi,esi,3,3,r8d
    pop rcx
    pop r10
    mov edi,r14d
    sub edi,ecx
    add r10d,12
    cmp r10d,offset .Ldb_rows+36
    jb .Ldb_line
.Ldb_next:
    cmp ebx,[event_no]
    jae .Ldb_table
    inc ebx
    imul eax,ebx,336
    xor edx,edx
    div dword ptr [event_no]
    mov edi,r14d
    lea r14d,[rax+50]
    mov ecx,r14d
    sub ecx,edi
    jmp .Ldb_sample

.Ldb_table:
    txt 419,47,GOLD,"EVENT"
    num 459,47,GOLD,r12d
    mov eax,[r13+H_OP]
    call op_label
    small_label 499,47,WHITE,[ops+rax*4]
    bar 418,61,198,1,RAIL
    txt 418,69,COOL,"READING        BEFORE     AFTER"
    mov ebx,offset .Ldb_rows
    mov r12d,86
1:  mov r14d,[rbx]
    mov r15d,[rbx+4]
    small_label 418,r12d,r15d,[rbx+8]
    num 517,r12d,FOG,[r13+r14*4-64]
    num 581,r12d,r15d,[r13+r14*4]
    add ebx,12
    add r12d,15
    cmp ebx,offset .Ldb_rows+96
    jb 1b

    mov edx,GOLD
    cmp dword ptr [outcome],1
    jne 1f
    mov edx,LIME
1:  label 24,222,edx,rbp,2
    mov eax,[goal]
    small_label 432,225,WHITE,[goals+rax*4]
2:  inc ebp
    cmp byte ptr [rbp-1],0
    jne 2b
    label 24,247,WHITE,rbp
    bar 24,265,590,1,RAIL

    # Pull the largest measured gap on a pinned channel. Never show the
    # hidden endpoint values from the graft stocks.
    mov ecx,[nslides]
    test ecx,ecx
    jnz 1f
    txt 24,287,FOG,"NO SLIDES ON FILE. PRESS T TO REVIEW THE FLIGHT ONE DECISION AT A TIME."
    jmp .Ldb_done
1:  mov r12d,[db_pair]
    imul ebx,r12d,512
    add ebx,offset slides
    inc r12d
    txt 24,286,COOL,"SLIDE"
    num 66,286,GOLD,r12d
    mov eax,[rbx+A_TAG]
    shr eax,3
    dec eax
    small_label 94,286,WHITE,[ops+rax*4]
    mov eax,[rbx+A_TAG]
    shr eax,1
    and eax,3
    cmp eax,2
    jne 4f
    mov eax,4
4:  mov r13d,eax
    mov edx,colors[rax*4]
    small_label 221,286,edx,[names+rax*4]
    txt 306,286,MINT,"A"
    num 323,286,WHITE,[rbx+r13*4+A_LEFT+144]
    txt 374,286,GOLD,"B"
    num 391,286,WHITE,[rbx+r13*4+A_RIGHT+144]
    txt 461,286,COOL,"B-A"
    delta 490,286,WHITE,[rbx+A_DIFF]
    txt 535,286,MINT,"[B] VIEW"
.Ldb_done:
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbx
    pop rbp
    ret
