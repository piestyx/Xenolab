# Every distress call is an actual flight prefix. Store operations, never a
# second representation of the habitat. The crew's notebook and old drops
# are reproduced by the same rules as the player's next move.
.section .rodata
cases: .long beacon1,beacon2,beacon3,beacon4,beacon5,beacon6
# Seed, operations, terminator. The scripts in tests/rescues.py document
# each incident and verify these short encodings against the command parser.
beacon1: .short 214, 57,80,115,5,5,-1
beacon2: .short 18,  6,313,80,115,-1
beacon3: .short 79,  17,80,51,81,115,115,1,5,113,10,-1
beacon4: .short 42,  72,80,8,3,56,81,6,85,8,3,17,82,5,-1
beacon5: .short 6,   16,80,57,81,113,115,7,1,5,-1
beacon6: .short 80,  17,80,56,81,113,114,115,7,5,2,0,3,0,9,10,-1

# Pointers to the call sign, two lines of distress tape, two optional clues,
# and the return transmission. Keep each call inside the console's 46 columns.
.macro callout name,a,b,c,d,e,f
    .long 1f,2f,3f,4f,5f,6f,7f
    .pushsection .rodata.str1.1,"aMS",@progbits,1
1:  .asciz "\name"
2:  .asciz "\a"
3:  .asciz "\b"
4:  .asciz "\c"
5:  .asciz "\d"
6:  .asciz "\e"
7:  .asciz "\f"
    .popsection
.endm
transcripts:
callout "FALSE DAWN","THE LAST DOSE IS IN. TOXIN READS 16.","WHY IS ONE OF THE HOLD LAMPS LIT?","THE LAMPS READ TRUE. A SCAN COUNTS","AS A CHECK WITHOUT ADVANCING TIME.","I CAN BREATHE. FIVE LIGHTS ON THE ICE.","EACH IS SENDING OUR DISTRESS CODE."
callout "SECOND CHANCE","WE CUT THE THREADS. THE FRONDS FELL.","I KEPT ONE DROP FROM BEFORE THE CUT.","REOPEN THE FIRST PAIR IN THE NOTEBOOK.","TRY GRAFTING FUNGUS FROM THE CONTROL.","THE ROOTS HAVE STARTED TO KNIT.","THEY ARE TRACING A MAP OF THE ICE."
callout "BORROWED LIGHT","WE LEFT THE SUN ON FOR THE FRONDS.","THE CHEMIST WANTS IT OFF. CHECK SLIDE 1.","COMPARE TOXIN. CHANGE THE LAMP BEFORE","THE TWO DOSES. DO NOT PAUSE BETWEEN THEM.","LIGHTS OUT. I CAN SEE THE OTHER SHIPS.","EACH ONE IS A LITTLE FURTHER DOWN."
callout "HAIRLINE FRACTURE","THE GRAFT TOOK. THE SEAL DID NOT.","SIX CREDITS LEFT. ONE MORE LEAK ENDS IT.","MEND ONCE. KEEP FOUR CREDITS FOR DOSES.","CHECK WHAT THE CUT DID TO TOXIN.","SEAL HOLDING. THERE IS A KNOCK BELOW.","IT REPEATS EXACTLY WHEN I KNOCK BACK."
callout "THE LAST SLIDE","TWO BAD CALLS. ONE SLIDE LEFT.","THE LAMP IS AT FULL. WHY NO NEW LEAVES?","TEST A FEED. PIN THE PLANT FOR CREDIT.","TRY TWO DOSES AND MORE THAN ONE FEED.","NEW LEAVES. A NUMBER ON EACH ONE.","SIX. FIVE. FOUR. THREE. TWO."
callout "NOBODY HOME","SCRUBBERS DEAD. TWO VOICES ON THE RADIO.","SAVE BOTH COLONIES. CAN YOU FIND VOICE 3?","TEST ANTIDOTE ON TICK ZERO. PIN BACTERIA.","RESTORE THEM FROM B. WATCH THE UV LAMP.","I FOUND THE SIXTH SHIP UNDER OUR FEET.","THE PERSON WAVING FROM IT IS YOU."
.purgem callout

# XLAB01M1 through XLAB01M6 bind the retry point to a specific prefix.
# Reject a relabelled file unless the seed and every inherited op agree.
# ebp = file size, rbx = declared record count.
.text
validate_case:
    mov rax,[replay_buf]
    mov ecx,eax
    cmp ecx,[magic]
    jne .Lcase_bad
    shr rax,32
    mov ecx,eax
    and ecx,0xffffff
    cmp ecx,0x4d3130             # 01M
    jne .Lcase_bad
    shr eax,24
    sub eax,'1'
    cmp eax,5
    ja .Lcase_bad
    mov esi,cases[rax*4]
    inc eax
    mov [detected_case],eax
    movzx eax,word ptr [rsi]
    cmp rax,[replay_buf+8]
    jne .Lcase_bad
    mov ecx,32
    mov edx,ebx
1:  add esi,2
    movzx eax,word ptr [rsi]
    cmp ax,-1
    je 2f
    dec edx
    js .Lcase_bad
    add ecx,16
    cmp ecx,ebp
    ja .Lcase_bad
    cmp eax,replay_buf[rcx-16]
    je 1b
.Lcase_bad:
    mov eax,1
    ret
2:  xor eax,eax
    ret

# edi = call number, one based. Assemble a normal continuation in memory.
case_build:
    push rbx
    mov [incident],edi
    lea eax,[rdi+'0']
    mov ebx,cases[rdi*4-4]
    mov rcx,[magic]
    mov [replay_buf],rcx
    mov byte ptr [replay_buf+6],'M'
    mov [replay_buf+7],al
    movzx edi,word ptr [rbx]
    mov [replay_buf+8],rdi
    call new_game
    mov rax,[chain]
    mov [replay_buf+16],rax
1:  add ebx,2
    movzx edi,word ptr [rbx]
    cmp di,-1
    je 2f
    call apply
    test eax,eax
    jnz exit_bad
    mov eax,[event_no]
    mov edx,[last_op]
    mov ecx,eax
    shl ecx,4
    mov replay_buf[rcx+16],edx
    mov replay_buf[rcx+20],eax
    mov rax,[chain]
    mov replay_buf[rcx+24],rax
    jmp 1b
2:  mov eax,[event_no]
    mov [replay_buf+24],rax
    mov dword ptr [age],12
    pop rbx
    ret

case_launch:
    push rdi
    call clear_ui
    pop rdi
    call case_build
    jmp begin_flight

# Argument shared by the window, frame dump and cadence driver.
start_selection:
    cmp byte ptr [rdi],'d'
    jne 2f
    cmp dword ptr [rdi],0x6c696164  # dail
    jne syntax
    cmp word ptr [rdi+4],'y'
    jne syntax
    call daily_calendar
    mov edi,[days]
    jmp ui_new
2:
    cmp byte ptr [rdi],'m'
    jne 1f
    movzx eax,byte ptr [rdi+1]
    sub eax,'1'
    cmp eax,5
    ja syntax
    cmp byte ptr [rdi+2],0
    jne syntax
    lea edi,[rax+1]
    jmp case_launch
1:  call parse_u64
    jc seed_err
    mov rdi,rax
    jmp ui_new
