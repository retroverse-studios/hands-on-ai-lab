; Breeding's variables.
BRROOM  ds 1                    ; 0 the help page, 1 the room
BRDIRTY ds 1                    ; help: half lines drawn. Room: bit 0 the genes' line, bit 1 the knob line
BRBUILT ds 1                    ; the line in hand: 0 to build, 1 its left half next, 2 its right
BRLN    ds 1                    ; which line that is: 0 the genes, 1 the knob line
BRJOB   ds 1                    ; what the work is doing: BRJ_
BRCELL  ds 1                    ; the cell the stick points at, 0 to 8
BRMARK  ds 1                    ; the cell the marks are round, $FF none
BRMTO   ds 1                    ; the cell they are being drawn round, or taken from
BRGEN   ds 1                    ; picks so far, to 99
BRRNG   ds 2                    ; the shift register
BRAT    ds 1                    ; the brood: which of BrOrder is being made
BRK     ds 1                    ; clearing: the column. Idle: the marks' corner
BRG     ds 9                    ; the genes in hand: the parent's, with gene BRJ changed
BRJ     ds 1                    ; the gene changed, $FF none
BROLD   ds 1                    ; its value in the parent
BRTMP   ds 3
; Drawing a creature. Between broods, a line of text:
BRDX    ds 8                    ; each direction's step across,
BRDY    ds 8                    ; and down
BRSX    ds 6                    ; each level's start,
BRSY    ds 6
BRSK    ds 6                    ; and direction
BRSIDE  ds 1                    ; bit (7 - level): its second branch is in hand
BRLEV   ds 1
BRWS    ds 1                    ; the walk: 0 the trunk next, 1 a branch, 2 done
BRL     ds 1                    ; the line in hand: its length,
BRX0    ds 1                    ; its start,
BRY0    ds 1
BRX1    ds 1                    ; and its end
BRY1    ds 1
BRAX    ds 1                    ; Bresenham's: the line's size across and down,
BRAY    ds 1
BRSXS   ds 1                    ; which way, 1 or -1,
BRSYS   ds 1
BRE     ds 1                    ; and the error
BRXLO   ds 1                    ; the creature's box, about (64, 64)
BRXHI   ds 1
BRYLO   ds 1
BRYHI   ds 1
BRCX2   ds 1                    ; twice the trunk's column: a dot's mirror is BRCX2 - x
BRINSEG ds 1                    ; 1 while a line is being drawn
BRLINE  = BRDX
