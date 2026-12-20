# The field journal is an index of completed recordings. No persistent
# counter to drift, no credit for renamed duplicates, no early ecology leak.
.equ ENTRY_SIZE,256
.equ J_SCORE,8
.equ J_FIRST,32                 # 8 treatment records, 24 bytes apiece
.equ J_WEIGHT,8
.section .bss
.balign 8
known: .skip 4
unlocked: .skip 4
ecologies: .skip 5*ENTRY_SIZE
journal_end:
.section .rodata
field_notes:
    .long 1f,2f,3f,4f,5f
1:  .asciz "LOW TOXIN? UV CAN HELP OR HURT. TEST THE LAMP."
2:  .asciz "TEST A FEED. GIVE NEW LEAVES TIME TO APPEAR."
3:  .asciz "CHECK TOXIN AFTER A CUT. THREADS CAN POISON."
4:  .asciz "FRONDS NEED THREADS. KEEP A CONTROL TO GRAFT."
5:  .asciz "BACTERIA CLEAN TOXIN. WATCH THEM AFTER A DOSE."
.text
journal_clear:
    mov edi,offset known
    mov ecx,(journal_end-known)/8
    xor eax,eax
    rep stosq
    ret

# Choose a practice seed by fastest win, otherwise by tests attempted.
# Ties always favour the smaller seed, regardless of directory order.
journal_note:
    mov eax,[outcome]
    test eax,eax
    jz .Lnoted
    cmp eax,1
    jne 1f
    call daily_note
    mov eax,64
    sub eax,[used]
    jmp 2f
1:  mov eax,[nslides]
    inc eax
2:  mov edi,[kind]
    shl edi,8
    add edi,offset ecologies
    cmp dword ptr [rdi+J_SCORE],0
    jne 3f
    inc dword ptr [known]
    mov ecx,[known]
    inc ecx
    shr ecx,1
    mov [unlocked],ecx
3:  mov rdx,[seed]
    cmp eax,[rdi+J_SCORE]
    jb 5f
    ja 4f
    cmp rdx,[rdi]
    jae 5f
4:  mov [rdi],rdx
    mov [rdi+J_SCORE],eax
5:  mov esi,offset slides
    mov ecx,[nslides]
    test ecx,ecx
    jz .Lnoted

# Each row is a single real pair, including the same sensor errors as the
# notebook. Pick the largest combined absolute step-six gaps; never mix
# values from two slides. Weight starts at 1 so a flat result is visible.
.Lnote_pair:
    mov eax,[rsi+A_TAG]
    shr eax,3
    imul eax,eax,24
    lea r8,[rdi+rax+J_FIRST-48]
    mov r9d,1
    .irp column,0,4,16
        mov eax,[rsi+A_RIGHT+144+\column]
        sub eax,[rsi+A_LEFT+144+\column]
        mov edx,eax
        neg edx
        cmovns eax,edx
        add r9d,eax
    .endr
    cmp r9d,[r8+J_WEIGHT]
    jb 2f
    ja 1f
    mov rax,[seed]
    cmp rax,[r8]
    ja 2f
    jb 1f
    # Equal scores for the same seed can be from different sample ticks.
    # Break that final tie by the three gaps in display order.
    .irp column,0,4,16
        mov eax,[rsi+A_RIGHT+144+\column]
        sub eax,[rsi+A_LEFT+144+\column]
        .if \column == 16
            cmp eax,[r8+20]
        .else
            cmp eax,[r8+12+\column]
        .endif
        jg 1f
        jl 2f
    .endr
1:  mov rax,[seed]
    mov [r8],rax
    mov [r8+J_WEIGHT],r9d
    .irp column,0,4,16
        mov eax,[rsi+A_RIGHT+144+\column]
        sub eax,[rsi+A_LEFT+144+\column]
        .if \column == 16
            mov [r8+20],eax
        .else
            mov [r8+12+\column],eax
        .endif
    .endr
2:  add esi,512
    dec ecx
    jnz .Lnote_pair
.Lnoted:
    ret

open_journal:
    xor eax,eax
1:  mov edx,eax
    shl edx,8
    cmp dword ptr ecologies[rdx+J_SCORE],0
    jne journal_select
    inc eax
    cmp eax,5
    jb 1b
    xor eax,eax
journal_select:
    mov [menu_row],eax
    mov dword ptr [page],JOURNAL
    jmp handled
journal_key:
    cmp edi,'v'
    je open_echo
    cmp edi,13
    jne 1f
    mov eax,[menu_row]
    shl eax,8
    cmp dword ptr ecologies[rax+J_SCORE],0
    je .Lunknown
    mov rdi,ecologies[rax]
    call ui_new
    mov dword ptr [lesson],3
    jmp handled
.Lunknown:
    mov eax,17
    jmp alert
1:  lea eax,[rdi-'1']
    cmp eax,4
    jbe journal_select
    cmp edi,'j'
    jne 2f
    mov edi,131
2:  cmp edi,'k'
    jne 3f
    mov edi,130
3:  mov ecx,5
    call menu_cycle
    jmp handled
journal_click:
    cmp esi,211
    jae handled
    lea eax,[rdx-69]
    xor edx,edx
    mov ecx,39
    div ecx
    cmp eax,5
    jb journal_select
    cmp eax,5
    je open_echo
    jmp handled

journal_view:
    push rbx
    push rbp
    push r12
    push r13
    push r14
    panel 9,36,201,280
    panel 215,36,415,280
    txt 22,51,MINT,"FIELD INDEX"
    num 167,51,WHITE,[known]
    txt 179,51,FOG,"/5"
    xor ebx,ebx
    mov r12d,69
    mov ebp,offset ecologies
.Lprofile:
    mov r13d,FOG
    cmp ebx,[menu_row]
    jne 1f
    bar 16,r12d,187,36,RAIL
    bar 16,r12d,3,36,GOLD
    mov r13d,GOLD
1:  add r12d,7
    lea eax,[rbx+1]
    num 26,r12d,r13d,eax
    cmp dword ptr [rbp+J_SCORE],0
    je 2f
    small_label 44,r12d,r13d,[strains+rbx*4]
    add r12d,13
    mov eax,64
    sub eax,[rbp+J_SCORE]
    cmp eax,30
    ja 3f
    num 44,r12d,LIME,eax
    txt 62,r12d,LIME,"ACTIONS   /   BEST SAVE"
    jmp 4f
3:  txt 44,r12d,COOL,"OBSERVED   /   NO WIN"
    jmp 4f
2:  txt 44,r12d,STEEL,"UNKNOWN"
    add r12d,13
4:  add r12d,19
    add ebp,ENTRY_SIZE
    inc ebx
    cmp ebx,5
    jb .Lprofile
    bar 18,269,182,36,RAIL
    txt 28,277,GOLD,"V   UNDER THE ICE"
    txt 52,291,FOG,"SIGNALS"
    num 110,291,MINT,[unlocked]
    txt 117,291,FOG,"/3"
    mov ebx,[menu_row]
    mov ebp,ebx
    shl ebp,8
    add ebp,offset ecologies
    cmp dword ptr [rbp+J_SCORE],0
    jne .Lobserved
    txt 235,62,WHITE,"UNIDENTIFIED",2
    txt 236,100,FOG,"THE LAB NAMES AN ECOLOGY AT THE END OF A FLIGHT."
    txt 236,118,MINT,"LOSSES COUNT. EVEN A BROKEN SEAL LEAVES A RECORD."
    txt 236,169,GOLD,"FIELDWORK"
    txt 236,191,WHITE,"TEST A TREATMENT ON GLASS. COMPARE THE WELLS."
    txt 236,209,WHITE,"AFTER THE FLIGHT, LOOK HERE FOR THE GAP AT STEP SIX."
    txt 236,227,WHITE,"A DIFFERENT CULTURE CAN REVERSE THE RESULT."
    txt 236,279,COOL,"TRY THE SAME CUT ON FLIGHTS 42 AND 18."
    jmp .Ljournal_done
.Lobserved:
    small_label 230,50,WHITE,[strains+rbx*4],2
    small_label 231,76,MINT,field_notes[rbx*4]
    bar 228,94,387,1,RAIL
    txt 231,105,COOL,"TREATMENT       PLANT  BACT   TOXIN   FLIGHT"
    mov r12d,123
    add ebp,J_FIRST
    mov ebx,1
.Ltreatment:
    small_label 231,r12d,FOG,[ops+rbx*4]
    cmp dword ptr [rbp+J_WEIGHT],0
    je 4f
    xor r13d,r13d
    mov r14d,327
1:  mov eax,[rbp+r13*4+12]
    mov edx,COOL
    test eax,eax
    jz 3f
    mov edx,MINT
    jns 3f
    mov edx,RED
3:  mov edi,r14d
    mov esi,r12d
    call signed_digits
    add r14d,42
    inc r13d
    cmp r13d,3
    jb 1b
    mov rax,[rbp]
    mov edi,459
    mov esi,r12d
    mov edx,WHITE
    mov r8d,1
    call digits
    jmp 5f
4:  txt 327,r12d,STEEL,"--     --     --"
5:  add ebp,24
    add r12d,16
    inc ebx
    cmp ebx,8
    jbe .Ltreatment
    bar 228,253,387,1,RAIL
    txt 231,264,COOL,"STEP SIX   B MINUS A   /   LARGEST COMBINED GAP PER TEST"
    txt 231,287,GOLD,"ENTER   PRACTISE FROM IMPACT"
    mov rax,[rbp-J_FIRST-8*24]
    mov edi,443
    mov esi,287
    mov edx,WHITE
    mov r8d,1
    call digits
.Ljournal_done:
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret
