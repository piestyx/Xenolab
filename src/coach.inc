# Optional flight instructor. The lesson uses real keys and real readings.
# Only the first assay and refill are guided. I releases the controls at
# any point without advancing time, spending an action or changing the log.
.text
first_flight:
    mov edi,42
    call ui_new
    mov dword ptr [lesson],1
    jmp handled

coach_key:
    cmp edi,'i'
    jne 1f
    mov dword ptr [lesson],0
    jmp handled
1:  cmp dword ptr [lesson],3
    je after_coach
    cmp eax,ENDING
    jne 2f
    cmp edi,'f'
    jne after_coach
    mov edi,18
    jmp ui_new
2:  cmp dword ptr [lesson],1
    jne after_coach
    cmp eax,LAB
    jne 3f
    cmp edi,'s'
    je prepare
    cmp edi,27
    je enter_deck
    jmp handled
3:  cmp eax,PIN
    jne 4f
    cmp edi,128
    je at_pin
    cmp edi,129
    je at_pin
    cmp edi,13
    je at_pin
    cmp edi,27
    je back
    jmp handled
4:  cmp eax,TWIN
    jne 6f
    cmp edi,'p'
    jne 5f
    cmp dword ptr [clock],84
    jb end_anim
    cmp dword ptr [metric],4
    jne handled
    jmp print_paper
5:  cmp edi,' '
    je end_anim
    cmp edi,'r'
    je animate
    cmp edi,128
    jae at_twin
    jmp handled
6:  cmp edi,'d'
    jne handled
    mov dword ptr [lesson],2
    jmp at_book

# The narrow tape occupies the status line so the experiment stays visible.
.section .rodata
.macro advice name,a,b
\name:
    .asciz "\a"
    .asciz "\b"
.endm
advice lesson_start,"01 / THE FRONDS MAKE OUR AIR. WE NEED 60 PLANT.","THE PILOT SAYS CUT. PRESS S TO TEST IT ON GLASS FIRST."
advice lesson_pin,"02 / A RESTS. B LOSES THE FUNGUS. THE TANK IS SAFE.","WILL B KEEP MORE PLANT THAN A? PICK HIGHER OR LOWER. ENTER."
advice lesson_wait,"03 / WATCH BOTH PLANTS. THE TWO DROPS SHARE A SENSOR.","SPACE JUMPS TO STEP 6. YOU CAN ALSO CLICK THE END OF A TRACE."
advice lesson_pair,"03 / BOTH PLANTS FELL. B KEPT 11 MORE POINTS THAN A.","USE UP OR DOWN BELOW THE WELLS TO COMPARE TOXIN."
advice lesson_toxin,"04 / THE CUT REMOVED A SOURCE OF TOXIN. CHECK THE GAP.","A WRONG FORECAST STILL PAYS. PRESS P TO PUBLISH."
advice lesson_bay,"05 / THIS PAIR PAID FOR AN EXTRA DOSE OF ANTIDOTE.","PRESS D TO BUY IT. PURCHASES COST NO TIME OR ACTIONS."
advice lesson_back,"06 / TWO DOSES ON BOARD. YOU HAVE THE CONTROLS.","ESC RETURN TAKES YOU BACK TO THE LIVE TANK."
advice lesson_live,"06 / DO YOU TRUST THE CUT? THE LIVE TANK IS YOURS NOW.","SELECT A TREATMENT. ENTER APPLIES IT AND ADVANCES TIME."
advice lesson_dose,"07 / WATCH TOXIN. TREATMENT 5 SPENDS A DOSE OF ANTIDOTE.","TRY HIGH UV FOR GROWTH. SPACE OR 0 WITH ENTER WAITS A TICK."
advice lesson_hold,"HOLD / THE LAMPS SEE THROUGH THE SENSOR ERROR.","SCANS ALSO CHECK THE TARGET. THEY LEAVE THE TANK STILL."
.purgem advice

# A practice expedition keeps the field note in view. The second line
# responds to the player's own observations. These are never input gates.
pr_test:    .asciz "CHOOSE 1-8. S TESTS ON GLASS. CHECK THE LEAK."
pr_pair:    .asciz "UP/DOWN COMPARES. P PUBLISHES EVEN A WRONG CALL."
pr_hold:    .asciz "LAMP ON. 9 THEN ENTER CHECKS WITHOUT A TICK."
pr_funds:   .asciz "OPEN B. D BUYS A DOSE. M REDUCES FUTURE LEAK."
pr_paper:   .asciz "UNPUBLISHED SLIDE. OPEN B AND PUBLISH WITH P."
pr_dose:    .asciz "TOXIN SLOWS GROWTH. 5 USES A DOSE. WATCH TOXIN."
pr_delay:   .asciz "T SHOWS THE TREND. UV STAYS SET UNTIL CHANGED."
pr_bay:     .asciz "SPEND CREDITS THIS FLIGHT. ESC RETURNS TO LAB."
.text
coach_draw:
    cmp dword ptr [lesson],0
    je .Lcoach_done
    mov eax,[page]
    cmp dword ptr [lesson],3
    je .Lpractice
    cmp eax,ENDING
    je .Lcoach_end
    cmp dword ptr [lesson],1
    ja .Lcoach_free
    mov ecx,offset lesson_start
    cmp eax,LAB
    je .Lcoach_tape
    mov ecx,offset lesson_pin
    cmp eax,PIN
    je .Lcoach_tape
    mov ecx,offset lesson_bay
    cmp eax,BOOK
    je .Lcoach_tape
    cmp eax,TWIN
    jne .Lcoach_done
    mov ecx,offset lesson_wait
    cmp dword ptr [clock],84
    jb .Lcoach_tape
    mov ecx,offset lesson_pair
    cmp dword ptr [metric],4
    jne .Lcoach_tape
    mov ecx,offset lesson_toxin
    jmp .Lcoach_tape
.Lcoach_free:
    mov ecx,offset lesson_back
    cmp eax,BOOK
    jne 1f
    cmp dword ptr [event_no],3
    je .Lcoach_tape
    ret
1:  cmp eax,LAB
    jne .Lcoach_done
    mov ecx,offset lesson_hold
    cmp dword ptr [hold],0
    jne .Lcoach_tape
    mov ecx,offset lesson_live
    cmp dword ptr [tick],0
    je .Lcoach_tape
    mov ecx,offset lesson_dose
    cmp dword ptr [tick],3
    ja .Lcoach_done
    jmp .Lcoach_tape
.Lpractice:
    cmp dword ptr [outcome],0
    jne .Lcoach_done
    cmp dword ptr [saved_error],0
    jne .Lcoach_done
    mov ecx,offset pr_bay
    cmp eax,BOOK
    je .Lpractice_tip
    mov ecx,offset pr_pair
    cmp eax,TWIN
    je .Lpractice_tip
    cmp eax,LAB
    jne .Lcoach_done
    mov ecx,offset pr_hold
    cmp dword ptr [hold],0
    jne .Lpractice_tip
    mov ecx,offset pr_test
    mov edx,[nslides]
    test edx,edx
    jz .Lpractice_tip
    mov ecx,offset pr_paper
1:  dec edx
    imul eax,edx,512
    cmp dword ptr slides[rax+A_PUB],0
    je .Lpractice_tip
    test edx,edx
    jnz 1b
    mov ecx,offset pr_funds
    cmp dword ptr [credits],2
    jae .Lpractice_tip
    mov ecx,offset pr_delay
    cmp dword ptr [reading+16],15
    jbe .Lpractice_tip
    cmp dword ptr [doses],0
    je .Lpractice_tip
    mov ecx,offset pr_dose
.Lpractice_tip:
    push rcx
    bar 78,5,355,20,WELL
    mov eax,[kind]
    small_label 84,6,GOLD,field_notes[rax*4]
    pop rcx
    label 84,17,WHITE,rcx
    bar 380,6,50,17,RAIL
    txt 387,11,MINT,"I HIDE"
    ret
.Lcoach_tape:
    push rbx
    mov ebx,ecx
    # Mark the actual controls, including the small tabs inside the console.
    cmp ebx,offset lesson_pin
    jne 1f
    bar 265,324,103,2,GOLD
    bar 13,324,103,2,GOLD
1:  cmp ebx,offset lesson_start
    je 2f
    cmp ebx,offset lesson_toxin
    jne 3f
2:  bar 139,324,103,2,GOLD
3:  cmp ebx,offset lesson_wait
    jne 1f
    bar 437,316,124,2,GOLD
1:  cmp ebx,offset lesson_pair
    jne 1f
    bar 15,317,88,2,GOLD
1:  cmp ebx,offset lesson_bay
    jne 1f
    bar 265,324,103,2,GOLD
1:  cmp ebx,offset lesson_back
    jne 1f
    bar 286,61,85,2,GOLD
1:
    bar 146,5,473,20,WELL
    label 154,6,GOLD,rbx
1:  inc ebx
    cmp byte ptr [rbx-1],0
    jne 1b
    label 154,17,WHITE,rbx
    bar 553,6,64,17,RAIL
    txt 565,11,MINT,"I SKIP"
    cmp dword ptr [saved_error],0
    je 1f
    bar 16,5,129,20,DARK
    txt 25,11,RED,"X MENU   NO SAVE"
1:
    pop rbx
.Lcoach_done:
    ret
.Lcoach_end:
    bar 16,293,289,20,RAIL
    txt 24,300,GOLD,"F  TRY FLIGHT 18   /   SAME CUT. SAME RESULT?"
    ret
