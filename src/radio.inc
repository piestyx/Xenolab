# The other end of the line.
.macro air color,s
    txt 371,r12d,\color,"\s"
    add r12d,15
.endm
.text
radio_view:
    push rbx
    push r12
    plaque 18,45,328,260
    mov edi,[reel]
    mov esi,[frame]
    call signal_art
    panel 358,38,273,274
    txt 371,54,GOLD,"VHF   /   KESTREL 09"
    txt 542,54,COOL,"LOCK"
    call locks
    num 579,54,MINT,eax
    txt 589,54,FOG,"/3"
    bar 371,72,245,1,RAIL
    mov r12d,85
    mov ebx,[reel]
    cmp ebx,1
    je .Lone
    cmp ebx,2
    je .Ltwo
    cmp ebx,3
    je .Lthree
    air RED,"NO CARRIER"
    air WHITE,""
    air WHITE,"THERE IS A VOICE IN THE STATIC."
    air WHITE,"IT STARTS EVERY TIME THE GLASS"
    air WHITE,"JOINS THE TWO WELLS."
    air WHITE,""
    air MINT,"MAKE A CORRECT PREDICTION WITH"
    air MINT,"A GAP OF AT LEAST TWO TO RECOVER"
    air MINT,"A FRAME OF THE TRANSMISSION."
    air FOG,"THREE IN ONE FLIGHT FOR FULL LOCK."
    jmp .Lreceiver
.Lone:
    air MINT,"01    /    17 JUL 1997    03.11 GMT"
    air FOG,""
    air WHITE,"KESTREL NINE TO EARTH."
    air WHITE,"WE HAVE A SIGHTING ON THE ICE."
    air WHITE,"TAIL NUMBER NINE. OUR NUMBER."
    air WHITE,""
    air WHITE,"WE FLY A SECOND PASS AND THERE"
    air WHITE,"IT IS AGAIN. WE CAN SEE A LIGHT"
    air WHITE,"IN THE LAB."
    air RED,""
    air GOLD,"RECEIVED SIX MINUTES BEFORE IMPACT"
    jmp .Lreceiver
.Ltwo:
    air MINT,"02    /    17 JUL 1997    03.17 GMT"
    air FOG,""
    air WHITE,"THE PILOT IS AT THE LAB WINDOW."
    air WHITE,"I CAN SEE HIM WRITING IN RED."
    air WHITE,""
    air WHITE,"HE HOLDS THE PAGE TO THE GLASS."
    air WHITE,""
    air RED,"WHICH ONE OF US IS THE CONTROL?"
    air WHITE,""
    air GOLD,"THE HANDWRITING MATCHES YOURS."
    jmp .Lreceiver
.Lthree:
    air MINT,"03    /    17 JUL 1997    03.23 GMT"
    air FOG,""
    air WHITE,"YOU KEPT THE LAB SEALED."
    air WHITE,"WE OPENED THE HATCH."
    air WHITE,""
    air WHITE,"THE ROOTS WENT DOWN INTO THE ICE."
    air WHITE,"THE FIRST LEAF TOUCHED THE DISH."
    air WHITE,"THAT'S HOW WE GOT A LINE TO YOU."
    air WHITE,""
    air GOLD,"WE'RE STILL HERE."
    air GOLD,"PLEASE DON'T WASH THE SLIDE."
.Lreceiver:
    bar 371,265,245,1,RAIL
    txt 371,283,FOG,"CONFIRMED PINS RESTORE THE SIGNAL"
    pop r12
    pop rbx
    ret
