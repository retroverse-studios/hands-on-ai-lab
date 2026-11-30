; Every town's variables. The towns' places and their distances are in
; the rooms' RAM: page 0 the distances, 16 by 16; page 1 the towns, across
; at 0-15 and down at 16-31.
RTR     ds 16                   ; the route: the towns in the order it visits them
RTN     ds 1                    ; towns: 8, 12 or 16
; The knobs' values, in the knobs' order.
RTKV
RTTOWN  ds 1                    ; TOWNS 0-2: 8, 12, 16
RTMETH  ds 1                    ; METHOD 0 untangle, 1 cooling
RTKNOB  ds 1                    ; the knob chosen, 0-1
RTROOM  ds 1                    ; 0 the help page, 1 the room
RTDIRTY ds 1                    ; help: half lines drawn. Room: a bit for each piece of text
RTRUN   ds 1                    ; 0 paused, 1 searching
RTHOLD  ds 1                    ; fire: 0 up, 1-39 frames down, $FF down and already used
RTCX    ds 1                    ; the cursor: column 2-93,
RTCY    ds 1                    ; row 2-61
RTJOB   ds 1                    ; what the work is doing: RJ_
RTK     ds 1                    ; a counter within it
RTLINE  ds 1                    ; 1: a road is being drawn
RTI     ds 1                    ; the change being tried: route[i+1..j] reversed
RTJ     ds 1
RTG     ds 2                    ; how much longer it makes the route
RTLEN   ds 2                    ; the route's length
RTTRY   ds 2                    ; tries, in decimal (BCD), up to 9999
RTSTAGE ds 1                    ; COOLING's stage: 9, untangling
RTLEFT  ds 1                    ; tries left at this stage: 0 is 256
RTQUIET ds 1                    ; untangling: tries since the last change
RTDONE  ds 1                    ; 1: untangling has stopped
RTCH    ds 4                    ; the change: towns a, b, c, e. Roads a-b and c-e out, a-c and b-e in
RTRNG   ds 2                    ; the dice
RLX     ds 1                    ; a road being drawn: where,
RLY     ds 1
RLX1    ds 1                    ; its end,
RLY1    ds 1
RLDX    ds 1                    ; its sizes,
RLDY    ds 1
RLERR   ds 1                    ; Bresenham's error,
RLDIR   ds 1                    ; bit 0 leftwards, 1 upwards, 6 undraw, 7 taller than wide
RTT     ds 2                    ; scratch
RTNUM   ds 4                    ; a number as characters; a box
RTALL   ds 1                    ; 1: draw every road and town. 0: only those the undrawn roads' boxes meet
RTBX    ds 8                    ; the two undrawn roads' boxes: left, right, top, bottom
