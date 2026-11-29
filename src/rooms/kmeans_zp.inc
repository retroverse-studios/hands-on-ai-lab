; The K-Means Stepper's variables.
KA      ds 30                   ; each point's group, two points a byte: point i in byte i/2,
                                ; the low nybble for an even i. $F: none yet
KCX     ds 5                    ; the centres, in the model's units, 0-252
KCY     ds 5
KSUMX   ds 2                    ; MOVE: one group's sums, and how many points
KSUMY   ds 2
KCNT    ds 1
KTOT    ds 2                    ; the total distance from each point to its centre
; The knobs' values, in the knobs' order.
KKV
KK      ds 1                    ; K 2-5
KSTART  ds 1                    ; START 0-2: A, B, C
KAUTO   ds 1                    ; AUTO 0 no, 1 yes
KKNOB   ds 1                    ; the knob chosen, 0-2
KST     ds 1                    ; 0 the help page, 1 the room
KDIRTY  ds 1                    ; help: half lines drawn. Room: bits 0, 1 the status line's halves, 2, 3 the knob line's
KPHASE  ds 1                    ; the next step: 0 assign, 1 move. 2: converged
KITER   ds 1                    ; assigns done
KMOVED  ds 1                    ; points that changed group in the last assign
KFIRST  ds 1                    ; 1: nothing assigned yet
KJOB    ds 1                    ; the job under way, 0 none
KI      ds 1                    ; where the job has got to
KBEST   ds 1                    ; ASSIGN: the nearest centre so far
KBD     ds 3                    ; and its distance squared
KD      ds 3                    ; the distance squared being worked out
LX      ds 1                    ; a line: where it is,
LY      ds 1
LX1     ds 1                    ; where it ends,
LY1     ds 1
LDX     ds 1                    ; how far across and down,
LDY     ds 1
LERR    ds 1                    ; Bresenham's error,
LDIR    ds 1                    ; and bit 0: leftwards, bit 1: upwards, bit 7: taller than wide
KTMP    ds 2
KNUM    ds 6                    ; a number as characters
