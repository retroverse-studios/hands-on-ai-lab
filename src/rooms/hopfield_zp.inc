; Memory that repairs' variables.
HFS     ds 8                    ; the 64 cells, a bit each, 1 on: row r is byte r, column 0 its top bit
HFM     ds 16                   ; each taught picture's overlap with them: +64 all alike, -64 all opposite
HFI     ds 1                    ; the next cell to look at
HFQ     ds 1                    ; cells looked at since one last flipped: 64, and it has settled
HFNEAR  ds 1                    ; the picture underlined as nearest, $FF none
HFSHOWN ds 1                    ; the picture RESET shows next
HFCX    ds 1                    ; the cursor's cell: column,
HFCY    ds 1                    ; and row
; The knobs' values, in the knobs' order.
HFKV
HFSTORE ds 1                    ; STORED 0-15: 1 to 16 pictures taught
HFNOISE ds 1                    ; NOISE 0-3: 5%, 10%, 20%, 30%
HFSPEED ds 1                    ; SPEED 0 slow, 1 fast
HFKNOB  ds 1                    ; the knob chosen, 0-2
HFROOM  ds 1                    ; 0 the help page, 1 the room
HFDIRTY ds 1                    ; help: half lines drawn. Room: a bit for each piece of text
HFGO    ds 1                    ; 0 paused, 1 running
HFHOLD  ds 1                    ; fire: 0 up, 1-39 frames down, $FF down and already used
HFJOB   ds 1                    ; what the work is doing: FJ_
HFK     ds 1                    ; a counter within it
HFNOISY ds 1                    ; 1: after the pictures, a damaged one is shown
HFSPELL ds 1                    ; 0 the frame's first spell of work: at SLOW, a cell in it only
HFRNG   ds 2                    ; the dice
HFTMP   ds 6                    ; scratch
