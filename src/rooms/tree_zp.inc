; The Decision tree's variables.
TX0     ds 6                    ; the regions still waiting to be looked at, six at most:
TX1     ds 6                    ; first column and the one past the last,
TY0     ds 6                    ; the same for rows,
TY1     ds 6
TDP     ds 6                    ; and how many questions deep
TSP     ds 1                    ; how many are waiting
CX0     ds 1                    ; the region being looked at
CX1     ds 1
CY0     ds 1
CY1     ds 1
CDP     ds 1
TP      ds 2                    ; the set's data, in ROM
TMASK   ds 4                    ; which of the 32 are in the region, a bit each
TA      ds 1                    ; how many of each kind are in it
TB      ds 1
TLA     ds 1                    ; and how many fall on the low side of the question being tried
TLB     ds 1
TSS     ds 1                    ; the sharpest question so far: how many it leaves wrong ($FF: none yet),
TSE     ds 1                    ; how evenly it splits,
TSAX    ds 1                    ; which way it cuts (0 across the columns, 32 across the rows),
TSAT    ds 1                    ; and the column or row its line would be on
TES     ds 1                    ; the most even question so far, the same four
TEE     ds 1                    ; (0: none yet)
TEAX    ds 1
TEAT    ds 1
TAXIS   ds 1                    ; the way being tried: 0 or 32, the offset of that coordinate in the data
TI      ds 1                    ; the point a job has got to
TJOB    ds 1                    ; the job under way, 0 none
TQAX    ds 1                    ; the question chosen, and its line: which way,
TQAT    ds 1                    ; the column or row the line is on,
TQLO    ds 1                    ; and from where
TQHI    ds 1                    ; to where
; The knobs' values, in the knobs' order.
TKV
TSET    ds 1                    ; SET 0-3
TDEPTH  ds 1                    ; DEPTH 1-5
TSTUCK  ds 1                    ; STUCK 0 stop, 1 ask anyway
TAUTO   ds 1                    ; AUTO 0 no, 1 yes
TKNOB   ds 1                    ; the knob chosen, 0-3
TROOM   ds 1                    ; 0 the help page, 1 the room
TDIRTY  ds 1                    ; help: half lines drawn. Room: bit n is half line n of the three text lines
TDONE   ds 1                    ; 1: no regions are left
TWAIT   ds 1                    ; 1: a question is ready, and waits for fire
TASKED  ds 1                    ; questions asked
TRIGHT  ds 1                    ; points the finished regions get right
TNEW    ds 1                    ; and fresh points
TKIND   ds 1                    ; a finished region's answer; and a counter in the drawing jobs
TNUM    ds 2                    ; a number as characters
