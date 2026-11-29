; The Chaos game's variables.
CX      ds 5                    ; the corners' columns, 0-94
CY      ds 5                    ; and rows, 0-63
PXL     ds 1                    ; the dot: a fraction of a column
PXH     ds 1                    ; and the column
PYL     ds 1
PYH     ds 1
CRNG    ds 2                    ; the dice: a 16-bit shift register
; The knobs' values, in the knobs' order.
CKV
CN      ds 1                    ; CORNERS 3-5
CJUMP   ds 1                    ; JUMP 0: 1/2, 1: 2/3, 2: .62
CSAME   ds 1                    ; SAME TWICE 1: yes, the same corner may be chosen twice running
CSPEED  ds 1                    ; SPEED 0: a dot a frame, 1: as many as fit
CMOVE   ds 1                    ; MOVE: the corner the stick moves, 0 to CN-1
CLAST   ds 1                    ; the corner last chosen, or $FF
CST     ds 1                    ; 0 the help page, 1 the room
CRUN    ds 1                    ; 0 paused, 1 running
CKNOB   ds 1                    ; the knob chosen, 0-4
CDIRTY  ds 1                    ; help: half lines drawn. Room: bit 0 the count, 1 and 2 the knob line's halves
CCLEAR  ds 1                    ; clearing the picture: steps still to do, 13 to 1
CHOLD   ds 1                    ; frames until a moved corner's new picture starts
CBUDGET ds 1                    ; SPEED slow: dots still allowed this frame
CDOTS   ds 3                    ; dots drawn, in decimal (BCD), low byte first
CNUM    ds 6                    ; the count as characters
CTMP    ds 1
