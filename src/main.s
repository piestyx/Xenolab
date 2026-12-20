.intel_syntax noprefix
# Internal ABI: SysV integer arguments and preserved registers, DF clear.
# Private routines require only qword stack alignment. No vector spills.
.include "src/engine.inc"
.include "src/log.inc"
.include "src/draw.inc"
.include "src/ui.inc"
.include "src/screens.inc"
.include "src/radio.inc"
.include "src/rescue.inc"
.include "src/catalog.inc"
.include "src/deck.inc"
.include "src/coach.inc"
.include "src/daily.inc"
.include "src/journal.inc"
.include "src/receiver.inc"
.include "src/echo.inc"
.include "src/debrief.inc"
.include "src/start.inc"
