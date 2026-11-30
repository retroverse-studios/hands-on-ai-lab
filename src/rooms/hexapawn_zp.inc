; Matchboxes' variables.
HXB     ds 9                    ; the board, square 0-8, row 0 at the top: 0 empty, 1 white (yours), 2 black (its)
HXC     ds 9                    ; the board as its box keeps it: the same, or its mirror image; and for finding moves
HXBEAD  ds 19                   ; the matchboxes: a bit for each bead still in
HXMV    ds 8                    ; moves found: from, to, up to four
HXNM    ds 1                    ; how many
HXST    ds 1                    ; the game's state: HS_
HXK     ds 1                    ; the step within it
HXT     ds 1                    ; frames to wait
HXBOX   ds 1                    ; the box for this position
HXFLIP  ds 1                    ; 1: the box keeps this position's mirror image
HXLB    ds 1                    ; the box of the console's last move, $FF none
HXLI    ds 1                    ; and its bead
HXPICK  ds 1                    ; the bead drawn
HXFR    ds 1                    ; the move being made: from,
HXTO    ds 1                    ; to
HXCUR   ds 1                    ; the cursor's square
HXSEL   ds 1                    ; the pawn chosen, $FF none
HXGAME  ds 2                    ; games, in decimal (BCD)
HXLOST  ds 2                    ; games the console lost
; The knobs' values, in the knobs' order.
HXKV
HXWHITE ds 1                    ; WHITE 0 you, 1 random, 2 best
HXSPEED ds 1                    ; SPEED 0 slow, 1 fast
HXKNOB  ds 1                    ; the knob chosen, 0-1
HXROOM  ds 1                    ; 0 the help page, 1 the room
HXDIRTY ds 1                    ; help: half lines drawn. Room: a bit for each piece of text
HXRUN   ds 1                    ; 0 paused, 1 playing
HXHOLD  ds 1                    ; fire: 0 up, 1-39 frames down, $FF down and already used
HXMSG   ds 1                    ; the message on the status line
HXWIN   ds 1                    ; who won the game: 1 white, 2 the console
HXRNG   ds 2                    ; the dice
HXTMP   ds 6                    ; scratch
