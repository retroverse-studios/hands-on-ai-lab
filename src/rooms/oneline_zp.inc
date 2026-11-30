; One-line worlds' variables.
OLNEW   ds 12                   ; the row being made, a bit a cell, the left cell the first byte's top bit: PutRow's rowbuf
OLOLD   ds 12                   ; the row above it
OLW     ds 1                    ; three cells: left, itself, right
OLI     ds 1                    ; the cell being made
OLAT    ds 1                    ; the world's row last made, 0-55
OLGEN   ds 3                    ; rows made, in decimal (BCD)
OLRULE  ds 1                    ; the rule: bit n is what pattern n makes
; The knobs' values, in the knobs' order.
OLKV
OLRK    ds 1                    ; RULE 0-7: the presets
OLSTART ds 1                    ; START 0 one cell, 1 at random
OLSPEED ds 1                    ; SPEED 0 slow, 1 fast
OLKNOB  ds 1                    ; the knob chosen, 0-2
OLROOM  ds 1                    ; 0 the help page, 1 the room
OLDIRTY ds 1                    ; help: half lines drawn. Room: a bit for each piece of text
OLGO    ds 1                    ; 0 paused, 1 running
OLHOLD  ds 1                    ; fire: 0 up, 1-39 frames down, $FF down and already used
OLCUR   ds 1                    ; the pattern under the cursor: 0 is 111, at the left
OLJOB   ds 1                    ; what the work is doing: OW_
OLK     ds 1                    ; a counter within it
OLT     ds 1                    ; frames to the next row, at SLOW
OLRNG   ds 2                    ; the dice
OLTMP   ds 2
OLNUM   ds 6                    ; a number as characters
