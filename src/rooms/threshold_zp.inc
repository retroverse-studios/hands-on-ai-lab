; Threshold dial's variables. Its counts for every threshold are in the
; rooms' RAM: page 0 and 1 the false alarms (low, high), page 2 the faults
; caught, page 3 those of line A.
TDROW   ds 12                   ; a row being built: PutRow's rowbuf
TDT     ds 1                    ; the threshold, 0-100
TDOLD   ds 1                    ; where the dotted line is drawn, $FF nowhere
TDDRAW  ds 1                    ; where it is being drawn
TDHALF  ds 1                    ; which half of the row is being built
TDVIEW  ds 1                    ; what the knob line shows, 0-4
TDPRE   ds 1                    ; the next preset fire goes to, 0-3
TDBEST  ds 1                    ; the presets, worked out: highest accuracy,
TDALL   ds 1                    ; catch every fault,
TDCHEAP ds 1                    ; cheapest
TDROOM  ds 1                    ; 0 the help page, 1 the room
TDDIRTY ds 1                    ; help: half lines drawn. Room: a bit for each piece of text
TDJOB   ds 1                    ; what the work is doing: TJ_
TDK     ds 1                    ; a counter within it
TDREP   ds 1                    ; frames to the stick's next repeat
TDFP    ds 2                    ; the scan: false alarms so far,
TDTP    ds 1                    ; faults caught,
TDTPA   ds 1                    ; of line A,
TDBR    ds 2                    ; the best right so far,
TDBC    ds 2                    ; the lowest cost so far
TDPTR   ds 2                    ; a table being read
TDTMP   ds 4
TDNUM   ds 6                    ; a number as characters
