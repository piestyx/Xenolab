# Switchboard. Only commit_op calls apply. Browsing, animation and selection
# have no access to the generator, measuring routines or gameplay RNG.
.equ LAB,0
.equ PIN,1
.equ TWIN,2
.equ BOOK,3
.equ SPLICE,4
.equ TRACE,5
.equ GUIDE,6
.equ ENTRY,7
.equ ENDING,8
.equ RADIO,9
.equ DECK,10
.equ CALLS,11
.equ FILES,12
.equ JOURNAL,13
.equ DAILY,14
.equ DEBRIEF,15
.equ ECHO,16
.section .bss
frame: .skip 4
ui_reset:
page: .skip 4
incident: .skip 4
daily_active: .skip 4
db_row: .skip 4
db_why: .skip 4
db_pair: .skip 4
lesson: .skip 4
crew_tape: .skip 4
fork_pending: .skip 4
prior: .skip 4
pick: .skip 4
pin: .skip 4
origin: .skip 4
leaf: .skip 4
clock: .skip 4
paused: .skip 4
source: .skip 4
metric: .skip 4
cursor: .skip 4
sheet: .skip 4
reel: .skip 4
receiver_back: .skip 4
warning: .skip 4
age: .skip 4
typed: .skip 4
overflow: .skip 4
entry: .skip 24
ui_end:
.text
resume_ui:
    call restore_game
    jmp start_window
restore_game:
    call clear_ui
    mov eax,[detected_case]
    mov [incident],eax
    cmp dword ptr [reopen],2
    jne 1f
    cmp dword ptr [outcome],0
    jne 1f
    mov dword ptr [fork_pending],1
1:
    mov dword ptr [age],12
    cmp dword ptr [outcome],0
    je begin_flight
    mov dword ptr [page],ENDING
    jmp begin_flight

ui_new:
    push rdi
    call clear_ui
    pop rdi
    call new_game
begin_flight:
    call daily_match
    mov [daily_active],eax
    cmp dword ptr [frame],0
    jne ui_ready
    call housing
    inc dword ptr [frame]
    jmp handled

clear_ui:
    # A driven log covers exactly one flight.
    cmp qword ptr [drive_path],0
    je 1f
    cmp dword ptr [logfd],0
    jge exit_bad
1:  call close_log
    mov dword ptr [saved_error],0
    mov edi,offset ui_reset
    xor eax,eax
    mov ecx,ui_end-ui_reset
    rep stosb
    mov dword ptr [pick],6
    mov dword ptr [pin],1
    ret

# Start the first recording after X11 setup. Browsing never opens a log.
.global ui_ready
ui_ready:
    cmp dword ptr [page],LAB
    jne handled
    cmp dword ptr [fork_pending],0
    jne handled
record_flight:
    cmp dword ptr [no_save],0
    jne handled
    mov eax,318                    # getrandom, log filename only
    mov edi,offset tube
    mov esi,8
    xor edx,edx
    syscall
    mov rax,[tube]
    mov edi,offset lognum
    call hex64
    mov edi,offset logname
    call start_log
    test eax,eax
    jnz handled
    mov esi,offset logname
    call puterr
    mov byte ptr [tube],10
    mov edi,2
    mov esi,offset tube
    mov edx,1
    call write_all
    jmp handled

commit_op:
    call apply
    test eax,eax
    jnz alert
    # A resumed flight can start with an assay or a purchase, not just a
    # treatment in the lab. Fork only after the first accepted operation.
    cmp dword ptr [fork_pending],0
    je 1f
    call record_flight
    mov dword ptr [fork_pending],0
1:  call save_event
    call score_action
    mov dword ptr [age],0
    cmp dword ptr [outcome],0
    je handled
    cmp dword ptr [outcome],1
    jne 1f
    mov eax,[incident]
    bts [rescued],eax
1:
    mov dword ptr [page],ENDING
handled:
    xor eax,eax
    ret
alert:
    mov [warning],eax
    call score_warning
    jmp handled

.global ui_key
ui_key:
    cmp edi,'u'
    jne 1f
    call sound_switch
    mov dword ptr [audio_notice],45
    jmp handled
1:
    cmp dword ptr [saved_error],0
    je 2f
    cmp edi,132
    jne 3f
    cmp edx,31
    jae 2f
    cmp esi,78
    jae 2f
    mov edi,'x'
3:  cmp edi,'x'
    je 4f
    cmp edi,27
    jne 2f
    cmp dword ptr [page],LAB
    jne 2f
4:  cmp dword ptr [warning],16
    je enter_deck
    mov eax,16
    jmp alert
2:  cmp edi,'r'
    jne 1f
    cmp dword ptr [warning],13
    je restart
1:  mov dword ptr [warning],0
    cmp edi,132
    je route_click
    cmp edi,'q'
    jne 1f
    mov eax,1
    ret
1:  mov eax,[page]
    cmp eax,DEBRIEF
    je debrief_key
    cmp eax,DECK
    jae menu_key
    cmp edi,'x'
    je enter_deck
    cmp eax,ENTRY
    je type_seed
    cmp edi,'?'
    je open_help
    cmp eax,GUIDE
    jne 1f
    cmp edi,27
    je restore
    cmp dword ptr [prior],DECK
    je manual
    jmp after_coach
1:  # Normalise navigation before offering it to the instructor.
    cmp edi,'k'
    jne 3f
    mov edi,130
3:  cmp edi,'j'
    jne 3f
    mov edi,131
3:  cmp edi,'l'
    jne 3f
    mov edi,129
3:  cmp edi,'h'
    jne 3f
    mov edi,128
3:  cmp dword ptr [lesson],0
    jne coach_key
after_coach:
    cmp eax,ENDING
    jne 1f
    cmp edi,'y'
    je open_debrief
    jmp 1f
debrief_key:
    cmp edi,27
    je .Lreport_back
    cmp edi,'y'
    je .Lreport_back
    cmp edi,13
    je .Lreport_back
    cmp edi,'x'
    je enter_deck
    cmp edi,'t'
    jne 2f
    call open_trace
    mov eax,[db_row]
    sub eax,offset history
    shr eax,6
    mov [cursor],eax
    jmp handled
2:  cmp edi,'b'
    jne 1f
    cmp dword ptr [nslides],0
    je open_book
    mov eax,[db_pair]
    mov [leaf],eax
    call load_channel
    jmp end_anim
.Lreport_back:
    mov dword ptr [db_row],0
    jmp home
1:
    cmp edi,'n'
    je new_seed
    cmp edi,'r'
    jne 2f
    cmp eax,TWIN
    je animate
    cmp dword ptr [outcome],0
    jne restart
    cmp dword ptr [incident],0
    jne retry_prompt
    # A live retry goes through seed entry so an accidental R costs nothing.
    call seed_window
    mov rax,[seed]
    mov edi,offset entry
    call decimal
    mov byte ptr [rdi],0
    sub edi,offset entry
    mov [typed],edi
    jmp handled
2:  cmp edi,27
    je back
    cmp eax,GUIDE
    je manual
    cmp edi,'v'
    je tune_in
    cmp edi,'b'
    je open_book
    cmp edi,'t'
    je open_trace
    cmp eax,LAB
    je at_lab
    cmp eax,RADIO
    je tuner
    cmp eax,TRACE
    je at_trace
    cmp eax,BOOK
    je at_book
    cmp eax,SPLICE
    je at_graft
    cmp eax,TWIN
    je at_twin
    cmp eax,PIN
    je at_pin
    jmp handled
restart:
    mov edi,[incident]
    test edi,edi
    jnz case_launch
    mov rdi,[seed]
    jmp ui_new
new_seed:
    call seed_window
    jmp handled
seed_window:
    cmp eax,GUIDE
    jne 1f
    mov eax,[prior]
1:
    mov [prior],eax
    mov dword ptr [typed],0
    mov dword ptr [overflow],0
    mov byte ptr [entry],0
    mov dword ptr [page],ENTRY
    ret
type_seed:
    cmp edi,27
    je restore
    cmp edi,'c'
    je clear_seed
    cmp edi,'r'
    je random_seed
    mov eax,[typed]
    cmp edi,8
    jne 1f
    mov dword ptr [overflow],0
    test eax,eax
    jz handled
    dec eax
    jmp 2f
1:  cmp edi,13
    je 3f
    cmp edi,'0'
    jb handled
    cmp edi,'9'
    ja handled
    cmp eax,20
    jae 5f
    mov entry[rax],dil
    inc eax
2:  mov byte ptr entry[rax],0
    mov [typed],eax
    jmp handled
3:  cmp dword ptr [overflow],0
    jne 4f
    mov edi,offset entry
    call parse_u64
    jc 4f
    mov rdi,rax
    jmp ui_new
5:  mov dword ptr [overflow],1
4:  mov eax,10
    jmp alert
clear_seed:
    mov dword ptr [typed],0
    mov dword ptr [overflow],0
    mov byte ptr [entry],0
    jmp handled
random_seed:
    # Merely suggest a seed. Only Enter commits a new flight.
    mov eax,318
    mov edi,offset tube
    mov esi,4
    xor edx,edx
    syscall
    cmp eax,4
    jne handled
    mov eax,[tube]
    xor edx,edx
    mov ecx,900000
    div ecx
    lea eax,[rdx+100000]
    mov edi,offset entry
    call decimal
    mov byte ptr [rdi],0
    mov dword ptr [typed],6
    mov dword ptr [overflow],0
    jmp handled
open_help:
    cmp eax,GUIDE
    je restore
    mov [prior],eax
    mov dword ptr [page],GUIDE
    mov dword ptr [sheet],0
    jmp handled
manual:
    cmp edi,128
    je 2f
    cmp edi,13
    je 1f
    cmp edi,129
    jne handled
1:  inc dword ptr [sheet]
    cmp dword ptr [sheet],4
    jb handled
    jmp restore
2:  cmp dword ptr [sheet],0
    je restore
    dec dword ptr [sheet]
    jmp handled
restore:
    mov eax,[prior]
    mov [page],eax
    jmp handled
back:
    cmp eax,LAB
    jne 1f
    cmp dword ptr [crew_tape],0
    je enter_deck
    mov dword ptr [crew_tape],0
    jmp handled
1:
    cmp eax,ENDING
    je enter_deck
    cmp eax,ENTRY
    je restore
    cmp eax,GUIDE
    je restore
    cmp eax,SPLICE
    je end_anim
    cmp eax,RADIO
    je tune_out
    cmp eax,PIN
    jne home
    mov eax,[origin]
    cmp eax,[tick]
    jb trace_back
home:
    xor eax,eax
    cmp dword ptr [outcome],0
    je 1f
    mov eax,ENDING
    cmp dword ptr [db_row],0
    je 1f
    mov eax,DEBRIEF
1:  mov [page],eax
    jmp handled

# Every confirmed, non-flat forecast recovers a transmission. This is a
# derived view of recorded evidence and cannot affect a flight.
locks:
    xor eax,eax
    .irp pos,0,512,1024
        cmp dword ptr [slides+\pos+A_EARN],3
        sete cl
        movzx ecx,cl
        add eax,ecx
    .endr
    ret
tune_in:
    cmp eax,RADIO
    je tune_out
    mov [receiver_back],eax
    mov dword ptr [page],RADIO
    call locks
    mov [reel],eax
    jmp handled
tuner:
    cmp edi,13
    je tune_out
    cmp edi,128
    je 1f
    cmp edi,129
    jne handled
    call locks
    cmp [reel],eax
    jae handled
    inc dword ptr [reel]
    jmp handled
1:  cmp dword ptr [reel],1
    jbe handled
    dec dword ptr [reel]
    jmp handled
tune_out:
    mov eax,[receiver_back]
    mov [page],eax
    jmp handled
open_book:
    cmp eax,BOOK
    je home
    mov dword ptr [page],BOOK
    jmp handled
open_trace:
    cmp eax,TRACE
    je home
    mov eax,[event_no]
    mov [cursor],eax
    mov dword ptr [metric],0
    mov dword ptr [page],TRACE
    jmp handled
# Cycle index at rsi modulo ecx; edi is 128/129 or 130/131.
cycle:
    mov eax,[rsi]
    test edi,1
    jnz 1f
    test eax,eax
    jnz 2f
    mov eax,ecx
2:  dec eax
    jmp 3f
1:  inc eax
    cmp eax,ecx
    jb 3f
    xor eax,eax
3:  mov [rsi],eax
    ret
at_lab:
    cmp dword ptr [incident],0
    je 1f
    cmp edi,'z'
    jne 2f
    inc dword ptr [crew_tape]
    cmp dword ptr [crew_tape],3
    jb handled
    mov dword ptr [crew_tape],0
    jmp handled
2:  mov dword ptr [crew_tape],0
1:  cmp edi,13
    je apply_selected
    cmp edi,' '
    je wait_tick
    cmp edi,'s'
    je prepare
    cmp edi,128
    jb number_action
    cmp edi,129
    ja 1f
    mov eax,[pick]
    add eax,6
    cmp eax,11
    jb 2f
    sub eax,12
    jns 2f
    mov eax,10
2:  mov [pick],eax
    jmp handled
1:  mov esi,offset pick
    mov ecx,11
    call cycle
    jmp handled
number_action:
    cmp edi,'c'
    jne 1f
    mov edi,'9'+1
1:  sub edi,'0'
    cmp edi,10
    ja handled
    mov [pick],edi
    jmp handled
apply_selected:
    mov edi,[pick]
    jmp commit_op
wait_tick:
    xor edi,edi
    jmp commit_op
prepare:
    mov eax,[tick]
    mov [origin],eax
prepare_from:
    mov edi,[pick]
    mov eax,11
    test edi,edi
    jz alert
    cmp edi,8
    ja alert
    mov eax,3
    cmp dword ptr [nslides],3
    jae alert
    mov eax,4
    bt [tested],edi
    jc alert
    mov dword ptr [pin],1
    mov dword ptr [page],PIN
    jmp handled
at_pin:
    cmp edi,13
    je fire
    cmp edi,'1'
    jb 4f
    cmp edi,'8'
    ja 4f
    sub edi,'0'
    mov [pick],edi
    jmp handled
4:
    cmp edi,128
    jb handled
    cmp edi,130
    jae 1f
    xor dword ptr [pin],1
    jmp handled
1:  mov eax,[pin]
    add eax,2
    test edi,1
    jnz 2f
    add eax,2
2:  cmp eax,6
    jb 3f
    sub eax,6
3:  mov [pin],eax
    jmp handled
fire:
    mov edi,[pick]
    lea edi,[rdi*8+RESEARCH]
    add edi,[pin]
    mov eax,[origin]
    cmp eax,[tick]
    je 1f
    inc eax
    shl eax,8
    or edi,eax
1:
    call commit_op
    cmp dword ptr [warning],0
    jne handled
    mov eax,[nslides]
    dec eax
    mov [leaf],eax
    cmp dword ptr [outcome],0
    jne handled
animate:
    mov dword ptr [clock],0
    mov dword ptr [paused],0
    call load_channel
    jmp open_twin
load_channel:
    mov eax,[leaf]
    shl eax,9
    mov eax,slides[rax+A_TAG]
    shr eax,1
    and eax,3
    cmp eax,2
    jne 1f
    mov eax,4
1:  mov [metric],eax
    ret
end_anim:
    mov dword ptr [clock],84
open_twin:
    mov dword ptr [page],TWIN
    jmp handled
at_twin:
    cmp edi,13
    je home
    cmp edi,' '
    je end_anim
    cmp edi,'p'
    je print_paper
    cmp edi,'g'
    je start_graft
    cmp edi,128
    jb handled
    cmp edi,129
    jbe 1f
    mov esi,offset metric
    mov ecx,5
    call cycle
    jmp handled
1:  cmp dword ptr [page],SPLICE
    jne scrub_pair
    xor dword ptr [source],1
    jmp handled
scrub_pair:
    mov dword ptr [paused],1
    mov eax,[clock]
    xor edx,edx
    mov ecx,14
    div ecx
    cmp edi,129
    je 1f
    test eax,eax
    jz handled
    dec eax
    jmp 2f
1:  cmp eax,6
    jae handled
    inc eax
2:  imul eax,eax,14
    mov [clock],eax
    jmp handled
start_graft:
    mov eax,1
    cmp dword ptr [outcome],0
    jne alert
    mov eax,8
    cmp dword ptr [grafted],0
    jne alert
    mov dword ptr [page],SPLICE
    jmp handled
at_graft:
    cmp edi,13
    jne at_twin
    imul edi,[leaf],10
    imul eax,[source],5
    lea edi,[rdi+rax+GRAFT]
    add edi,[metric]
    mov dword ptr [page],LAB
    jmp commit_op
at_book:
    cmp edi,'p'
    je print_paper
    cmp edi,'d'
    jne 1f
    mov edi,REFILL
    jmp commit_op
1:  cmp edi,'m'
    jne 2f
    mov edi,PATCH
    jmp commit_op
2:  cmp edi,'a'
    jne 3f
    mov edi,CAL
    jmp commit_op
3:  mov ecx,[nslides]
    test ecx,ecx
    jz handled
    cmp edi,13
    jne 4f
    call load_channel
    jmp end_anim
4:  cmp edi,128
    jb handled
    mov esi,offset leaf
    call cycle
    jmp handled
print_paper:
    mov edi,[leaf]
    mov eax,12
    cmp edi,[nslides]
    jae alert
    add edi,PUBLISH
    call commit_op
    cmp dword ptr [warning],0
    jne handled
    cmp dword ptr [outcome],0
    jne handled
    mov dword ptr [page],BOOK
    jmp handled
at_trace:
    cmp edi,'0'
    jne 1f
    mov dword ptr [cursor],0
    jmp handled
1:  cmp edi,13
    je home
    cmp edi,'s'
    je trace_sample
    cmp edi,'1'
    jb 3f
    cmp edi,'8'
    ja 3f
    sub edi,'0'
    mov [pick],edi
    jmp handled
3:
    cmp edi,128
    jb handled
    cmp edi,129
    ja 2f
    mov eax,[cursor]
    cmp edi,128
    jne 1f
    test eax,eax
    jz handled
    dec dword ptr [cursor]
    jmp handled
1:  cmp eax,[event_no]
    jae handled
    inc dword ptr [cursor]
    jmp handled
2:  mov esi,offset metric
    mov ecx,6
    call cycle
    jmp handled
trace_back:
    mov dword ptr [page],TRACE
    jmp handled
trace_sample:
    mov eax,1
    cmp dword ptr [outcome],0
    jne alert
    mov eax,[cursor]
    shl eax,6
    mov eax,history[rax+H_TICK]
    mov [origin],eax
    jmp prepare_from

# Physical keys occupy five equal bays. Lab selection also accepts clicks.
.section .rodata
hotkeys:
.ascii "\rsbt?"
.ascii "\r\202\201\033?"
.ascii "rpgb\033"
.ascii "\rpdma"
.ascii "\r\202\201\033?"
.ascii "\200\201\203s\033"
.ascii "\200\201\r\033?"
.ascii "\r\010cr\033"
.ascii "rnbty"
.ascii "\200\201bt\033"
.ascii "\202\203\r?q"
.ascii "\202\203\rh\033"
.ascii "\202\203\r\201\033"
.ascii "\202\203\rv\033"
.ascii "\200\201\rd\033"
.ascii "tbrv\033"
.ascii "\200\201\rj\033"
.ascii "rtvb\033"
.ascii "\r\200\201t\033"
.ascii "\200\201\203b\033"
# In sealed flights exchange the controls that change state for review
# shortcuts. The label painter and the mouse use the same row.
review_rows:
    .byte LAB,PIN,17,18,SPLICE,19,GUIDE,ENTRY,ENDING,RADIO
.text
key_row:
    mov ecx,[page]
    cmp ecx,DECK
    jae 1f
    cmp dword ptr [outcome],0
    je 1f
    movzx ecx,byte ptr review_rows[rcx]
1:  ret
.include "src/pointer.inc"

.global ui_draw
ui_draw:
    inc dword ptr [frame]
    inc dword ptr [age]
    cmp dword ptr [paused],0
    jne 1f
    cmp dword ptr [clock],84
    jae 1f
    inc dword ptr [clock]
1:  call score_view
    mov edi,offset fb
    mov esi,offset metal
    mov ecx,640*360
    rep movsd
    mov eax,[page]
    call [views+rax*8]
    call console
    call pointer_draw
    call footer
    call coach_draw
    cmp dword ptr [audio_notice],0
    je 1f
    dec dword ptr [audio_notice]
    call flash_sound
1:
    cmp dword ptr [warning],0
    je 2f
    panel 159,292,322,26
    mov eax,[warning]
    small_label 169,301,RED,[alerts+rax*4]
2:  ret
