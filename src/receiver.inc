# A second receiver, driven by the number of ecologies the pilot has
# identified across flights. The original VHF channel stays flight-local.
.section .bss
echo_page: .skip 4
.section .rodata
echo_letters:
    .long 1f,2f,3f
1:  .asciz "01   /   THE WINDOW", "I COULD SEE MY SHIP UNDER THE ICE.", "I BRUSHED THE SNOW OFF THE GLASS", "TO GET A BETTER LOOK.", "", "SOMEONE BRUSHED BACK.", "", "I HAD A GLOVE ON.", "THEY HAD MY WEDDING RING."
2:  .asciz "02   /   ROOT CONTACT", "WE TAPPED THE SAME SIX NOTES", "AGAINST THE GLASS FOR HOURS.", "", "THEN A RED THREAD FOUND THE HULL.", "", "FOR THE FIRST TIME I COULD HEAR", "THE TUNE FROM THE OTHER SIDE.", "THEY WERE ONE NOTE AHEAD."
3:  .asciz "03   /   THE CONTROL", "SIX LIGHTS CAME ON BELOW ME.", "THEY WERE WAITING FOR MY NOTE.", "", "I TOOK OFF MY GLOVE.", "I PLAYED SOMETHING DIFFERENT.", "", "FOR A MOMENT THE WHOLE ICE SHEET", "RANG LIKE A BELL."
.text
open_echo:
    mov eax,[unlocked]
    sub eax,1
    jns 1f
    xor eax,eax
1:  mov [echo_page],eax
    mov dword ptr [page],ECHO
    jmp handled
echo_key:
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
    jmp handled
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
    call echo_art
    mov ebx,echo_letters[rbx*4]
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
    jmp .Lstation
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
    pop r13
    pop r12
    pop rbx
    ret
