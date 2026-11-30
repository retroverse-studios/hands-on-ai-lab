; Next word's variables.
NXROW   ds 12                   ; PutRow's rowbuf; and twelve characters to draw
NXROOM  ds 1                    ; 0 the help page, 1 the room
NXDIRTY ds 1                    ; the help page's half lines drawn
NXJOB   ds 1                    ; what the work is doing: NJ_
NXK     ds 1                    ; a counter within it
NXP     ds 1                    ; the prompt, 0-4
NXTAB   ds 1                    ; the table of next words, 0-6
NXHEAT  ds 1                    ; 0-3: HEAT 0, 0.5, 1, 2
NXDONE  ds 1                    ; 1 once the sentence has ended
NXFIRST ds 1                    ; the table's first word, of all 48
NXN     ds 1                    ; and how many it has
NXROWS  ds 1                    ; rows on the chart: 4, or fewer
NXLEN   ds 1                    ; the sentence's length, in RAM page 0
NXWI    ds 1                    ; where the next line starts
NXLS    ds 4                    ; each line's start
NXLE    ds 4                    ; and end, not included
NXSP    ds 2                    ; text being copied into the sentence: where, in the data slice
NXCN    ds 1                    ; and how much is left
NXSSL   ds 1                    ; and the slice it is in
NXS     ds 3                    ; the shares' sum, S
NXREST  ds 3                    ; the shares of the fourth word on
NXX     ds 4                    ; a share; a draw's t
NXA     ds 4                    ; a draw's state; then the target, (u S) >> 16
NXM     ds 4                    ; what is multiplied; then u
NXR     ds 4                    ; what it is multiplied by; then the running total
NXPR    ds 4                    ; the product
NXRPC   ds 4                    ; each row's percent
NXRBAR  ds 4                    ; and its bar's dots, 0 only if its share is 0
NXLRANK ds 1                    ; the word picked last: its place, 1 on; 0 none yet
NXLPC   ds 1                    ; its percent
NXMARK  ds 1                    ; its row on the chart
NXI     ds 1                    ; the word being looked at
NXTMP   ds 2

NXBUF   = NXROW
NXU     = NXM
NXTGT   = NXA
NXRUN   = NXR
