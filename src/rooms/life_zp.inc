; Life's variables. LBUF must come first: it is rowbuf, where the fixed
; slice's GetRow and PutRow fetch and store a row of the picture.
LBUF    ds 12                   ; a row on its way to or from the picture. In a generation: the row below, then its sums, then the new row
LBG     ds 1                    ; (the byte after it: a copy of its first, for the sums' wrap)
LAG0    ds 1                    ; (the byte before LA: a copy of its last)
LA      ds 12                   ; the row above, as it was; then the low bits of the column sums
LAG1    ds 1                    ; (the byte after LA: a copy of its first)
LC      ds 12                   ; the row being worked out, as it was
LG      ds 12                   ; row 0 as it was, for the last row to read
LPV     ds 1                    ; the high bits of the sums in the byte to the left, before the new cells replaced them
LFL     ds 8                    ; a bit a row: the row may have live cells. No bit, no cells
LFN     ds 8                    ; a bit a row: it, or the row above or below, may have, so it must be worked out
LROW      ds 1                    ; the row the engine or the loader has got to
LST     ds 1                    ; what it is doing, 0 nothing
LJ      ds 1                    ; the byte of the row, or a counter
LANY    ds 1                    ; not 0: the new row has live cells
LPREV   ds 1                    ; 1: the row above was worked out, so LC holds it as it was
LGEN    ds 2                    ; generations, BCD
LCX     ds 1                    ; the cursor
LCY     ds 1
LRUN    ds 1                    ; 0 paused, 1 running, 2 running and asked to pause
LSEED   ds 1                    ; the seed loaded
LROOM   ds 1                    ; 0 the help page, 1 the room
LDIRTY  ds 1                    ; help: half lines drawn. Room: bit n is piece n of the text
LHOLD   ds 1                    ; paused: frames fire has been down, and bit 7 if it has painted
LREP    ds 1                    ; frames the stick has been held
LWAIT   ds 1                    ; frames since this generation started
