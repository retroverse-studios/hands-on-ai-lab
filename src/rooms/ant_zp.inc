; Langton's ant's variables. The grid is the picture itself.
LAX     ds 4                    ; the ants: column,
LAY     ds 4                    ; row,
LAD     ds 4                    ; facing: 0 up, 1 right, 2 down, 3 left
LASTEPS ds 3                    ; steps, in decimal (BCD)
; The knobs' values, in the knobs' order.
LAKV
LAANTS  ds 1                    ; ANTS 0-3: 1 to 4
LASPEED ds 1                    ; SPEED 0 slow, 1 mid, 2 fast
LAKNOB  ds 1                    ; the knob chosen, 0-1
LAROOM  ds 1                    ; 0 the help page, 1 the room
LADIRTY ds 1                    ; help: half lines drawn. Room: a bit for each piece of text
LAGO    ds 1                    ; 0 paused, 1 running
LAHOLD  ds 1                    ; fire: 0 up, 1-39 frames down, $FF down and already used
LACX    ds 1                    ; the cursor: column,
LACY    ds 1                    ; row
LAJOB   ds 1                    ; 0 clearing, column LAK next; 1 running
LAK     ds 1
LALEFT  ds 1                    ; steps still allowed this frame
LANUM   ds 6                    ; the steps as characters
LATMP   ds 1
