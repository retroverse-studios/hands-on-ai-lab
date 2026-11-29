; The Flock's variables. Twelve birds, five bytes each.
FX      ds 12                   ; column, 0-95
FY      ds 12                   ; row, 0-63
FF      ds 12                   ; the fractions of a dot, in sixteenths: across in the high nybble, down in the low
FVX     ds 12                   ; speed across, in sixteenths of a dot a turn, signed
FVY     ds 12                   ; and down
FHX     ds 1                    ; the hawk
FHY     ds 1
FRNG    ds 2                    ; the dice
; The knobs' values, in the knobs' order.
FKV
FSEP    ds 1                    ; SEPARATE 0-3
FALI    ds 1                    ; ALIGN 0-3
FCOH    ds 1                    ; COHERE 0-3
FSIGHT  ds 1                    ; SIGHT 0-2: near, mid, far
FSPEED  ds 1                    ; SPEED 0-2
FPOSTS  ds 1                    ; POSTS 0-2
FKNOB   ds 1                    ; the knob chosen, 0-5
FST     ds 1                    ; 0 the help page, 1 the room
FRUN    ds 1                    ; 0 paused, 1 running
FDIRTY  ds 1                    ; help: half lines drawn. Room: bit 0 the count, 1 and 2 the knob line's halves
FI      ds 1                    ; whose turn it is
FPH     ds 1                    ; how far its turn has got: 0, 1 looking; 2 steering and moving; 3 the round's count; 4 the posts
FCX     ds 1                    ; what the bird saw: the sum of where its neighbours are,
FCY     ds 1
FAX     ds 1                    ; of how their speeds differ from its own, an eighth each,
FAY     ds 1
FSX     ds 1                    ; and of the push from those too near
FSY     ds 1
FJ      ds 1                    ; the bird being looked at
FSTEP   ds 1                    ; birds flying the flock's way, at the last round's end
FCLR    ds 1                    ; a new flock: steps to go. 24-13 clear a column, 12-1 make a bird
