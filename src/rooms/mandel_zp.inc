; Mandelbrot's variables. A number is 16 bits, signed, in 4096ths.
MBX     ds 2                    ; the dot's place as it is squared and added to: across,
MBY     ds 2                    ; and up
MBCX    ds 2                    ; the dot itself
MBCY    ds 2
MBX2    ds 2                    ; x squared, and y squared
MBY2    ds 2
MBT     ds 2                    ; a number to multiply by
MBPR    ds 4                    ; a product, 32 bits; then the answer in its middle
MBSG    ds 1                    ; bit 0: the answer is below nought
MBCOL   ds 1                    ; the dot's column and row
MBROW   ds 1
MBN     ds 1                    ; times it has been tried
MBX0    ds 2                    ; the view: the first column's place,
MBDX    ds 2                    ; and the step from a dot (or a block) to the next, across
MBDY    ds 2                    ; and down
MBEND   ds 1                    ; the row the working out stops at: 64, or 32 when mirroring
MBMUL   ds 3                    ; multiplies done
MBFR    ds 1                    ; frames, up to a second
MBSEC   ds 2                    ; seconds, BCD
; The knobs' values, in the knobs' order.
MBKV
MBVIEW  ds 1                    ; VIEW 0-3
MBFINE  ds 1                    ; DETAIL 0 low: blocks of four dots. 1 high
MBLIMK  ds 1                    ; LIMIT 0-2: 8, 16, 32
MBKNOWN ds 1                    ; KNOWN 0 no, 1 yes
MBMIRR  ds 1                    ; MIRROR 0 no, 1 yes
MBBAND  ds 1                    ; SHADE 0 the set, 1 bands
MBKNOB  ds 1                    ; the knob chosen, 0-5
MBROOM  ds 1                    ; 0 the help page, 1 the room
MBDIRTY ds 1                    ; help: half lines drawn. Room: a bit for each piece of text
MBST    ds 1                    ; where the dot's working has got to
MBRUN   ds 1                    ; 0 paused, 1 drawing
MBJOB   ds 1                    ; 1: clearing the picture, MBK columns to go
MBK     ds 1                    ; a counter
MBMIRON ds 1                    ; 1: this picture is being mirrored
MBNUM   ds 6                    ; a number as characters
; The view being drawn: a fixed view, or a zoom. Places in 4096ths.
MBVX0   ds 2                    ; the first column's dot, across
MBVY0   ds 2                    ; the first row's, up
MBVSX   ds 1                    ; the step a dot across,
MBVSY   ds 1                    ; and a row down
MBZ     ds 1                    ; times zoomed in: 0 a fixed view
MBCC    ds 1                    ; the cursor dot: column 0-95,
MBCR    ds 1                    ; row 0-63
MBHOLD  ds 1                    ; fire: 0 up, 1-39 frames down, $FF down and already used
