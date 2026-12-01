; Rigged exam's variables.
; The search: how many of the points counted fall in each of 16 buckets of
; distance, and how many of those are boxes. Between searches the text
; line is built in the same bytes.
EXCA    ds 16
EXCB    ds 16
EXLINE  = EXCA                  ; a line of text, 24 characters, between searches
; One search: the kind at (EQX, EQY) by its EK nearest training points.
EQX     ds 1
EQY     ds 1
EK      ds 1                    ; k
EH      ds 1                    ; (k + 1) / 2: boxes needed for a box
EQS     ds 1                    ; 0 to start, 1 counting, 2 to walk the buckets, 3 done
ERES    ds 1                    ; done: the kind, 0 plus, 1 box
ELEV    ds 1                    ; the digit being counted: 0 (distance >> 12), 1 (>> 8), 2 (>> 4), 3 (all), 4 the order
EP      ds 1                    ; the distance's top digits so far,
EP2     ds 1                    ; and its low byte's, for levels 3 and 4
EACC    ds 1                    ; points nearer than the bucket being narrowed
EBK     ds 1                    ; and the boxes among them
EREM    ds 1                    ; level 4: how many more to take, in order
EI      ds 1                    ; the training point being counted
EDL     ds 1                    ; its distance
EDH     ds 1
EKB     ds 1                    ; and its kind
; The room.
EXROOM  ds 1                    ; 0 the help page, 1 the room
EDIRTY  ds 1                    ; help: half lines drawn. Room: bit 0 the scores, 1 the verdict, 2 the knob line
EBUILT  ds 1                    ; the line in hand: 0 to build, 1 its left half next, 2 its right
ELN     ds 1                    ; which line that is
ESTOP   ds 1                    ; 0-6: k = 31, 21, 15, 9, 5, 3, 1
EVIEW   ds 1                    ; 0 the training points, 1 the test points
EFG     ds 1                    ; what the screen is doing: EF_
EFK     ds 1                    ; a counter within it
EFC     ds 2                    ; the map's next cell, 0-575
EBLINK  ds 1                    ; 1: the points it gets wrong are put out
EBTIM   ds 1                    ; frames to the next blink
EBSW    ds 1                    ; the blink's next point, $FF none
ESP     ds 1                    ; the point being scored, 0-125, 126 all
ESK     ds 1                    ; and the k, 0-6
EHV     ds 1                    ; 1 while EXCA, EXCB hold point ESP's near counts
EALL    ds 1                    ; 1 once every k is scored
EGM     ds 1                    ; glyphs: 0 drawn, 1 put out
ETMP    ds 4
EDIV    ds 3                    ; a number to divide
