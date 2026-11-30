; Mouse in a maze's variables. Its numbers, Q, are in the rooms' RAM: page
; a for move a (0 up, 1 down, 2 left, 3 right), byte c for square c = 12
; row + column.
MZX     ds 1                    ; the mouse: column,
MZY     ds 1                    ; row,
MZC     ds 1                    ; square
MZCX    ds 1                    ; the cheese: column,
MZCY    ds 1                    ; row,
MZCC    ds 1                    ; square
MZSPOT  ds 1                    ; which of its three places, 0-2
MZOLD   ds 1                    ; the square the cheese has just left
MZA     ds 1                    ; the move chosen
MZN     ds 1                    ; the square it leads to
MZRUNS  ds 2                    ; runs to the cheese, in decimal (BCD)
MZSTEPS ds 2                    ; steps in this run
MZLAST  ds 2                    ; steps the last run took
; The knobs' values, in the knobs' order.
MZKV
MZEXP   ds 1                    ; EXPLORE 0-2: 0%, 10%, 30%
MZRATE  ds 1                    ; RATE 0-2: 1, 1/2, 1/4
MZSPEED ds 1                    ; SPEED 0 slow, 1 fast
MZMAZE  ds 1                    ; MAZE 0-1
MZKNOB  ds 1                    ; the knob chosen, 0-3
MZROOM  ds 1                    ; 0 the help page, 1 the room
MZDIRTY ds 1                    ; help: half lines drawn. Room: a bit for each piece of text
MZGO    ds 1                    ; 0 paused, 1 running
MZHOLD  ds 1                    ; fire: 0 up, 1-39 frames down, $FF down and already used
MZJOB   ds 1                    ; what the work is doing: MJ_
MZK     ds 1                    ; a counter within it
MZT     ds 1                    ; frames to the next step, at SLOW
MZRNG   ds 2                    ; the dice
MZTMP   ds 6                    ; scratch
MZNUM   ds 4                    ; a number as characters
