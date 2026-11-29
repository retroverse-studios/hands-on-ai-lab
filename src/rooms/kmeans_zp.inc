; The K-Means Stepper's variables. The points, their groups and the centres'
; tracks are in the cartridge's RAM, reached through RamRd and RamWr:
;   page 0: each point's place across at 0-59 and down at 64-123, its group at 128-187 ($FF: none yet)
;   page 1: each centre's track, sixteen places: across at centre x 16, down at 128 + centre x 16
KCX     ds 5                    ; the centres, in the model's units, 0-252
KCY     ds 5
KSUMX   ds 2                    ; MOVE: one group's sums, and how many points
KSUMY   ds 2
KCNT    ds 1
KTOT    ds 2                    ; the total distance from each point to its centre
; The knobs' values, in the knobs' order.
KKV
KSET    ds 1                    ; SET 0-5: five sets, and OWN
KK      ds 1                    ; K 2-5
KSTART  ds 1                    ; START 0-3: A, B, C, OWN
KAUTO   ds 1                    ; AUTO 0 no, 1 yes
KKNOB   ds 1                    ; the knob chosen, 0-3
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
LDIR    ds 1                    ; and bit 0: leftwards, 1: upwards, 7: taller than wide, 6: dotted, 2: this dot is left out
KTMP    ds 2
KNUM    ds 6                    ; a number as characters
KN      ds 1                    ; how many points, 0-60
KMODE   ds 1                    ; 0 the stepper. 1: the player is placing centres. 2: placing points
KCUX    ds 1                    ; the cursor, when placing
KCUY    ds 1
KPL     ds 1                    ; placing centres: how many are down
KHN     ds 1                    ; moves each centre's track holds, 0-15
KTS     ds 1                    ; drawing the tracks: the move it has got to
KPX     ds 1                    ; the point being looked at, in the model's units
KPY     ds 1
KHOLD   ds 1                    ; placing points: frames fire has been down
KREP    ds 1                    ; frames the stick has been held
KASG    ds 1                    ; 1: the picture is being cleared for an assign
KREQ    ds 1                    ; not 0: the second slice asks for a fresh start
