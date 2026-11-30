; Twelve steps' variables.
WSZERO  ds 12                   ; twelve noughts: PutRow's rowbuf, to clear a row
WSCP    ds 2                    ; the checkpoints: bit s - 1 for one after step s
WSNCP   ds 1                    ; how many
WSSTOP  ds 1                    ; the reliability, 0-6: 80, 85, 90, 95, 97, 99, 99.9%
WSCUR   ds 1                    ; the gap the cursor is at: after step 1-12
WSBEAD  ds 1                    ; the next run to go through, 0-99
WSOK    ds 1                    ; runs right so far
WSJOB   ds 1                    ; what the work is doing: WJ_
WSK     ds 1                    ; a counter within it
WSROOM  ds 1                    ; 0 the help page, 1 the room
WSDIRTY ds 1                    ; help: half lines drawn. Room: a bit for each piece of text
WSF     ds 2                    ; this run's failed steps, a bit each
WSW     ds 1                    ; the step it went wrong at and is still wrong from, 0 none
WSS     ds 1                    ; the step
WSTMP   ds 3
WSNUM   ds 4                    ; a number as characters
