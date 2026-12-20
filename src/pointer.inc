# Reuse keyboard routing for every game operation. Small auxiliary keys
# share one geometry table for both painting and hit testing. A blank
# caption links an existing on-screen label or control to its shortcut.
.section .rodata
.macro tab view,key,x,y,w,h,caption=""
    .if (\w>255)||(\h>255)
        .error "pointer hit area too large"
    .endif
    .short \x,\y
    .byte \w,\h,\view,\key,.Lend\@-.Ltext\@-1
.Ltext\@: .asciz "\caption"
.Lend\@:
.endm
pointer_tabs:
    tab LAB,'z',120,262,80,22,"Z CREW TAPE"
    tab LAB,'n',8,262,58,22,"N SEED"
    tab LAB,'v',257,262,58,22,"V RADIO"

    tab PIN,130,339,136,136,17
    tab PIN,131,339,153,136,18
    tab PIN,129,475,136,143,35
    .irp n,1,2,3,4,5,6,7,8
        tab PIN,'0'+\n,125+22*(\n-1),292,20,21,"\n"
        tab TRACE,'0'+\n,125+22*(\n-1),292,20,21,"\n"
    .endr

    tab TWIN,128,266,33,20,19,"<"
    tab TWIN,129,354,33,20,19,">"
    tab TWIN,130,15,300,19,17,"UP"
    tab TWIN,131,36,300,19,17,"DN"
    tab TWIN,131,55,300,48,17
    tab TWIN,130,45,268,103,28
    tab TWIN,131,347,268,103,28

    tab BOOK,27,285,40,87,21,"ESC RETURN"
    tab BOOK,'v',445,289,93,20,"V DOWNLINK"
    tab BOOK,'d',20,232,114,17
    tab BOOK,'m',20,250,114,17
    tab BOOK,'a',20,268,114,17

    tab TRACE,130,575,96,21,24,"^"
    tab TRACE,131,598,96,21,24,"V"
    tab TRACE,'s',340,242,97,24
    .irp n,0,1,2,3,4,5,6,7,8,9
        tab ENTRY,'0'+\n,339+28*\n,278,25,25,"\n"
    .endr
    tab ENDING,'v',531,244,86,21,"V DOWNLINK"
    tab ENDING,'b',336,225,104,19
    tab ENDING,'t',441,225,122,19
    tab ENDING,'r',336,245,104,19
    tab ENDING,'n',441,245,88,19
    tab ENDING,'y',336,295,151,16
    tab ENDING,'y',487,295,132,16
pointer_end:
.purgem tab
.text

# Advance RBX to the next visible tab. Return carry set for a match.
.Ltab_next:
    movzx eax,byte ptr [rbx+8]
    lea rbx,[rbx+rax+10]
.Ltab_seek:
    cmp ebx,offset pointer_end
    jae .Ltab_end
    mov al,[rbx+6]
    cmp al,[page]
    jne .Ltab_next
    cmp byte ptr [rbx+7],'z'
    jne 1f
    cmp dword ptr [incident],0
    je .Ltab_next
1:  cmp al,TRACE
    jne .Ltab_ok
    cmp dword ptr [outcome],0
    je .Ltab_ok
    cmp byte ptr [rbx+7],128       # Only channel arrows when sealed
    jb .Ltab_next
.Ltab_ok:
    stc
.Ltab_end:
    ret

pointer_draw:
    cmp dword ptr [page],RADIO
    ja .Lpointer_done
    cmp dword ptr [page],PIN
    je .Lclear_keys
    cmp dword ptr [page],TRACE
    jne .Lpaint_tabs
    cmp dword ptr [outcome],0
    jne .Lpaint_tabs
    bar 23,295,277,16,WELL
    txt 32,299,GOLD,"TEST TREATMENT"
    jmp .Lpaint_tabs
.Lclear_keys:
    bar 126,297,166,14,WELL
.Lpaint_tabs:
    push rbx
    push rbp
    mov ebx,offset pointer_tabs
    call .Ltab_seek
    jnc .Lpaint_end
.Lpaint_one:
    cmp byte ptr [rbx+8],0
    je .Lpaint_next
    movzx edi,word ptr [rbx]
    movzx esi,word ptr [rbx+2]
    movzx edx,byte ptr [rbx+4]
    movzx ecx,byte ptr [rbx+5]
    mov r8d,INK
    call rect
    dec ecx
    dec edx
    mov r8d,0x8b97a8
    call rect
    call shrink
    mov r8d,0x242b3a
    call rect
    sub ecx,2
    mov r8d,0x394458
    mov ebp,GOLD
    cmp byte ptr [rbx+6],ENTRY
    je .Lcap
    movzx eax,byte ptr [rbx+7]
    sub eax,'0'
    cmp eax,[pick]
    jne .Lcap
    mov r8d,GOLD
    mov ebp,INK
.Lcap:
    call rect
    movzx eax,byte ptr [rbx+8]
    imul eax,eax,6
    sub edx,eax
    add edx,2
    sar edx,1
    add edi,edx
    sub ecx,5
    sar ecx,1
    add esi,ecx
    mov edx,ebp
    lea rcx,[rbx+9]
    mov r8d,1
    call lettering
.Lpaint_next:
    call .Ltab_next
    jc .Lpaint_one
.Lpaint_end:
    pop rbp
    pop rbx
.Lpointer_done:
    ret

click:
    cmp edx,323
    jb .Lcheck_tabs
    lea eax,[rsi-5]
    xor edx,edx
    mov ecx,126
    div ecx
    cmp eax,4
    ja handled
    call key_row
    imul ecx,ecx,5
    add eax,ecx
    movzx edi,byte ptr hotkeys[rax]
    # Menu arrows have separate keys. Other UP DN caps carry both
    # directions, so split the hit area between the printed legends.
    cmp dword ptr [page],RADIO
    ja ui_key
    cmp edx,37
    jb 1f
    cmp edi,130
    jne 2f
    inc edi
    jmp ui_key
1:  cmp edi,131
    jne 2f
    dec edi
2:  jmp ui_key
.Lcheck_tabs:
    mov ecx,[page]
    cmp ecx,RADIO
    ja handled
    push rbx
    mov ebx,offset pointer_tabs
    call .Ltab_seek
    jnc .Lno_tab
.Ltab_hit:
    movzx eax,word ptr [rbx]
    mov edi,esi
    sub edi,eax
    movzx eax,byte ptr [rbx+4]
    cmp edi,eax
    jae .Lmiss
    movzx eax,word ptr [rbx+2]
    mov edi,edx
    sub edi,eax
    movzx eax,byte ptr [rbx+5]
    cmp edi,eax
    jae .Lmiss
    movzx edi,byte ptr [rbx+7]
    pop rbx
    jmp ui_key
.Lmiss:
    call .Ltab_next
    jc .Ltab_hit
.Lno_tab:
    pop rbx
    cmp ecx,LAB
    je .Lpick_click
    cmp ecx,BOOK
    je .Lbook_click
    cmp ecx,TWIN
    je .Lpair_click
    cmp ecx,TRACE
    je .Ltrace_click
    cmp ecx,SPLICE
    jne handled
    # Each graft cell selects a well and channel. Only INJECT commits.
    sub edx,148
    cmp edx,80
    jae handled
    sub esi,336
    cmp esi,270
    jae handled
    shr edx,4
    mov [metric],edx
    cmp esi,130
    jb handled
    cmp esi,199
    setae byte ptr [source]
    jmp handled
.Lbook_click:
    sub esi,20
    cmp esi,597
    jae handled
    lea eax,[rdx-83]
    xor edx,edx
    mov ecx,21
    div ecx
    cmp eax,[nslides]
    jae handled
    mov [leaf],eax
    jmp handled
.Lpair_click:
    cmp edx,299
    jb 1f
    cmp dword ptr [clock],84
    jae handled
    lea eax,[rsi-437]
    mov edi,' '
    cmp eax,124
    jb ui_key
    lea eax,[rsi-242]
    mov edi,'r'
    cmp eax,64
    jb ui_key
    sub esi,153
    cmp esi,66
    ja handled
    xor edi,edi
    cmp esi,19
    setae dil
    add edi,128
    jmp ui_key
1:  sub edx,268
    cmp edx,28
    jae handled
    cmp esi,347
    jb 2f
    sub esi,302
2:  sub esi,148
    cmp esi,140
    jae handled
    lea eax,[rsi+5]
    xor edx,edx
    mov ecx,21
    div ecx
    imul eax,eax,14
    mov [clock],eax
    mov dword ptr [paused],1
    jmp handled
.Ltrace_click:
    sub edx,128
    cmp edx,111
    jae handled
    sub esi,349
    cmp esi,264
    jae handled
    mov ecx,[event_no]
    test ecx,ecx
    jz handled
    # Chart pitch is floor(256 / event_no). Round to the nearest event.
    mov eax,256
    xor edx,edx
    div ecx
    mov edi,eax
    shr eax,1
    lea eax,[rax+rsi-3]
    xor edx,edx
    div edi
    cmp eax,ecx
    cmova eax,ecx
    mov [cursor],eax
    jmp handled
.Lpick_click:
    sub esi,330
    cmp esi,294
    ja handled
    lea eax,[rdx-192]
    xor edx,edx
    mov ecx,13
    div ecx
    cmp eax,5
    ja handled
    cmp esi,148
    jb 1f
    add eax,6
1:  mov edi,'s'
    cmp eax,11
    je ui_key
    mov edi,'c'
    cmp eax,10
    je ui_key
    lea edi,[rax+'0']
    jmp ui_key
