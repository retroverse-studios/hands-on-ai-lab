; Nearly English's variables.
NEA     ds 1                    ; the last three symbols written, the newest last. 0: a title's start
NEB     ds 1
NEC     ds 1
; The knobs' values, in the knobs' order.
NEKV
NEORD   ds 1                    ; LOOK BACK 0-3
NEFIRST ds 1                    ; FIRST 0 any, 1-26 A to Z
NESPD   ds 1                    ; SPEED 0 slow, 1 fast
NEKNOB  ds 1                    ; the knob chosen, 0-2
NEROOM  ds 1                    ; 0 the help page, 1 the room
NEDIRTY ds 1                    ; help: half lines drawn. Room: a bit for each piece of text to draw
NERUN   ds 1                    ; 0 paused, 1 running
NERNG   ds 2                    ; the dice
NELINE  ds 1                    ; the line the title being written is on, 0-9. 10: the page is full
NECOL   ds 1                    ; how many letters it has
NEPREV  ds 1                    ; its last letter, as a character: letters are drawn two at a time
NEPAIR  ds 2                    ; two characters to draw,
NEPL    ds 1                    ; and the line
NEPC    ds 1                    ; and column to draw them at
NEPICK  ds 2                    ; letters chosen since the dice were last set
NEWAIT  ds 1                    ; frames until the next letter
NEFULL  ds 1                    ; frames a full page stays before it is cleared
NEJOB   ds 1                    ; 1: the page is being cleared. NEI columns to go
NEI     ds 1
NEST    ds 1                    ; a letter being chosen: 0 not begun, 1 finding its list (order 3), 2 going down the list
NEP     ds 2                    ; where in the tables it is: an offset,
NEPY    ds 1                    ; and how far along
NESL    ds 1                    ; the slice that offset is in
NER     ds 1                    ; the roll, less the shares passed
NEX     ds 1                    ; the symbol chosen
NELAST  ds 3                    ; what it was chosen after, for the status line
NENUM   ds 4                    ; characters to draw
